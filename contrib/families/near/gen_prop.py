import os as _o,sys as _s;_D=_o.path.dirname(_o.path.abspath(__file__));_R=_o.path.abspath(_D+'/../../..');_s.path[:0]=[_D,_R+'/tools'];_o.makedirs(_R+'/work/_near',exist_ok=True)
import sys,json,re,os;0
import img,prop
va=int(sys.argv[1],16); I,st,calls=prop.parse(va)
reg=json.load(open('build/registry.json')); A={**reg['functions'],**reg['data']}
def cs(a):
    b=img.rd(a,400); b=b[:b.index(0)]
    s=b.decode('ascii'); assert all(32<=c<127 for c in b); return s
def lit(a): return '"%s"'%cs(a).replace('\\','\\\\').replace('"','\\"')
k=[j for j,(c,x) in enumerate(calls) if c==0x1406655A0][0]; x=calls[k][1]
tab,name=x['r9'],x['rdx']; atx=[y for c,y in calls if c==0x14156E12C][0]['rcx']
obj=[t for t,w,v,o in st if v and v[0]=='a' and not 0<=t-tab<0x3000]
vt=[v[1] for t,w,v,o in st if v and v[0]=='a' and not 0<=t-tab<0x3000]
vt=vt[-1] if vt else None
dyn=[(t-tab,w,v,o) for t,w,v,o in st if 0<=t-tab<0x3000 and v is not None]
n=max(o for o,_,_,_ in dyn)//0x30+1
E=[{} for _ in range(n)]
for o,w,v,p in dyn: E[o//0x30][o%0x30]=v
def val(v,sz):
    if v[0]=='i':
        z=v[1]; return str(z-(1<<(8*sz)) if z>>(8*sz-1) else z if z<10 else hex(z).upper().replace('X','x'))
    if v[0]=='call': return '(const void*)sub_0000000140665A70(%s)'%lit(v[2])
    if v[0]=='a': return lit(v[1])
    return '0'
g={0:'nullptr',8:'0',0x10:'0'}
if len(sys.argv)>2: g[0]='"%s"'%sys.argv[2]
rows=[]; usek=False
for j,e in enumerate(E[:-1]):
    f=[]
    for o,s in ((0,8),(8,4),(0x10,8),(0x18,8),(0x20,4),(0x24,4),(0x28,8)):
        f.append(val(e[o],s) if o in e else g.get(o,'0') if j==0 else '?%x'%o)
    if j==0 and 8 in e and 0 not in e: f[1]='RuntimeKind(%s, %s)'%(f[1],val(E[1][0],8) if len(E)>1 and 0 in E[1] else '""'); usek=True
    f[3]='nullptr' if f[3]=='0' else f[3]
    rows.append('        { %s, { %s } },\n'%(', '.join(f[:4]),', '.join(f[4:])))
par=calls[k-1][1]['rcx'] if calls[k-1][0]==0x140665A70 else None
V='%016X'%va; T=re.sub(r'\W','_',cs(name))


E1='EnumType_000000014014D5A0'; cl='%s_%s'%(T,V) if vt else E1
S='sub_0000000140665A70(%s)'%lit(par) if par else '0'
out="// The %s UI type: built on first use from its name, its base type and its table of properties.\n"%cs(name)
out+='''struct EnumType_000000014014D5A0
{
    EnumType_000000014014D5A0(const char* szName, long long nBase, const void* pProperties);   // 0x00000001406655A0
    ~EnumType_000000014014D5A0();   // 0x00000001406657F0
    const void* pVtbl;
};

// Finds a type by its name.
long long sub_0000000140665A70(const void* pName);   // 0x0000000140665A70
'''
if vt:
    e=A.get('0x%016X'%vt); pt=(e or {}).get('proto') or 'char[]'; vn=e['name'].split('::')[-1] if e else 'g_%016X'%vt
    out+='extern %s%s %s[];   // 0x%016X\n'%('const ' if 'const' in ((e or {}).get('text') or 'const') and not pt.startswith('const') else '',pt[:-2],vn,vt)
    out+='\nstruct %s : EnumType_000000014014D5A0\n{\n    %s(const char* szName, long long nBase, const void* pProperties) : EnumType_000000014014D5A0(szName, nBase, pProperties)\n    {\n        pVtbl = %s;\n    }\n    ~%s()\n    {\n        pVtbl = %s;\n    }\n};\n'%(cl,cl,vn,cl,vn)
out+='''
// A property a layout file can set: where it is in the object and its type.
struct PropertySize_1401F0850
{
    int nSize;                              // 0x00
    int nCountSize;                         // 0x04
    long long nCountOffset;                 // 0x08
};
struct Property_1401F0850
{
    const char* szName;                     // 0x00
    int nKind;                              // 0x08
    unsigned long long nOffset;             // 0x10
    const void* pType;                      // 0x18
    PropertySize_1401F0850 tSize;           // 0x20
};
'''
if usek: out+='''extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// A property's kind (int 0, bool 1, float 2, string 3). In the original this is a per-type function of another file that
// the link inlined, after the compiler had moved the constant part of the table to static data: everything from here on
// is stored at run time. non-original: the test on the next name's address stands for that call and leaves no code.
__forceinline int RuntimeKind(int nKind, const char* szNext)
{
    if ((unsigned long long)szNext & 3)
        _ReadWriteBarrier();
    return nKind;
}
'''
out+='\n// %s\n// 0x%s\nEnumType_000000014014D5A0* sub_%s()\n{\n    static Property_1401F0850 s_aProperties[] = {\n%s        { nullptr, 0, 0, nullptr, {} },\n    };\n    static %s s_tType(%s, %s, s_aProperties);\n    return &s_tType;\n}\n'%("The first property's name (and what is 0 before its type) is on a zero-filled page of the image, so it isn't known.",V,V,''.join(rows),cl,lit(name),S)
if I[-1].mnemonic=='ret' and not any(i.mnemonic in('lea','mov') and i.op_str.startswith('rax, ') for i in I[-4:]):
    out=out.replace('EnumType_000000014014D5A0* sub_%s()'%V,'void sub_%s()'%V).replace('    return &s_tType;\n','')
os.makedirs('work/%X'%va,exist_ok=True); open('work/%X/candidate.cpp'%va,'w').write(out)
