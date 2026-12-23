# second group of point searches, from the recorded 0x14101DC80
import re
R='/home/claude/iblis-2r/'
EQ0='''    for (unsigned int i = 0; i < 3; ++i)
    {
        if ((&a.x)[i] != (&b.x)[i])
            return false;
    }
'''
EQ1='''    const int* p = &a.x;
    const int* q = &b.x;
    for (unsigned int i = 0; i < 3; ++i, ++p, ++q)
    {
        if (*p != *q)
            return false;
    }
'''
def intfind(s):
    for a,b in ((EQ0,EQ1),('            return nullptr;','            return -1;'),('    if (pSlot->nCell < 0)\n        return nullptr;\n    return pSlot;','    return pSlot->nCell;'),
      ('    const CellSlot_14102AF00* FindCell(','    int FindCell('),('__forceinline const CellSlot_14102AF00* PointGrid','__forceinline int PointGrid'),
      ('''                    const CellSlot_14102AF00* pSlot = pGrid->FindCell(tKey, nMask);
                    if (!pSlot)
                        continue;
                    const int nCell = pSlot->nCell;
''','''                    const int nCell = pGrid->FindCell(tKey, nMask);
                    if (nCell < 0)
                        continue;
''')):
        assert a in s,a
        s=s.replace(a,b)
    return s
def fb40():
    s=open(R+'queue/matched/14101DC80/candidate.cpp').read(); va='14102FB40'
    s=s.replace('14101DC80',va)
    i=s.index('struct V3\n'); j=s.index('// An index into an array')
    s=s[:i]+f'''Vec_{va}* sub_000000014102A520(Vec_{va}* p);   // 0x000000014102A520
__forceinline Vec_{va} Default()
{{
    Vec_{va} t;
    return *sub_000000014102A520(&t);
}}

'''+s[j:]
    i=s.index('__forceinline void Store3('); j=s.index('__forceinline Float4 LoadFloat4'); s=s[:i]+s[j:]
    i=s.index('struct Directions_'); j=s.index('// Adds up the directions')
    s=s[:i]+f'''struct Weighted_{va}
{{
    float fRadiusSq;                        // 0x00
    float fScale;                           // 0x04
    Vec_{va} tTotal;                   // 0x08
    Vec_{va} tAverage;                 // 0x0C
    float fWeight;                          // 0x10
    int nTotal;                             // 0x14
    const Handles_{va}* pRefs;         // 0x18
    char unk0x20[0x10];
    const Storages_{va}* pSource;      // 0x30
    Index_{va} tStream;                // 0x38
    char unk0x3C[4];
    Vec_{va}* pValues;                 // 0x40
    float* pDistances;                      // 0x48
    unsigned int nPending;                  // 0x50

    void Flush(unsigned int nPending);   // 0x0000000141033770

    __forceinline void Finish()
    {{
        if (nPending != 0)
        {{
            Flush(nPending);
            nPending = 0;
        }}
        if (fWeight != 0.0f)
        {{
            tAverage.n = tTotal.n / fWeight;
        }}
        else
        {{
            tAverage = Default();
            if (nTotal == 0)
                tTotal = Default();
        }}
    }}
}};
'''+s[j:]
    s=s.replace('Directions_','Weighted_').replace('// Adds up the directions away from every point inside a radius of a position, weighted by its value, 64 at a time.','// Averages the value of every point inside a radius of a position, weighted by a curve over the distance, 64 at a time.')
    s=s.replace('                    const __m128 vTiny = g_00000001418247D0;\n','')
    i=s.index('                        const Float4 vOffset = vPosition'); j=s.index('                        {\n',i)
    s=s[:i]+'''                        __m128 v = _mm_sub_ps(_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00()), vPosition.m);
                        v = _mm_mul_ps(v, v);
                        const __m128 vDistance = _mm_add_ss(_mm_add_ss(v, _mm_shuffle_ps(v, v, 0x55)), _mm_movehl_ps(v, v));
                        if (_mm_ucomigt_ss(vRadiusSq, vDistance))
'''+s[j:]
    s=s.replace('                            pSink->Add(vOffset, vSquare, tView[nElement].n, nPending, vTiny);\n','''                            const __m128 vFirst = _mm_load_ss(&pSink->fScale);
                            const __m128 vScale = _mm_shuffle_ps(vFirst, vFirst, 0);
                            const unsigned int n = nPending;
                            pSink->pValues[n] = tView[nElement];
                            ++nPending;
                            pSink->pDistances[n] = _mm_cvtss_f32(_mm_mul_ss(_mm_sqrt_ss(vDistance), _mm_shuffle_ps(_mm_set_ss(_mm_cvtss_f32(vScale)), _mm_set_ss(_mm_cvtss_f32(vScale)), 0)));
''')
    s='// iblis: fp:fast\n'+intfind(s)
    open(R+f'work/{va}/a.cpp','w').write(s)
