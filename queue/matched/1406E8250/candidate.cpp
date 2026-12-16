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

class Shared_1406E8250
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Destroy();
    int nUnknown08;
    long volatile nRefs;                    // 0x0C
};

struct Entry_1406E8250
{
    void* pKey;                             // 0x00
    Shared_1406E8250* pShared;              // 0x08
};

struct Array_1406E8250
{
    Entry_1406E8250* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10 (negative: storage not owned)
};

// Destroys the array: drops each entry's reference, then frees owned storage.
// 0x00000001406E8250
void sub_00000001406E8250(Array_1406E8250* pThis)
{
    Entry_1406E8250* pEnd = pThis->pData + pThis->nCount;
    for (Entry_1406E8250* pEntry = pThis->pData; pEntry != pEnd; ++pEntry)
    {
        Shared_1406E8250* pShared = pEntry->pShared;
        if (pShared && _InterlockedExchangeAdd(&pShared->nRefs, -1) == 1)
        {
            pShared->Destroy();
        }
    }
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pThis->pData = nullptr;
    }
}
