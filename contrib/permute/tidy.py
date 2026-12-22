# finish a scan hit: names for the helper classes, unused ones left out. tidy.py VA [SRC] -> work/VA/fin.cpp and its scratch match (without SRC: the best row for VA in the files of the glob OUTS)
import sys,re,json,glob,os,subprocess
v=sys.argv[1]; H=os.path.dirname(os.path.abspath(__file__)); R=os.path.dirname(os.path.dirname(H)); os.chdir(R)
if len(sys.argv)>2: s=open(sys.argv[2]).read()
else:
    best=None
    for f in glob.glob(os.environ['OUTS']):
        for l in open(f):
            x=json.loads(l)
            if x['va']==v and x.get('src') and (best is None or x['best']<best['best']): best=x
    s=best['src']
sys.path.insert(0,H); import mutE
pre=mutE.PRE
at=[]; L=s.split('\n'); K={x for x in pre.split('\n') if x.strip()}
at=[i for i,x in enumerate(L) if x in K]
if at: L[at[0]]='@@PRE@@'; L=[x for x in L if x not in K]
else:
    k=0                                      # after the leading markers and includes
    while k<len(L) and (not L[k].strip() or re.match(r'\s*(//|#)',L[k])): k+=1
    while k and re.match(r'\s*//',L[k-1]) and not re.match(r'// iblis: \w+:\S+$',L[k-1]): k-=1
    L.insert(k,'@@PRE@@')
s='\n'.join(L)
s=re.sub(r'^static __forceinline int VanishingLoop',"// non-original: a loop that vanishes; it only makes the optimizer go round once more, which decides registers and operand order.\nstatic __forceinline int VanishingLoop",s,flags=re.M)
P=[]
# parameters
defs=[]
for m in list(re.finditer(r'Par_E<([^<>]+)> (\w+)_c\b',s)):
    ty,nm=m[1],m[2]; base=re.sub(r'^(?:p{1,2}|n|b|sz|dw|f|h|t|r)(?=[A-Z])','',nm); base=base[0].upper()+base[1:]
    cls=f'{base}_{v}'
    if re.search(r'\b'+cls+r'\b',s): cls=f'{base}Param_{v}'
    var='t'+base
    if re.search(r'\b'+var+r'\b',s): var='t'+base+'Param'
    s=s.replace(m[0],f'{cls} {var}').replace(nm+'_c.n',f'{var}.{nm}')
    defs.append(f'struct {cls}\n{{\n    {ty}{"" if ty.endswith("*") else ""} {nm};\n    {cls}({ty} {nm}In) : {nm}({nm}In) {{}}\n}};\n')
for m in list(re.finditer(r'Par_E<([^<>]+)> (\w*)',s)):
    ty,nm=m[1],m[2] or 'nValue'; base=re.sub(r'^(?:p{1,2}|n|b|sz|dw|f|h|t|r)(?=[A-Z])','',nm); base=base[0].upper()+base[1:]
    cls=f'{base}Arg_{v}'; s=s.replace(m[0],f'{cls} {m[2]}'.rstrip())
    defs.append(f'struct {cls}\n{{\n    {ty} {nm};\n    {cls}({ty} {nm}In) : {nm}({nm}In) {{}}\n}};\n')
H=''
if 'ArgCopy_E' in s:
    H+=f'''// non-original: an argument that goes through a small class with a copy constructor of its own. The call's order of work follows from it.
template<class T> struct ArgClass_{v}
{{
    T value;
    __forceinline ArgClass_{v}(const ArgClass_{v}& tOther) : value(tOther.value) {{}}
}};
template<class T> __forceinline T CopyArg_{v}(const T& value) {{ return ArgClass_{v}<T>((const ArgClass_{v}<T>&)value).value; }}
'''; s=s.replace('ArgCopy_E',f'CopyArg_{v}')
if 'ArgValue_E' in s:
    H+=f'''// non-original: an argument that goes through an inline function, as an accessor's result does.
template<class T> __forceinline T PassArg_{v}(T value) {{ return value; }}
'''; s=s.replace('ArgValue_E',f'PassArg_{v}')
for k,c in (('SampleA_E',f'const T n = value; _ReadWriteBarrier(); return n;'),('SampleB_E','_ReadWriteBarrier(); return value;')):
    if k in s:
        if 'extern "C" void _ReadWriteBarrier' in pre and '_ReadWriteBarrier(void)' not in H and '_ReadWriteBarrier(void)' not in s: H+='extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'
        H+=f'''// non-original: a load that keeps its place, as an atomic load does.
template<class T> __forceinline T Load_{v}(const T& value) {{ {c} }}
'''; s=s.replace(k,f'Load_{v}')
if defs: 
    D='// The parameter is a small class of its own: that decides which register it is kept in.\n'+''.join(defs)
    k=min(re.search(r'\b'+re.search(r'struct (\w+)',d)[1]+r'\b',s).start() for d in defs)
    L=s[:k].split('\n'); j=len(L)-1          # the line that uses it; go up over its comments
    while j>0 and re.match(r'\s*(//|#line)',L[j-1]): j-=1
    s='\n'.join(L[:j])+('\n' if j else '')+D+'\n'+'\n'.join(L[j:])+s[k:]
s=s.replace('@@PRE@@',('\n'+H if H else ''))
s=re.sub(r'\n{3,}','\n\n',s).lstrip('\n')
s=re.sub(r' long long aPad_E\[(\d)\]; ',r'    long long aRest[\1];                    // the size is inferred from the frame\n',s)
# checks that never hold (sets dz, du): one statement a line, with the reason
C='// non-original: a check that leaves no code. It makes the value count as used once more, which decides its register.'
def dz(m):
    i=m[1]; x=m[2]; return f"""{m[0][0] if m[0][0]!=' ' else ''}
    {C}
    {{
        void* pNone;
        if ({x}) pNone = nullptr; else pNone = (void*)({x});
        if (pNone) _ReadWriteBarrier();
    }}"""
s=re.sub(r'([{;} ]) *\{ void\* q_; if \(([^;]*?)\) q_ = 0; else q_ = \(void\*\)\(\2\); if \(q_\) \{ _ReadWriteBarrier\(\); \} \}',dz,s)
s=re.sub(r'(?<=[;{}]) (if \([^;{}]*\)) \{ _ReadWriteBarrier\(\); \}',lambda m:f'\n    {C}\n    {m[1]} _ReadWriteBarrier();',s)
if '_ReadWriteBarrier' in s and '_ReadWriteBarrier(void)' not in s and not re.search(r'#include\s*<(intrin|atomic)',s):
    k=0
    for m in re.finditer(r'^#include[^\n]*\n',s,re.M): k=m.end()
    s=s[:k]+'extern "C" void _ReadWriteBarrier(void);\n#pragma intrinsic(_ReadWriteBarrier)\n'+s[k:]
os.makedirs(f'work/{v}',exist_ok=True); open(f'work/{v}/fin.cpp','w').write(s)
o=subprocess.run(['python3','tools/match.py','0x'+v,'--scratch','--src',f'work/{v}/fin.cpp'],capture_output=True,text=True); o=o.stdout+o.stderr
print(v,'; '.join(l.strip()[:260] for l in o.splitlines() if re.match(r'EQUAL|DIFF|INCON',l) or 'here but' in l or 'verified tree (0' in l or 'error' in l or 'dropped' in l or ('differ' in l and 'byte' in l))[:900])
