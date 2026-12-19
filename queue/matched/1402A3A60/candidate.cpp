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

struct Buffer
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
};

class RefCount_0000000140847080
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedPtr_1402A3A60
{
    ~SharedPtr_1402A3A60()
    {
        RefCount_0000000140847080* pCount = pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pCount->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pCount->DeleteThis();
        }
    }

    void* pObject;                              // 0x00
    RefCount_0000000140847080* pRefCount;       // 0x08
};

struct SharedVector_1402A3A60
{
    SharedPtr_1402A3A60* pData;                 // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10, negative: storage not owned
};

// Destroys a vector of shared pointers: releases each element, then frees the storage when the vector owns it.
// 0x00000001402A3A60
void sub_00000001402A3A60(SharedVector_1402A3A60* pVector)
{
    for (SharedPtr_1402A3A60* pIt = pVector->pData, *pEnd = pVector->pData + pVector->nCount; pIt != pEnd; ++pIt)
        pIt->~SharedPtr_1402A3A60();
    if (pVector->nCapacity >= 0)
    {
        void* pMemory = pVector->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pVector->pData = nullptr;
    }
}
