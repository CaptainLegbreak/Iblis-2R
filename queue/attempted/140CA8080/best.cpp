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

struct RefCount_140CA7FF0
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Destroy();         // 0x10
    virtual void DeleteThis();      // 0x18
    long volatile nUses;            // 0x08
    long volatile nWeaks;           // 0x0C
};

struct Entry_140CA7FF0
{
    void* pObject;                  // 0x00
    RefCount_140CA7FF0* pCount;     // 0x08

    ~Entry_140CA7FF0()
    {
        RefCount_140CA7FF0* pRep = pCount;
        if (pRep && _InterlockedExchangeAdd(&pRep->nUses, -1) == 1)
        {
            pRep->Destroy();
            if (_InterlockedExchangeAdd(&pRep->nWeaks, -1) == 1)
                pRep->DeleteThis();
        }
    }
};

struct Queue_140CA7FF0
{
    Entry_140CA7FF0** ppMap;        // 0x00
    unsigned long long nMapSize;    // 0x08
    unsigned long long nOffset;     // 0x10
    unsigned long long nSize;       // 0x18

    Entry_140CA7FF0& At(unsigned long long nIndex)
    {
        return ppMap[(nIndex >> 3) & (nMapSize - 1)][nIndex & 7];
    }
};

// Destroys the queue: releases every entry's reference, then frees each block and the block map.
// 0x0000000140CA8080
void sub_0000000140CA8080(Queue_140CA7FF0* pThis)
{
    unsigned long long nEnd = pThis->nOffset + pThis->nSize;
    for (unsigned long long i = pThis->nOffset; i != nEnd; ++i)
        pThis->At(i).~Entry_140CA7FF0();
    for (unsigned long long i = 0; i < pThis->nMapSize; ++i)
    {
        Entry_140CA7FF0* pBlock = pThis->ppMap[i];
        sub_0000000140BB4BD0()->Free(pBlock);
    }
    Entry_140CA7FF0** ppMap = pThis->ppMap;
    sub_0000000140BB4BD0()->Free(ppMap);
}
