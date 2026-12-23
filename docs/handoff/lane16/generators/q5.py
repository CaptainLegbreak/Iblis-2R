import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q4
V='1409B5FC0'
FD='''    __forceinline ~New_X()
    {
        if (p && p->nRefs-- == 1)
        {
            p->Destroy(0);
            if (g_0000000141DE7278)
                g_0000000141DE7278(p, 0);
            else
                sub_00000001407E3030(p, 0);
        }
    }
'''
def gen():
    G=dict(q4.gen()); s=G['1100110']
    i=s.index('    __forceinline ~New_%s()'%V); j=s.index('    __forceinline operator const',i)
    s=s[:i]+FD.replace('_X','_'+V).replace('p->nRefs-- == 1','(*(std::atomic<int>*)&p->nRefs)-- == 1')+s[j:]
    H='''// The characters of a text, or null.
__forceinline const char* A_X(const Shared_0000000140614050* p)
{
    const char* sz = nullptr;
    if (p)
    {
        sz = p->aText;
        if (p->nLength < 0)
            sz = *(const char* const*)sz;
    }
    return sz;
}
__forceinline const char* B_X(const Shared_0000000140614050* p) { return p->nLength < 0 ? *(const char* const*)p->aText : p->aText; }
__forceinline const char* C_X(const Shared_0000000140614050& t) { return t.nLength < 0 ? *(const char* const*)t.aText : t.aText; }
__forceinline const char* E_X(const Shared_0000000140614050* p)
{
    const char* sz = p->aText;
    if (p->nLength < 0)
        sz = *(const char* const*)sz;
    return sz;
}
__forceinline const char* F_X(const Shared_0000000140614050* p)
{
    if (!p)
        return nullptr;
    const char* sz = p->aText;
    if (p->nLength < 0)
        sz = *(const char* const*)sz;
    return sz;
}
'''
    AC=['tPath.Data()','Data_140800250(tPath.tRef.pShared)','A_X(tPath.tRef.pShared)','B_X(tPath.tRef.pShared)','C_X(*tPath.tRef.pShared)','E_X(tPath.tRef.pShared)','F_X(tPath.tRef.pShared)','tPath.tRef->Data()']
    k=s.index('\n// The real path of a path: a'); s=s[:k]+'\n'+H+s[k+1:]
    a=re.search(r'if \(IsWhole_X\((.*?)\)\)\n'.replace('_X','_'+V),s); b=re.search(r'Copy_X\(szRest, sizeof\(szRest\), (.*?)\);\n'.replace('_X','_'+V),s); c=re.search(r'sub_0000000140BC6CC0\(szWhole, sizeof\(szWhole\), (.*?)\);\n',s)
    for x,y,z in itertools.product(range(8),repeat=3):
        t=s.replace(a.group(0),a.group(0).replace(a.group(1),AC[x])).replace(b.group(0),b.group(0).replace(b.group(1),AC[y])).replace(c.group(0),c.group(0).replace(c.group(1),AC[z]))
        yield '%d%d%d'%(x,y,z),t.replace('_X(','_%s('%V)
