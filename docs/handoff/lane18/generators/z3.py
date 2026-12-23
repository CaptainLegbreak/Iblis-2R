from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
# 14097ACC0: copy assignment, 0x38-byte entries
s=open('/home/claude/iblis-2r/queue/matched/1404D5150/candidate.cpp').read()
s=s[s.index("// Copy assignment of a vector"):]
v='14097ACC0'
a=s.index("IAllocator_415AEB00* sub_0000000140BB4BD0();"); b=s.index("struct Vector_1404D5150")
s=s[:a]+'''extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

union Tagged14005F1C0;
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct ICallable_14097ACC0
{
    virtual void Destroy(int nFlags);
};
// A function object: in the slot itself, or on the heap when bit 0 is set.
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
    unsigned long long aWords[5];

    __forceinline ~Tagged14005F1C0()
    {
        ICallable_14097ACC0* pObject = bHeap ? reinterpret_cast<ICallable_14097ACC0*>(nValue & ~1ull) : reinterpret_cast<ICallable_14097ACC0*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0(this);
        }
    }
};
struct Record_14097ACC0
{
    int n00;                                // 0x00
    int n08;                                // 0x08
    alignas(8) Tagged14005F1C0 tCallback;   // 0x10
};
struct Entry_14097B4B0;
Entry_14097B4B0* sub_000000014097B4B0(const Entry_14097B4B0* pFirst, const Entry_14097B4B0* pLast, Entry_14097B4B0* pDest);   // 0x000000014097B4B0
Record_14097ACC0* sub_000000014097B410(const Record_14097ACC0* pFirst, const Record_14097ACC0* pLast, Record_14097ACC0* pDest);   // 0x000000014097B410

static __forceinline void Destroy(Record_14097ACC0* pFirst, Record_14097ACC0* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_14097ACC0();
}
static __forceinline Record_14097ACC0* CopyNew(const Record_14097ACC0* pFirst, const Record_14097ACC0* pLast, Record_14097ACC0* pDest)
{
    return (Record_14097ACC0*)sub_000000014097B4B0((const Entry_14097B4B0*)pFirst, (const Entry_14097B4B0*)pLast, (Entry_14097B4B0*)pDest);
}

'''+s[b:]
s=s.replace("Record_1404D5300","Record_14097ACC0").replace("sub_00000001404D5300","sub_000000014097B410").replace("1404D5150",v).replace("0x78-byte records","0x38-byte entries").replace("(Hold5(this != &tOther))","(this != &tOther)")
s=rep(s,"    int n00;                                // 0x00\n    int n08; ","    int n00;                                // 0x00\n    int n04;                                // 0x04\n    int n08; ")
s=rep(s,'''                void* pMemory = pData;
                sub_0000000140BB4BD0()->Free(pMemory);
                pData = nullptr;
''','''                if (pData)
                    reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Free(pData);
                pData = nullptr;
''')
i=s.index("            const unsigned long long nNew = tOther.nSize;"); j=s.index("            nSize = tOther.nSize;",i)
s=s[:i]+'''            Record_14097ACC0* pNew = nullptr;
            if (tOther.nSize * sizeof(Record_14097ACC0))
                pNew = (Record_14097ACC0*)reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141D0CEA0)->Alloc(tOther.nSize * sizeof(Record_14097ACC0), 8);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
'''+s[j:]
w(v,'a0',s)
w(v,'a1',s.replace("            if (tOther.nSize * sizeof(Record_14097ACC0))\n                pNew = (Record_14097ACC0*)","            const unsigned long long nBytes = tOther.nSize * sizeof(Record_14097ACC0);\n            if (nBytes)\n                pNew = (Record_14097ACC0*)").replace("->Alloc(tOther.nSize * sizeof(Record_14097ACC0), 8)","->Alloc(nBytes, 8)"))
# 1406FED90
s=open('/home/claude/iblis-2r/queue/matched/1405C69E0/candidate.cpp').read(); print(s)
