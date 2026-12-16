extern "C" long _InterlockedExchangeAdd(long volatile* Addend, long Value);
#pragma intrinsic(_InterlockedExchangeAdd)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1405A2C50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_1405A2C50
{
    void* pObject;                          // 0x00
    RefCount_1405A2C50* pRep;               // 0x08 (weak reference)
    char pad10[0x30 - 0x10];
};

struct Array_1405A2C50
{
    Element_1405A2C50* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Drops each element's weak reference, then frees the storage when the array owns it.
// 0x00000001405A2C50
void sub_00000001405A2C50(Array_1405A2C50* pArray)
{
    Element_1405A2C50* pBegin = pArray->pData;
    Element_1405A2C50* pEnd = pBegin + pArray->nCount;
    for (; pBegin != pEnd; ++pBegin)
    {
        RefCount_1405A2C50* pRep = pBegin->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    if (pArray->nHandle >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = 0;
    }
}
