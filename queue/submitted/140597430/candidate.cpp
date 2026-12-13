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

struct RefCount_140597430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Element_140597430
{
    void* pData;                            // 0x00
    unsigned long long nCount;              // 0x08
    long long nHandle;                      // 0x10, negative when the storage is not owned
    char pad18[0x60 - 0x18];
    RefCount_140597430* pRep;               // 0x60 (weak reference)
};

// Destroys the elements in [pBegin, pEnd): drops each weak reference, then frees owned storage.
// 0x0000000140597430
void sub_0000000140597430(Element_140597430* pBegin, Element_140597430* pEnd)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        RefCount_140597430* pRep = pBegin->pRep;
        if (pRep && _InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
            pRep->DeleteThis();
        if (pBegin->nHandle >= 0)
        {
            void* pMemory = pBegin->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
            pBegin->pData = 0;
        }
    }
}
