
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

    ~Entry_140C2C4E0()
    {
        RefCount_140C2C4E0* pRep = pCount;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            long nWeaks = _InterlockedExchangeAdd(&pRep->nWeaks, -1);
            if (nWeaks - 1 == 0)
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
};

// 0x0000000140C2C4E0
void sub_0000000140C2C4E0(Queue_140C2C4E0* pThis)
{
    unsigned long long nOffset = pThis->nOffset;
    Entry_140C2C4E0* pEntry = &pThis->ppMap[(nOffset >> 3) & (pThis->nMapSize - 1)][nOffset & 7];
    pEntry->~Entry_140C2C4E0();
    --pThis->nSize;
    ++pThis->nOffset;
}
