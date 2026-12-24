import itertools,re,sys; sys.path.insert(0,'/root/s/tx'); import q1
C=open('/home/claude/iblis-2r/work/14078F130/candidate.cpp').read()
def gen(V='140943370'):
    T='14078F130'
    pre=C
    i=pre.index('// The real path of a path below one'); 
    callee=pre[i:]
    m=pre.index('struct Mounts_14078F130\n'); me=pre.index('};\n',m)+3
    pre=pre[:m]+'''struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
};
struct StringArray_14005CB50
{
    String_000000014005D040* pData;         // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
};
struct Mounts_14078F130
{
    unsigned char pad00[0x28];
    Mount_14078F130** ppMounts;             // 0x28
    unsigned int nMounts;                   // 0x30
    unsigned char pad34[0x24];
    StringArray_14005CB50 tPaths;           // 0x58

    Text_14078F130 sub_000000014078F130(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const;
    Text_14078F130 sub_0000000140943370(const Text_14078F130& tPath, SharedRef_00000001405A5060* pFound) const;
};
'''+pre[me:i]
    callee=callee.replace('\nText_14078F130 Mounts_14078F130::','\n__declspec(noinline) Text_14078F130 Mounts_14078F130::')
    b=q1.B[q1.B.index('unsigned int sub_00000001405A5020('):q1.B.index('struct Mounts_14078F130\n')]
    tg=q1.B[q1.B.index('// The real path of a path: a whole one'):].replace('Text_X','Text_14078F130')
    b=b.replace('@CP@','const unsigned long long nCopy = nLength < n - 1 ? nLength : n - 1;').replace('@WH@',"return IsSlash_X(sz[0]) || (sz[0] && sz[1] == ':' && IsSlash_X(sz[2]));")
    tg=tg.replace('@FOR@','for (const String_000000014005D040 *p = tPaths.pData, *pEnd = p + tPaths.nCount; p != pEnd; ++p)')
    MK=['''__forceinline Text_Y Make_X(const char* sz)
{
    if (!sz || !*sz)
        return Text_Y();
    Text_Y tRaw;
    return Text_Y((Text_Y&&)*sub_00000001407737E0(&tRaw, sz));
}
''','''// A text from characters, or an empty one.
struct New_X : Text_Y
{
    __forceinline New_X(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_X tRaw;
            Take(*sub_00000001407737E0(&tRaw, sz));
        }
    }
    __forceinline void Take(Text_Y& t)
    {
        Shared_00000001405A5060* pNew = t.tRef.pShared;
        tRef.pShared = pNew;
        t.tRef.pShared = nullptr;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    }
};
''','''// A text from characters, or an empty one.
struct New_X : Text_Y
{
    __forceinline New_X(const char* sz)
    {
        Shared_00000001405A5060* pNew = nullptr;
        if (sz && *sz)
        {
            Raw_X tRaw;
            Text_Y& t = *sub_00000001407737E0(&tRaw, sz);
            pNew = t.tRef.pShared;
            t.tRef.pShared = nullptr;
            sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
        }
        tRef.pShared = pNew;
    }
};
''','''__forceinline Shared_00000001405A5060* Make_X(const char* sz)
{
    if (!sz || !*sz)
        return nullptr;
    Raw_X tRaw;
    Text_Y& t = *sub_00000001407737E0(&tRaw, sz);
    Shared_00000001405A5060* pNew = t.tRef.pShared;
    t.tRef.pShared = nullptr;
    sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    return pNew;
}
struct New_X : Text_Y
{
    __forceinline New_X(const char* sz) { tRef.pShared = Make_X(sz); }
};
''','''// A text from characters, or an empty one.
struct New_X : Text_Y
{
    __forceinline New_X(const char* sz)
    {
        if (sz && *sz)
        {
            Raw_X tRaw;
            Swap(*sub_00000001407737E0(&tRaw, sz));
        }
    }
    __forceinline void Swap(Text_Y& t)
    {
        Shared_00000001405A5060* pOld = tRef.pShared;
        tRef.pShared = t.tRef.pShared;
        t.tRef.pShared = pOld;
        sub_00000001405AD780((SharedRef_00000001405A5060*)&t, nullptr);
    }
};
''']
    RAW='''Text_Y* sub_00000001407737E0(void* pText, const char* szText);   // 0x00000001407737E0
struct Raw_X
{
    Shared_00000001405A5060* p;             // 0x00

    __forceinline ~Raw_X()
    {
        if (p)
            p->Release();
    }
};
'''
    DD=['const char* sz = nullptr;' ,]
    for (mi,mk),nd,l,ex,cal in itertools.product(enumerate(MK),range(4),range(3),(0,1),(0,1)):
        t=tg.replace('tPath.Length() == 0',['tPath.Length() == 0','!tPath.tRef.pShared || tPath.tRef->Length() == 0','!tPath.Length()'][l])
        call='Make_X(szRest)' if mi==0 else 'New_X(szRest)'
        t=t.replace('Text_14078F130(szRest)',call)
        if ex: t=t.replace('                return sub_000000014078F130(%s, pFound);'%call,'            {\n                const %s tRest%s;\n                return sub_000000014078F130(tRest, pFound);\n            }'%(('Text_Y','(Make_X(szRest))') if mi==0 else ('New_X','(szRest)')))
        t=t.replace('tPath.Data()',['tPath.Data()','Data_14078F130(tPath.tRef.pShared)','tPath.tRef->Data()','D_X(tPath.tRef.pShared)'][nd])
        ext='''__forceinline const char* D_X(const Shared_00000001405A5060* p)
{
    const char* pText = p->aText;
    if (p->nLength < 0)
        pText = *(const char* const*)pText;
    return pText;
}
''' if nd==3 else ''
        s=pre+(callee if cal else '')+RAW+mk+b+ext+t
        s=s.replace('unsigned int sub_00000001405A5020','struct Rec_1405A5020;\nunsigned int sub_00000001405A5020',1).replace('#include <atomic>\n','#include <atomic>\n#include <string.h>\n')
        yield '%d%d%d%d%d'%(mi,nd,l,ex,cal),s.replace('_X','_'+V).replace('_Y','_14078F130')
