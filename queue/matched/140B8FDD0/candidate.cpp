struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern void* g_00000001416DE220[];   // 0x00000001416DE220

struct Entry_140B8FDD0
{
    void* pVtable;                          // 0x00
    char aMember08[0x30];                   // 0x08
};

struct Array_140B8FDD0
{
    Entry_140B8FDD0* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

// 0x0000000140B8FDD0
void sub_0000000140B8FDD0(Array_140B8FDD0* pArray)
{
    Entry_140B8FDD0* pFirst = pArray->pData;
    Entry_140B8FDD0* pLast = pFirst + pArray->nSize;
    for (; pFirst != pLast; ++pFirst)
    {
        pFirst->pVtable = g_00000001416DE220;
        sub_0000000140A02FE0(pFirst->aMember08);
        pFirst->pVtable = (void*)g_000000014167F0C8;
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = 0;
    }
}
