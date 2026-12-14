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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_1405A3480
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void DeleteThis();
    long nUses;                         // 0x08
    long nWeaks;                        // 0x0C
};
struct Element_1405A3480
{
    void* pObject;                      // 0x00
    RefCount_1405A3480* pRefCount;      // 0x08
    char aRest[0x30];                   // 0x10
};
struct Array_1405A3480
{
    Element_1405A3480* pData;           // 0x00
    unsigned long long nSize;           // 0x08
    long long nCapacity;                // 0x10
};

// Drops the weak reference each element holds, then frees the array's own storage when it owns it.
// 0x00000001405A3480
void sub_00000001405A3480(Array_1405A3480* pArray)
{
    Element_1405A3480* pEnd = pArray->pData + pArray->nSize;
    for (Element_1405A3480* pElement = pArray->pData; pElement != pEnd; ++pElement)
    {
        RefCount_1405A3480* pRefCount = pElement->pRefCount;
        if (pRefCount && _InterlockedExchangeAdd(&pRefCount->nWeaks, -1) == 1)
            pRefCount->DeleteThis();
    }
    if (pArray->nCapacity >= 0)
    {
        void* pData = pArray->pData;
        sub_0000000140BB4BD0()->Free(pData);
        pArray->pData = 0;
    }
}
