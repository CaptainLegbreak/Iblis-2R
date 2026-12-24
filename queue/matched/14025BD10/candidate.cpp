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

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

class RefCount_00000001407D5F40
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_14025BD10
{
    ~SharedPtr_14025BD10()
    {
        RefCount_00000001407D5F40* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_00000001407D5F40* pRefCount;       // 0x08
};

struct SharedVector_14025BD10
{
    SharedPtr_14025BD10* pData;                 // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10, negative: storage not owned
};

// Destroys a vector of shared pointers: releases each element, then frees the storage when the vector owns it.
// 0x000000014025BD10
void sub_000000014025BD10(SharedVector_14025BD10* pVector)
{
    for (SharedPtr_14025BD10* pIt = pVector->pData, *pEnd = pVector->pData + pVector->nCount; pIt != pEnd; ++pIt)
        pIt->~SharedPtr_14025BD10();
    if (pVector->nCapacity >= 0)
    {
        void* pMemory = pVector->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pVector->pData = nullptr;
    }
}
