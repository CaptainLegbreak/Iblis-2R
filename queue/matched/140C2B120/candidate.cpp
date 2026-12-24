
#include <intrin.h>

struct RefCount_140C2C4E0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();         // 0x10
    virtual void DeleteThis();      // 0x18
    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};

struct Entry_140C2C4E0
{
    void* pObject;                  // 0x00
    RefCount_140C2C4E0* pCount;     // 0x08

    // Drops the reference and leaves the entry empty.
    void Reset()
    {
        RefCount_140C2C4E0* pRep = pCount;
        pObject = nullptr;
        pCount = nullptr;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

struct Queue_140C2C4E0
{
    Entry_140C2C4E0** ppMap;        // 0x00
    unsigned long long nMapSize;    // 0x08
    unsigned long long nOffset;     // 0x10
    unsigned long long nSize;       // 0x18

    Entry_140C2C4E0& Front()
    {
        return ppMap[(nOffset >> 3) & (nMapSize - 1)][nOffset & 7];
    }
};

void sub_0000000140C2C4E0(Queue_140C2C4E0* pThis);   // 0x0000000140C2C4E0

struct Owner_140C2B120
{
    char pad0[0x18];
    Queue_140C2C4E0 tQueue;         // 0x18
};

// Empties the queue: releases the front entry's reference, then pops it, until none are left.
// 0x0000000140C2B120
void sub_0000000140C2B120(Owner_140C2B120* pThis)
{
    while (pThis->tQueue.nSize != 0)
    {
        pThis->tQueue.Front().Reset();
        sub_0000000140C2C4E0(&pThis->tQueue);
    }
}