if __name__=='__main__': fb40()
D520='''extern float g_0000000142068548;   // 0x0000000142068548

// 0x000000014102A520
static __declspec(noinline) float* sub_000000014102A520(float* pResult)
{
    *pResult = g_0000000142068548;
    return pResult;
}
__forceinline Vec_VA Default()
{
    Vec_VA t;
    return *(const Vec_VA*)sub_000000014102A520((float*)&t);
}
'''
def b260(src='14102C560',add='for (unsigned int i = 0; i < 1; ++i) a[i] += t.a[i];'):
    va='14102B260'
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    i=s.index(f'struct Vec_{va}\n'); j=s.index('};\n',i)+3
    s=s[:i]+f'''struct Vec_{va}
{{
    float a[1];

    Vec_{va}& operator+=(const Vec_{va}& t) {{ {add} return *this; }}
}};
'''+D520.replace('VA',va)+s[j:]
    i=s.index('    __forceinline void Finish()'); j=s.index('\n};\n',i)
    s=s[:i]+'''    __forceinline void Finish()
    {
        if (fCount != 0.0f)
        {
            tMean.a[0] = tSum.a[0] / fCount;
        }
        else
        {
            tMean = Default();
            tSum = Default();
        }
    }'''+s[j:]
    return s.replace('Adds up the integers of','Adds up the values of')
def cut2(s,a,b,new):
    i=s.index(a); j=s.index(b,i); return s[:i]+new+s[j:]
STEP0='    unsigned int nStep = 0;\n    nHash &= nMask;\n'; STEP1='    nHash &= nMask;\n    unsigned int nStep = 0;\n'
def d640():
    src='14102E920'; va='14102D640'
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    s=cut2(s,f'struct Vec_{va}\n','struct Index_' if 'struct Index_' in s[s.index(f'struct Vec_{va}\n'):] else '// An index',f'''struct Vec_{va}
{{
    float fValue;

    Vec_{va}() {{}}
    Vec_{va}(float f) : fValue(f) {{}}
}};
'''+D520.replace('VA',va)+f'''
static __forceinline float MinOf(float a, float b) {{ return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }}
static __forceinline float MaxOf(float a, float b) {{ return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }}

// The smaller of the two.
// 0x0000000141033920
static __declspec(noinline) Vec_{va} sub_0000000141033920(const Vec_{va}& tA, const Vec_{va}& tB)
{{
    return Vec_{va}(MinOf(tA.fValue, tB.fValue));
}}

// The larger of the two.
// 0x0000000141033940
static __declspec(noinline) Vec_{va} sub_0000000141033940(const Vec_{va}& tA, const Vec_{va}& tB)
{{
    return Vec_{va}(MaxOf(tA.fValue, tB.fValue));
}}

''')
    s=s.replace('            nMin.n = 0;\n            nMax.n = 0;\n','            nMin = Default();\n            nMax = Default();\n')
    s=s.replace('nMin = Min(nValue, nMin);','nMin = sub_0000000141033920(nMin, nValue);').replace('nMax = Max(nValue, nMax);','nMax = sub_0000000141033940(nMax, nValue);')
    s=s.replace('nMin','tMin').replace('nMax','tMax').replace('nValue = tView','tValue = tView').replace(', nValue)',', tValue)').replace('largest integer','largest value')
    return s
