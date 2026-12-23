import itertools,sys,os
W='/home/claude/iblis-2r/work/'
def fin(va,N,ty,flush,fast=True,mul=0,dfl=0,cc=1,sc=0,div=0):
    V=f'Vec_{va}'; o=[]
    if fast: o.append('// iblis: fp:fast')
    o.append('#include <xmmintrin.h>\n')
    M={0:'for (unsigned int i = 0; i < N; ++i)\n            t.a[i] = E(a[i] * f);',1:' '.join(f't.a[{i}] = E(a[{i}] * f);' for i in range(N))}
    cast='(int)' if ty=='int' else ''
    rd=(lambda x:f'(float){x}') if ty=='int' else (lambda x:x)
    if mul==0: b=f'        {V} t;\n        for (unsigned int i = 0; i < {N}; ++i)\n            t.a[i] = {cast}({rd("a[i]")} * f);\n        return t;\n'
    if mul==1: b=f'        {V} t;\n'+''.join(f'        t.a[{i}] = {cast}({rd(f"a[{i}]")} * f);\n' for i in range(N))+'        return t;\n'
    if mul==2: b=f'        {V} t = *this;\n        for (unsigned int i = 0; i < {N}; ++i)\n            t.a[i] *= f;\n        return t;\n'
    if mul==3: b=f'        float aScaled[{N}];\n        for (unsigned int i = 0; i < {N}; ++i)\n            aScaled[i] = {rd("a[i]")} * f;\n        {V} t;\n        for (unsigned int i = 0; i < {N}; ++i)\n            t.a[i] = {cast}aScaled[i];\n        return t;\n'
    if mul==4: b=f'        return {V}('+', '.join(f'{cast}({rd(f"a[{i}]")} * f)' for i in range(N))+');\n'
    v=f'struct {V}\n{{\n    {ty} a[{N}];\n\n    {V}() {{}}\n'
    v+=f'    explicit {V}({ty} n) {{ for (unsigned int i = 0; i < {N}; ++i) a[i] = n; }}\n' if sc==0 else f'    explicit {V}({ty} n) {{ '+' '.join(f'a[{i}] = n;' for i in range(N))+' }\n'
    if mul==4: v+=f'    {V}('+', '.join(f'{ty} n{i}' for i in range(N))+') { '+' '.join(f'a[{i}] = n{i};' for i in range(N))+' }\n'
    if cc==1: v+=f'    {V}(const {V}& t) {{ '+' '.join(f'a[{i}] = t.a[{i}];' for i in range(N))+' }\n'
    if cc==2: v+=f'    {V}(const {V}& t) {{ for (unsigned int i = 0; i < {N}; ++i) a[i] = t.a[i]; }}\n'
    v+=f'    {V} operator*(float f) const\n    {{\n{b}    }}\n    {V} operator/(float f) const {{ return *this * (1.0f / f); }}\n}};\n'
    o.append(('extern float g_0000000142068548;   // 0x0000000142068548\n' if ty=='float' else '')+v)
    if N==4: o.append(f'{V}* sub_0000000141032140({V}* p);   // 0x0000000141032140\n// iblis: differs the result comes back through the pointer, which the caller reads it from\n')
    if N==4: D='            {V} tNone;\n            {x} = *sub_0000000141032140(&tNone);\n'
    elif ty=='float': D='            {x} = {V}(g_0000000142068548);\n'
    else: D='            {x} = {V}(0);\n'
    off=8
    L=f'struct Sink_{flush[-9:]}\n{{\n    char unk0x00[0x8];\n'
    def g(d,n,sz):
        nonlocal off,L; L+=f'    {d+" "+n+";":<40}// 0x{off:02X}\n'; off+=sz
    g(V,'tSum',4*N); g(V,'tAverage',4*N); g('float','fWeight',4); g('unsigned int','nCount',4)
    p={2:0x58,3:0x60,4:0x68,1:0x50}[N]
    L+=f'    char unk0x{off:02X}[0x{p-off:X}];\n'; off=p; g('unsigned int','nPending',4)
    L+=f'\n    void Flush(unsigned int nNew);   // 0x{flush}\n    void Finish();\n}};\n'
    o.append(L)
    ind=lambda s:s.replace('            ','                ')
    d1=D.format(V=V,x='tAverage'); d2=ind(D.format(V=V,x='tSum'))
    d1=d1.replace('            ','        ')
    d2=d2.replace('                ','            ')
    q='tSum / fWeight' if div==0 else 'tSum * (1.0f / fWeight)'
    o.append(f'''// Adds what is still pending, then works out the average of the weighted sum; with no weight it is the default value, and
// so is the sum when nothing was added.
// 0x{va.zfill(16)}
void Sink_{flush[-9:]}::Finish()
{{
    if (nPending != 0)
    {{
        Flush(nPending);
        nPending = 0;
    }}
    if (fWeight != 0.0f)
    {{
        tAverage = {q};
    }}
    else
    {{
{d1}        if (nCount == 0)
        {{
{d2}        }}
    }}
}}
''')
    return '\n'.join(o)
if __name__=='__main__':
    va,N,ty,fl=sys.argv[1],int(sys.argv[2]),sys.argv[3],sys.argv[4]
    for m,c,s,f in itertools.product(range(5),range(3),range(2),(1,0)):
        n=f'fin_{m}{c}{s}{f}.cpp'; open(W+va+'/'+n,'w').write(fin(va,N,ty,fl,bool(f),m,0,c,s)); print(n)
