extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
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

struct RefCount_140534B50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;                         // 0x08
    long nWeaks;                        // 0x0C
};
struct Element_140534B50
{
    void* pObject;                      // 0x00
    RefCount_140534B50* pRefCount;      // 0x08
    char aRest[0x30];                   // 0x10
};
struct Array_140534B50
{
    Element_140534B50* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

// Drops the weak reference each element holds, then frees the array's own storage when it owns it.
// 0x0000000140534B50
void sub_0000000140534B50(Array_140534B50* pArray)
{
    Element_140534B50* pEnd = pArray->pData + pArray->nSize;
    for (Element_140534B50* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        RefCount_140534B50* pRefCount = pElement->pRefCount;
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140B3AC60()->Free(pData);
        pArray->pData = 0;
    }
}
