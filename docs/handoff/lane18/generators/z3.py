from atom import w,W
def rep(s,a,b):
    assert a in s,a[:80]
    return s.replace(a,b)
# 140908280: copy assignment, 0x38-byte entries
s=open('/home/claude/iblis-2r/queue/matched/140488A30/candidate.cpp').read()
s=s[s.index("// Copy assignment of a vector"):]
v='140908280'
a=s.index("IAllocator_415AEB00* sub_0000000140B3AC60();"); b=s.index("struct Vector_140488A30")
s=s[:a]+'''extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct ICallable_140908280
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
        ICallable_140908280* pObject = bHeap ? reinterpret_cast<ICallable_140908280*>(nValue & ~1ull) : reinterpret_cast<ICallable_140908280*>(this);
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70(this);
        }
    }
};
struct Record_140908280
{
    int n00;                                // 0x00
    int n08;                                // 0x08
    alignas(8) Tagged14005F1C0 tCallback;   // 0x10
};
struct Entry_140908A70;
Entry_140908A70* sub_0000000140908A70(const Entry_140908A70* pFirst, const Entry_140908A70* pLast, Entry_140908A70* pDest);   // 0x0000000140908A70
Record_140908280* sub_00000001409089D0(const Record_140908280* pFirst, const Record_140908280* pLast, Record_140908280* pDest);   // 0x00000001409089D0

static __forceinline void Destroy(Record_140908280* pFirst, Record_140908280* pLast)
{
    for (; pFirst != pLast; ++pFirst)
        pFirst->~Record_140908280();
}
static __forceinline Record_140908280* CopyNew(const Record_140908280* pFirst, const Record_140908280* pLast, Record_140908280* pDest)
{
    return (Record_140908280*)sub_0000000140908A70((const Entry_140908A70*)pFirst, (const Entry_140908A70*)pLast, (Entry_140908A70*)pDest);
}

'''+s[b:]
s=s.replace("Record_140488BE0","Record_140908280").replace("sub_0000000140488BE0","sub_00000001409089D0").replace("140488A30",v).replace("0x78-byte records","0x38-byte entries").replace("(Hold5(this != &tOther))","(this != &tOther)")
s=rep(s,"    int n00;                                // 0x00\n    int n08; ","    int n00;                                // 0x00\n    int n04;                                // 0x04\n    int n08; ")
s=rep(s,'''                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
''','''                if (pData)
                    reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Free(pData);
                pData = nullptr;
''')
i=s.index("            const unsigned long long nNew = tOther.nSize;"); j=s.index("            nSize = tOther.nSize;",i)
s=s[:i]+'''            Record_140908280* pNew = nullptr;
            if (tOther.nSize * sizeof(Record_140908280))
                pNew = (Record_140908280*)reinterpret_cast<IAllocator_415AEB00*>(&g_0000000141C1DCD0)->Alloc(tOther.nSize * sizeof(Record_140908280), 8);
            CopyNew(tOther.pData, tOther.pData + tOther.nSize, pNew);
'''+s[j:]
w(v,'a0',s)
w(v,'a1',s.replace("            if (tOther.nSize * sizeof(Record_140908280))\n                pNew = (Record_140908280*)","            const unsigned long long nBytes = tOther.nSize * sizeof(Record_140908280);\n            if (nBytes)\n                pNew = (Record_140908280*)").replace("->Alloc(tOther.nSize * sizeof(Record_140908280), 8)","->Alloc(nBytes, 8)"))
# 14068F160
s=open('/home/claude/iblis-2r/queue/matched/140557E30/candidate.cpp').read(); print(s)