def dflt(va,N):
    if N==1: return D520.replace('VA',va)
    G='extern float g_0000000142068548;   // 0x0000000142068548\n'
    if N==3: return G+f'''
// 0x0000000141022680
static __declspec(noinline) Vec_{va}* sub_0000000141022680(Vec_{va}* p)
{{
    float v = g_0000000142068548;
    p->x = v;
    p->y = v;
    p->z = v;
    return p;
}}
__forceinline Vec_{va} Default()
{{
    Vec_{va} t;
    return *sub_0000000141022680(&t);
}}
'''
    if N==4: return G+f'''
// 0x000000014102A540
static __declspec(noinline) Vec_{va} sub_000000014102A540()
{{
    Vec_{va} tResult;
    _mm_storeu_ps(&tResult.x, _mm_set1_ps(g_0000000142068548));
    return tResult;
}}
__forceinline Vec_{va} Default() {{ return sub_000000014102A540(); }}
'''
def bounds(va,N):
    src='14102E920'; C='xyzw'[:N]
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    a,b={3:('0000000140943F50','0000000140943F90'),4:('0000000140F5CB70','0000000140F5CBC0')}[N]
    f=lambda n,ad,w,m:f'''
// The component-wise {w} of the two.
// 0x{ad}
static __declspec(noinline) Vec_{va} sub_{ad}(const Vec_{va}& a, const Vec_{va}& b)
{{
    Vec_{va} tResult;
'''+''.join(f'    tResult.{c} = {m}Of(a.{c}, b.{c});\n' for c in C)+'    return tResult;\n}\n'
    s=cut2(s,f'struct Vec_{va}\n','struct Index_',f'struct Vec_{va}\n{{\n'+''.join(f'    float {c};\n' for c in C)+'};\n'+dflt(va,N)+'''
static __forceinline float MinOf(float a, float b) { return _mm_cvtss_f32(_mm_min_ss(_mm_set_ss(a), _mm_set_ss(b))); }
static __forceinline float MaxOf(float a, float b) { return _mm_cvtss_f32(_mm_max_ss(_mm_set_ss(a), _mm_set_ss(b))); }
'''+f(0,a,'minimum','Min')+f(1,b,'maximum','Max')+'\n')
    s=s.replace('            nMin.n = 0;\n            nMax.n = 0;\n','            nMin = Default();\n            nMax = Default();\n')
    s=s.replace('nMin = Min(nValue, nMin);',f'nMin = sub_{a}(nMin, nValue);').replace('nMax = Max(nValue, nMax);',f'nMax = sub_{b}(nMax, nValue);')
    s=s.replace('nMin','tMin').replace('nMax','tMax').replace('nValue = tView','tValue = tView').replace(', nValue)',', tValue)').replace('smallest and largest integer','smallest and largest value of each component')
    i=s.index(f'struct Bounds_{va}\n'); j=s.index('    __forceinline void Finish',i)
    o=4; L=f'struct Bounds_{va}\n{{\n    float fRadiusSq;                        // 0x00\n'
    def g(d,n,sz):
        nonlocal o,L; L+=f'    {d+" "+n+";":<40}// 0x{o:02X}\n'; o+=sz
    g(f'Vec_{va}','tMin',4*N); g(f'Vec_{va}','tMax',4*N); g('unsigned int','nCount',4); assert o%8==0
    g(f'const Handles_{va}*','pRefs',8)
    if N!=1 and BOFF.get(va,0): L+=f'    char unk0x{o:02X}[{BOFF[va]}];\n'; o+=BOFF[va]
    g(f'const Storages_{va}*','pSource',8); g(f'Index_{va}','tStream',4)
    return s[:i]+L+'\n'+s[j:]
