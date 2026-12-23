import itertools,sys; sys.path.insert(0,'/root/s/tx'); import ea
B=next(s for l,s in ea.gen() if l=='b000')
FT=ea.T['b']; assert FT in B
LP='''    for (unsigned long long n = nCount; n; --n, ++pId, ++pOut)
    {
        unsigned int nId = *pId;
'''
assert LP in B
L0=B[B.index('__forceinline unsigned int Length_140EA60C0'):B.index('// The characters of a shared')]
D0=B[B.index('__forceinline const char* Data_140EA60C0'):B.index('// Looks up each name')]
CT='''    __forceinline TextView_141083170() {}
    __forceinline TextView_141083170(const char* p, unsigned int n) : pText(p), nLength(n) {}
    __forceinline TextView_141083170(const TextView_141083170& t) : pText(t.pText), nLength(t.nLength) {}
};
struct Value_140EA60C0'''
TT={'b':FT,'c':ea.T['c'],
'm':'        const TextView_141083170 tName = View_140EA60C0(pText);\n',
'M':'        const NameSlot_140EA60C0& tSlot = pPool->ppPages[nId >> 7][nId & 0x7F];\n        const TextView_141083170 tName = View_140EA60C0(tSlot.pText);\n',
'v':'        TextView_141083170 tName = MView_140EA60C0(pText);\n',
'x':'        TextView_141083170 tName = XView_140EA60C0(pText);\n',
'y':'        TextView_141083170 tName(YView_140EA60C0(pText));\n',
}
VF='''__forceinline TextView_141083170 View_140EA60C0(const SharedText_140EA60C0* p) { return TextView_141083170(Data_140EA60C0(p), Length_140EA60C0(p)); }
__forceinline TextView_141083170 MView_140EA60C0(const SharedText_140EA60C0* p)
{
    TextView_141083170 t;
    t.pText = Data_140EA60C0(p);
    t.nLength = Length_140EA60C0(p);
    return t;
}
__forceinline TextView_141083170 XView_140EA60C0(const SharedText_140EA60C0* p)
{
    const unsigned int n = Length_140EA60C0(p);
    const char* s = Data_140EA60C0(p);
    return TextView_141083170(s, n);
}
struct Pair_140EA60C0 { const char* p; unsigned int n; };
__forceinline TextView_141083170 YView_140EA60C0(const SharedText_140EA60C0* p)
{
    Pair_140EA60C0 t = { Data_140EA60C0(p), Length_140EA60C0(p) };
    return TextView_141083170(t.p, t.n);
}
'''
LL={'0':LP,'i':'''    for (unsigned int i = 0; i < nCount; ++i, ++pOut)
    {
        unsigned int nId = pId[i];
''','j':'''    for (unsigned int i = 0; i < nCount; ++i)
    {
        unsigned int nId = pId[i];
''','k':'''    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nId = ((const unsigned int*)tIds.pData)[i];
'''}
def gen():
    for t,l,d in itertools.product(TT,LL,ea.D):
        s=B.replace(FT,TT[t]).replace(LP,LL[l]).replace(ea.D0,ea.D[d])
        if t not in 'bc': s=s.replace('};\n\nstruct Value_140EA60C0',CT,1).replace('// Looks up each name',VF+'// Looks up each name',1)
        if l in 'jk': s=s.replace('*pOut = *pValue','pOut[i] = *pValue')
        if t=='M': s=s.replace('        SharedText_140EA60C0* pText = pPool->ppPages[nId >> 7][nId & 0x7F].pText;\n','')
        yield t+l+str(d),s
