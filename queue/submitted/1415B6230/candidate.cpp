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

class RefCount_1415B6230
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_1415B6230
{
    void* pObject;                          // 0x00
    RefCount_1415B6230* pRefCount;          // 0x08
};

struct Vector_1415B6230
{
    SharedRef_1415B6230* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
};
extern Vector_1415B6230 g_0000000141E28FA0;   // 0x0000000141E28FA0

// Exit-time destructor of a global vector of shared references: releases every reference, then frees the storage.
// 0x00000001415B6230
void sub_00000001415B6230()
{
    SharedRef_1415B6230* pRef = g_0000000141E28FA0.pData;
    SharedRef_1415B6230* pEnd = pRef + g_0000000141E28FA0.nSize;
    for (; pRef != pEnd; ++pRef)
    {
        RefCount_1415B6230* pCount = pRef->pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
    if (!(g_0000000141E28FA0.nCapacity & 0x8000000000000000ull))
    {
        SharedRef_1415B6230* pData = g_0000000141E28FA0.pData;
        sub_0000000140BB4BD0()->Free(pData);
        g_0000000141E28FA0.pData = nullptr;
    }
}