BOFF={}
C0='    if (pGrid->nPoints != 0 && sub_0000000140932EE0(pPosition) && IsFinite_14102AF00(fRadius) && fRadius != 0.0f)\n    {\n'
RR='    {\n        pSink->Finish();\n        return;\n    }\n'
def eq(s,k):
    a,b=(EQ0,EQ1) if EQ0 in s else (EQ1,EQ0)
    cur=0 if EQ0 in s else 1
    return s if cur==k else s.replace(a,b)
def early(s,k):
    e1='    if (pGrid->nPoints == 0)\n'+RR+'    if (!sub_0000000140932EE0(pPosition) || !IsFinite_14102AF00(fRadius) || fRadius == 0.0f)\n'+RR+'    {\n'
    e2='    if (pGrid->nPoints == 0)\n'+RR+C0.replace('pGrid->nPoints != 0 && ','')
    e3='    if (pGrid->nPoints == 0 || !sub_0000000140932EE0(pPosition) || !IsFinite_14102AF00(fRadius) || fRadius == 0.0f)\n'+RR+'    {\n'
    F=[C0,e1,e2,e3]; cur=[x for x in F if x in s]; assert cur,'early'
    return s.replace(cur[0],F[k])
def defdirect(s,va,k):
    """k=1: the default is assigned from the callee's own result"""
    if not k: return s
    i=s.index(f'__forceinline Vec_{va} Default()'); j=s.index('}\n',i)+2; body=s[i:j]; s=s[:i]+s[j:]
    import re
    e=re.search(r'return (.*);',body).group(1)
    def r(m):
        return f'{m.group(1)}{{\n{m.group(1)}    Vec_{va} t;\n{m.group(1)}    {m.group(2)} = {e};\n{m.group(1)}}}' if '&t' in e else f'{m.group(1)}{m.group(2)} = {e};'
    return re.sub(r'( +)(\w+) = Default\(\);',r,s)
def opt(s,k,a,b): 
    if k:
        assert a in s,a
        s=s.replace(a,b)
    return s
FS=[('        const float fScale = pGrid->fInverseCellSize;\n',''),('vRadius(fScale * fRadius)','vRadius(pGrid->fInverseCellSize * fRadius)')]
def arr(s,va,N):
    import re
    i=s.index(f'struct Vec_{va}\n'); j=s.index('struct Index_',i); b=s[i:j]
    b=b.replace(''.join(f'    float {c};\n' for c in 'xyzw'[:N]),f'    float a[{N}];\n',1)
    b=re.sub(r'(tResult|a|b)\.([xyzw])\b',lambda m:f'{m.group(1)}.a[{"xyzw".index(m.group(2))}]',b)
    b=re.sub(r'p->([xyzw])\b',lambda m:f'p->a[{"xyzw".index(m.group(1))}]',b).replace('&tResult.a[0]','tResult.a')
    return s[:i]+b+s[j:]
