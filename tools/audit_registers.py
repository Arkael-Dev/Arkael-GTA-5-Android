import pathlib, re, sys
B=pathlib.Path('/home/hatch/workspace/arkael-gta5/build-v410/decode')
targets=[
 ('smali_classes2/com/thegwchr/fuzzy/ArkaelModManager.smali',['btn','show','styleDialog']),
 ('smali_classes2/com/thegwchr/fuzzy/ArkaelGameBackup.smali',['addSection']),
 ('smali_classes2/com/thegwchr/fuzzy/ArkaelGameBackup$1.smali',['onClick']),
 ('smali_classes2/com/thegwchr/fuzzy/ArkaelGameBackup$4$1.smali',['run']),
 ('smali_classes2/com/thegwchr/fuzzy/ArkaelModRegistry.smali',['addSection']),
]
def params(desc):
    inside=desc[desc.index('(')+1:desc.index(')')]
    out=[]; i=0
    while i<len(inside):
        c=inside[i]
        if c=='L': j=inside.index(';',i); out.append('ref'); i=j+1
        elif c=='[':
            while inside[i]=='[': i+=1
            if inside[i]=='L': i=inside.index(';',i)+1
            else: i+=1
            out.append('ref')
        elif c in 'JD': out.append('wide'); i+=1
        else: out.append('num'); i+=1
    return out
errors=[]; checked=0
for rel,names in targets:
    text=(B/rel).read_text()
    for name in names:
        m=re.search(r'\.method[^\n]* '+re.escape(name)+r'\([^\n]*\n(.*?)\n\.end method', text, re.S)
        assert m, (rel,name)
        sig=re.search(r'\.method[^\n]* '+re.escape(name)+r'(\([^\n]*)', text).group(1)
        locals_n=int(re.search(r'\.locals (\d+)', m.group(1)).group(1))
        regs={}
        # params: p0.. ; static or not: first param type from sig, receiver ref if not static
        is_static=' static ' in text[m.start():text.index('\n',m.start())]
        plist=([] if is_static else ['ref'])+params(sig)
        for idx,cat in enumerate(plist): regs[f'p{idx}']=cat
        for line in m.group(1).splitlines():
            line=line.strip()
            mm=re.match(r'(const-string|new-instance|sget-object|iget-object|move-result-object|const-class)\s+(v\d+|p\d+)',line)
            if mm: regs[mm.group(2)]='ref'; continue
            mm=re.match(r'(const(?:/\w+)?|move-result|iget|sget|array-length)\s+(v\d+|p\d+)(?:,| |$)',line)
            if mm and 'object' not in line and 'wide' not in line: regs[mm.group(2)]='null' if line.rstrip().endswith(', 0x0') else 'num'; continue
            mm=re.match(r'move(?:-object)?(?:/from16|/16)?\s+(v\d+|p\d+),\s*(v\d+|p\d+)',line)
            if mm: regs[mm.group(1)]=regs.get(mm.group(2),'?'); continue
            mm=re.match(r'invoke-\w+(?:/range)?\s*\{([^}]*)\},\s*\S+->\S+(\([^\s]*)',line)
            if mm:
                args=[a.strip() for a in mm.group(1).split(',') if a.strip()]
                if '..' in mm.group(1):
                    a,b=[x.strip() for x in mm.group(1).split('..')]
                    args=[f"{a[0]}{i}" for i in range(int(a[1:]),int(b[1:])+1)]
                exp=params(mm.group(2))
                # receiver for non-static
                if 'invoke-static' not in line: exp=['ref']+exp
                # expand wide
                exp2=[]
                for e in exp:
                    exp2.append(e)
                    if e=='wide': exp2.append('wide2')
                if len(args)!=len(exp2):
                    errors.append(f"{name}: arg count {args} vs {exp2} :: {line}"); continue
                for a,e in zip(args,exp2):
                    checked+=1
                    got=regs.get(a,'?')
                    if e=='ref' and got=='num' and 'const/4' not in str(regs.get(a+'_null','')): errors.append(f"{name}: {a} num expected ref :: {line}")
                    if e in ('num','wide') and got=='ref': errors.append(f"{name}: {a} ref expected {e} :: {line}")
        print(f"{rel} {name}: locals={locals_n} audited")
print(f"invoke args checked: {checked}")
if errors:
    print("ERRORS:"); [print(' ',e) for e in errors]; sys.exit(1)
print("AUDIT PASS: no register type mismatch in v337-changed methods")
