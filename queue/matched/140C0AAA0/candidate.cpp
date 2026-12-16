struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
extern void* g_00000001417CBF80[];   // 0x00000001417CBF80

struct Entry_140C0AAA0
{
    void* pVtable;                          // 0x00
    char aMember08[0x30];                   // 0x08
};

struct Array_140C0AAA0
{
    Entry_140C0AAA0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140C0AAA0
void sub_0000000140C0AAA0(Array_140C0AAA0* pArray)
{
    Entry_140C0AAA0* pFirst = pArray->pData;
    Entry_140C0AAA0* pLast = pFirst + pArray->nSize;
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->pVtable = g_00000001417CBF80;
        sub_0000000140A7CCF0(pFirst->aMember08);
        pFirst->pVtable = (void*)g_000000014176C5F0;
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}