def toggles(s,va):
    """harmless spelling choices: name -> list of (a,b)"""
    T={}
    def add(k,*r):
        if all(a in s for a,b in r): T[k]=list(r)
    L=f'        CellCorner_{va} tLow;\n'; H=f'        CellCorner_{va} tHigh;\n'
    if L not in s: L=L.replace('Corner','Bound'); H=H.replace('Corner','Bound')
    add('hl',(L+H,H+L)); add('hl',(H+L,L+H))
    add('fs',*FS)
    add('ne',('i < nPoints; ++i','i != nPoints; ++i')); add('ne',('i != nPoints; ++i','i < nPoints; ++i'))
    add('st',(STEP0,STEP1)); add('st',(STEP1,STEP0))
    add('h',('        nHash = (nHash + nStep) & nMask;\n','        nHash += nStep;\n        nHash &= nMask;\n')); add('h',('        nHash += nStep;\n        nHash &= nMask;\n','        nHash = (nHash + nStep) & nMask;\n'))
    add('vr',(f'const View_{va}<Vec_{va}> tView',f'const View_{va}<Vec_{va}>& tView')); add('vr',(f'const View_{va}<Vec_{va}>& tView',f'const View_{va}<Vec_{va}> tView'))
    add('it',('inline const T& operator[]','inline T operator[]'))
    add('cp',('const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];','const Cell_14102AF00* const pCell = &pGrid->pCells[(unsigned int)nCell];'),('tCell.','pCell->'))
    add('cp',('const Cell_14102AF00* const pCell = &pGrid->pCells[(unsigned int)nCell];','const Cell_14102AF00& tCell = pGrid->pCells[(unsigned int)nCell];'),('pCell->pPoints','tCell.pPoints'),('pCell->nPoints','tCell.nPoints'))
    add('eq',(EQ0,EQ1)); add('eq',(EQ1,EQ0))
    add('ls',('        Store(&tLow, FloorToInt(vLow));\n        Store(&tHigh, FloorToInt(vHigh));\n','        const Int4 nLow = FloorToInt(vLow);\n        const Int4 nHigh = FloorToInt(vHigh);\n        Store(&tLow, nLow);\n        Store(&tHigh, nHigh);\n'))
    add('rl',('vRadius + vCell','vCell + vRadius')); add('rl',('vCell + vRadius','vRadius + vCell'))
    for x in ('_mm_and_ps(Mask3_14102AF00(), *pPoint)','_mm_and_ps(*pPoint, Mask3_14102AF00())'):
        add('an',(x,'_mm_and_ps(_mm_loadu_ps((const float*)pPoint), Mask3_14102AF00())'))
    add('kd',('        CellKey_14102AF00 tKey;\n'+L+H,L+H+'        CellKey_14102AF00 tKey;\n'))
    D=f'''                            const Decoded_{va} t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
'''
    add('d1',(D,D.split('\n')[0]+'\n'),('(nStorage, pSink','(t.nStorage, pSink'),('tView[nElement]','tView[t.nElement]'))
    P=f'                            const Place_{va} t = pSink->pRefs->Find(nPoint);\n'
    e='                            const unsigned int nElement = t.GetElement();\n'; g='                            const unsigned int nStorage = t.GetStorage();\n'
    add('d2',(D,P+e+g)); add('d3',(D,P+g+e)); add('d4',(D,P.replace(f'Place_{va} t',f'Place_{va}& t')+e+g))
    add('xs',('(pSink->tStream)','(pSink->tStream)'))
    add('ck',('__forceinline bool IsStrideOk','inline bool IsStrideOk'))
    add('sz',('if (pData && IsStrideOk(nStride, sizeof(T)) && nCount)\n            return','if (!pData || !IsStrideOk(nStride, sizeof(T)) || !nCount)\n            return View_'+va+'<T>();\n        return'))
    return T
def app(s,r):
    for a,b in r: s=s.replace(a,b)
    return s
def b740():
    src='14102C560'; va='14102B740'; V=f'Vec_{va}'
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    s=cut2(s,f'struct {V}\n','struct Index_',f'''extern float g_0000000142068548;   // 0x0000000142068548
struct {V}
{{
    float a[2];

    {V}() {{}}
    explicit {V}(float f) {{ a[0] = f; a[1] = f; }}
    {V}(float x, float y) {{ a[0] = x; a[1] = y; }}
    float& operator[](unsigned int i) {{ return a[i]; }}
    const float& operator[](unsigned int i) const {{ return a[i]; }}
    {V}& operator+=(const {V}& t) {{ (*this)[0] += t[0]; (*this)[1] += t[1]; return *this; }}
    {V} operator*(float f) const {{ return {V}(a[0] * f, a[1] * f); }}
    {V} operator/(float f) const {{ return *this * (1.0f / f); }}
}};
''')
    i=s.index('struct Average_'); j=s.index('\n};\n',i)
    s=s[:i]+f'''struct Average_{va}
{{
    float fRadiusSq;                        // 0x00
    {V} tSum;                     // 0x04
    {V} tMean;                    // 0x0C
    float fCount;                           // 0x14
    const Handles_{va}* pRefs;         // 0x18
    const Storages_{va}* pSource;      // 0x20
    Index_{va} tStream;                // 0x28

    __forceinline void Finish()
    {{
        if (fCount != 0.0f)
        {{
            tMean = tSum / fCount;
        }}
        else
        {{
            tMean = {V}(g_0000000142068548);
            tSum = {V}(g_0000000142068548);
        }}
    }}'''+s[j:]
    s=s.replace('Adds up the integers of','Adds up the pairs of values of')
    return app(s,toggles(s,va)['st'])
