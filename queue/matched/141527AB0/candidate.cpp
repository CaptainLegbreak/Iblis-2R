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

class RefCount_141527AB0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();

    long volatile nUses;    // 0x08
    long volatile nWeaks;   // 0x0C
};

struct SharedRef_141527AB0
{
    void* pObject;                          // 0x00
    RefCount_141527AB0* pRefCount;          // 0x08
};

struct Vector_141527AB0
{
    SharedRef_141527AB0* pData;             // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: storage not owned
};
extern Vector_141527AB0 g_0000000141D39D20;   // 0x0000000141D39D20

// Exit-time destructor of a global vector of shared references: releases every reference, then frees the storage.
// 0x0000000141527AB0
void sub_0000000141527AB0()
{
    SharedRef_141527AB0* pRef = g_0000000141D39D20.pData;
    SharedRef_141527AB0* pEnd = pRef + g_0000000141D39D20.nSize;
    for (; pRef != pEnd; ++pRef)
    {
        RefCount_141527AB0* pCount = pRef->pRefCount;
        if (pCount && _InterlockedExchangeAdd(&pCount->nUses, -1) == 1)
        {
            pCount->Destroy();
            if (_InterlockedExchangeAdd(&pCount->nWeaks, -1) == 1)
                pCount->DeleteThis();
        }
    }
    if (!(g_0000000141D39D20.nCapacity & 0x8000000000000000ull))
    {
        SharedRef_141527AB0* pData = g_0000000141D39D20.pData;
        sub_0000000140B3AC60()->Free(pData);
        g_0000000141D39D20.pData = nullptr;
    }
}
