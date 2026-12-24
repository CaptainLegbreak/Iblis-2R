
#include <intrin.h>

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct RefCount_140C23EB0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Destroy();
    virtual void DeleteThis();
    volatile long nUses;             // 0x08
    volatile long nWeaks;            // 0x0C
};

struct Owner_140C23EB0
{
    void* pBuffer;                   // 0x00
    char aUnk08[8];
    long long nCapacity;             // 0x10: negative while the buffer is not owned
    char aUnk18[0x28];
    RefCount_140C23EB0* pRep;        // 0x40
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

// Destructor body: drops the shared reference, then frees the buffer through the allocator when it is owned.
// 0x0000000140C23EB0
void sub_0000000140C23EB0(Owner_140C23EB0* pThis)
{
    RefCount_140C23EB0* pRep = pThis->pRep;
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
    if (pThis->nCapacity >= 0)
    {
        void* pBuffer = pThis->pBuffer;
        sub_0000000140B3AC60()->Free(pBuffer);
    }
}