def ibounds(va,N,minm=0,ctor=1,defm=0,idx=1):
    src='14102E920'; V=f'Vec_{va}'
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    A=(lambda x,i:f'{x}[{i}]') if idx else (lambda x,i:f'{x}.a[{i}]')
    vec=f'''struct {V}
{{
    int a[{N}];

    int& operator[](unsigned int i) {{ return a[i]; }}
    const int& operator[](unsigned int i) const {{ return a[i]; }}
}};
'''
    U=lambda op:'\n'.join('    '+op(i) for i in range(N))
    mn=lambda i:f"{A('t',i)} = {A('a',i)} < {A('b',i)} ? {A('a',i)} : {A('b',i)};"
    mx=lambda i:f"{A('t',i)} = {A('b',i)} > {A('a',i)} ? {A('b',i)} : {A('a',i)};"
    if minm==0: bm,bx=U(mn),U(mx)
    else:
        bm=f'    for (unsigned int i = 0; i < {N}; ++i)\n        '+mn('i'); bx=f'    for (unsigned int i = 0; i < {N}; ++i)\n        '+mx('i')
    fn=lambda n,b:f'__forceinline {V} {n}(const {V}& a, const {V}& b)\n{{\n    {V} t;\n{b}\n    return t;\n}}\n'
    vec+=fn('Min',bm)+fn('Max',bx)
    if N==4:
        vec+=f'''
// 0x0000000141032140
static __declspec(noinline) {V} sub_0000000141032140()
{{
    {V} t;
    _mm_storeu_ps((float*)t.a, _mm_setzero_ps());
    return t;
}}
__forceinline {V} Default() {{ return sub_0000000141032140(); }}
'''
    else:
        z='\n'.join(f'    t.a[{i}] = 0;' for i in range(N)) if defm==0 else f'    for (unsigned int i = 0; i < {N}; ++i)\n        t.a[i] = 0;' if defm==1 else f'    t = {V}();'
        vec+=f'__forceinline {V} Default()\n{{\n    {V} t;\n{z}\n    return t;\n}}\n'
    i=s.index(f'struct {V}\n'); j=s.index('__forceinline Vec_',i); j=s.index('\n',s.index('__forceinline Vec_',j+5))+1
    s=s[:i]+vec+s[j:]
    s=s.replace('            nMin.n = 0;\n            nMax.n = 0;\n','            nMin = Default();\n            nMax = Default();\n')
    s=s.replace('nMin','tMin').replace('nMax','tMax').replace(f'const {V}& nValue',f'const {V}& tValue').replace('(nValue,','(tValue,').replace('smallest and largest integer','smallest and largest integer of each component')
    i=s.index(f'struct Bounds_{va}\n'); j=s.index('    __forceinline void Finish',i)
    o=4; L=f'struct Bounds_{va}\n{{\n    float fRadiusSq;                        // 0x00\n'
    def g(d,n,sz):
        nonlocal o,L; L+=f'    {d+" "+n+";":<40}// 0x{o:02X}\n'; o+=sz
    g(V,'tMin',4*N); g(V,'tMax',4*N); g('unsigned int','nCount',4); assert o%8==0
    g(f'const Handles_{va}*','pRefs',8); g(f'const Storages_{va}*','pSource',8); g(f'Index_{va}','tStream',4)
    return s[:i]+L+'\n'+s[j:]
