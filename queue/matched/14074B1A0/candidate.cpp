
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct RefCount_000000014074B1A0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_14074B1A0
{
    void* pShared;                          // 0x00
    RefCount_000000014074B1A0* pRep;        // 0x08
    char _unk0x10[0x08];
    void* pData;                            // 0x18
    unsigned long long nCount;              // 0x20
    long long nCapacity;                    // 0x28, negative: storage not owned
};

// Destructor: frees the owned buffer at +0x18, then drops the shared reference at +0x00.
// 0x000000014074B1A0
void sub_000000014074B1A0(Object_14074B1A0* pThis)
{
    if (pThis->nCapacity >= 0)
    {
        void* pMemory = pThis->pData;
        sub_0000000140B3AC60()->Free(pMemory);
    }
    RefCount_000000014074B1A0* pRep = pThis->pRep;
    if (pRep)
    {
        if (_InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
                pRep->DeleteThis();
        }
    }
}
