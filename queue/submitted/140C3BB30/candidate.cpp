
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct RefCount_0000000140C3BB30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;    // 0x08
    volatile long nWeaks;   // 0x0C
};

struct Object_140C3BB30
{
    void* pShared;                          // 0x00
    RefCount_0000000140C3BB30* pRep;        // 0x08
    char _unk0x10[0x10];
    void* pData;                            // 0x20
    unsigned long long nCount;              // 0x28
    long long nCapacity;                    // 0x30, negative: storage not owned
    char _unk0x38[0x50 - 0x38];
    bool b50;                               // 0x50
};

// Destructor: frees the owned buffer at +0x20, then drops the shared reference at +0x00.
// 0x0000000140C3BB30
void sub_0000000140C3BB30(Object_140C3BB30* pThis)
{
    pThis->b50 = false;
    [&]() -> void
    {
        if (pThis->nCapacity >= 0)
        {
            void* pMemory = pThis->pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
        RefCount_0000000140C3BB30* pRep = pThis->pRep;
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
    }();
}