def d780():
    src='14101DC80'; va='14101D780'
    s=open(R+f'queue/matched/{src}/candidate.cpp').read().replace(src,va)
    s=cut2(s,'__forceinline void Store3(','__forceinline Float4 LoadFloat4','''__forceinline void Store3(V3* p, __m128 v)
{
    _mm_storel_pi((__m64*)p, v);
    _mm_store_ss(&p->z, _mm_movehl_ps(v, v));
}
__forceinline Float4 Load3(const V3* p) { return Float4(_mm_movelh_ps(_mm_loadl_pi(_mm_setzero_ps(), (const __m64*)p), _mm_load_ss(&p->z))); }
// One over the square root, from the estimate and one Newton step; 0 and infinity keep the estimate's own result.
__forceinline Float4 InverseSqrt(const Float4& v)
{
    const __m128 vEstimate = _mm_rsqrt_ps(v.m);
    const __m128 vUsable = _mm_and_ps(_mm_cmpneq_ps(v.m, _mm_set1_ps(__builtin_inff())), _mm_cmpneq_ps(v.m, _mm_setzero_ps()));
    const __m128 vProduct = _mm_and_ps(vUsable, _mm_mul_ps(_mm_mul_ps(v.m, vEstimate), vEstimate));
    return Float4(_mm_mul_ps(_mm_sub_ps(_mm_set1_ps(3.0f), vProduct), _mm_mul_ps(vEstimate, _mm_set1_ps(0.5f))));
}
''').replace('__builtin_inff()','INFINITY').replace('#include <emmintrin.h>\n','#include <emmintrin.h>\n#include <math.h>\n')
    i=s.index(f'struct Directions_{va}'); j=s.index('// Adds up the directions away',i)
    s=s[:i]+f'''struct Directions_{va}
{{
    float fRadiusSq;                        // 0x00
    V3 tTotal;                              // 0x04
    int nTotal;                             // 0x10
    const Handles_{va}* pRefs;         // 0x18
    const Storages_{va}* pSource;      // 0x20
    Index_{va} tStream;                // 0x28

    __forceinline void Finish()
    {{
        if (nTotal == 0)
        {{
            V3 tDefault;
            tTotal = *sub_0000000141022680(&tDefault);
        }}
    }}
}};
'''+s[j:]
    i=s.index('                    unsigned int nPending = pSink->nPending;\n'); j=s.index('\n    pSink->Finish();\n}',i)
    s=s[:i]+f'''                    Float4 vTotal = Load3(&pSink->tTotal);
                    int nTotal = pSink->nTotal;
                    for (unsigned int i = 0; i != nPoints; ++i, ++pPoint)
                    {{
                        const Float4 vOffset = vPosition - Float4(*pPoint);
                        const Float4 vSquares = vOffset * vOffset;
                        const Float4 vSquare(_mm_add_ps(_mm_add_ps(_mm_shuffle_ps(vSquares.m, vSquares.m, 0), _mm_shuffle_ps(vSquares.m, vSquares.m, 0x55)), _mm_shuffle_ps(vSquares.m, vSquares.m, 0xAA)));
                        if (_mm_ucomigt_ss(vRadiusSq, vSquare.m))
                        {{
                            const unsigned int nPoint = ((const unsigned int*)pPoint)[3];
                            const Decoded_{va} t = Decode(pSink->pRefs->Find(nPoint));
                            const unsigned int nElement = t.nElement;
                            const unsigned int nStorage = t.nStorage;
                            const Float4 vDirection(_mm_and_ps((InverseSqrt(vSquare) * vOffset).m, _mm_cmplt_ps(vTiny, vSquare.m)));
                            const View_{va}<Vec_{va}> tView = pSink->pSource->GetStream<Vec_{va}>(nStorage, pSink->tStream);
                            vTotal = vTotal + vDirection * Float4(_mm_load1_ps(&tView[nElement].n));
                            ++nTotal;
                        }}
                    }}
                    Store3(&pSink->tTotal, vTotal.m);
                    pSink->nTotal = nTotal;
                }}
            }}
        }}
    }}'''+s[j:]
    return s.replace('weighted by its value, 64 at a time.','weighted by its value.')
