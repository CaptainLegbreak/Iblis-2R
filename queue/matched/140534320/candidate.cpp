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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_140534320
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_140534320
{
    void* pObject;                          // 0x00
    RefCount_140534320* pRep;               // 0x08 (weak reference)
    char pad10[0x30 - 0x10];
};

struct Array_140534320
{
    Element_140534320* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
};

// Drops each element's weak reference, then frees the storage when the array owns it.
// 0x0000000140534320
void sub_0000000140534320(Array_140534320* pArray)
{
    Element_140534320* pBegin = pArray->pData;
    Element_140534320* pEnd = pBegin + pArray->nCount;
    for (; pBegin != pEnd; ++pBegin)
    {
        RefCount_140534320* pRep = pBegin->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
    }
    if (pArray->nHandle >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = 0;
    }
}
