#include "../../Source/Include/D2Assert.h"
#include <cstring>

// An entry handle: the entry's serial in the low half, its index in the high half.
union Handle_1407CF6F0
{
    struct
    {
        unsigned int nSerial : 16;
        unsigned int nIndex : 16;
    };
    int nHandle;
};

// A pool of fixed-size entries; each entry starts with its serial, 0 while the entry is free.
struct Pool_1407CF6F0
{
    char aUnknown000[0x100];
    int nCapacity;                      // 0x100
    int nEntrySize;                     // 0x104
    int bInitialized;                   // 0x108
    int nNextFree;                      // 0x10C
    int nHighest;                       // 0x110
    int nUsed;                          // 0x114
    short nSerial;                      // 0x118
    char aUnknown11A[6];                // 0x11A
    char* pEntries;                     // 0x120
};

// Takes the first free entry from the search position on, clears it and stamps a new serial; returns
// (index << 16) | serial, or -1 when the pool is full.
// 0x00000001407CF6F0
int sub_00000001407CF6F0(Pool_1407CF6F0* pPool)
{
    int nHandle = -1;
    D2_ASSERT(pPool->bInitialized);

    int nIndex = pPool->nNextFree;
    short* pEntry = (short*)(pPool->pEntries + pPool->nEntrySize * nIndex);
    for (; nIndex < pPool->nCapacity; ++nIndex, pEntry = (short*)((char*)pEntry + pPool->nEntrySize))
    {
        if (!*pEntry)
        {
            memset(pEntry, 0, pPool->nEntrySize);
            short nSerial = pPool->nSerial;
            pPool->nSerial = nSerial + 1;
            *pEntry = nSerial;
            if (!pPool->nSerial)
                pPool->nSerial = (short)0x8000;
            ++pPool->nUsed;
            pPool->nNextFree = nIndex + 1;
            if (pPool->nHighest < nIndex)
                pPool->nHighest = nIndex;
            Handle_1407CF6F0 tHandle;
            tHandle.nSerial = *pEntry;
            tHandle.nIndex = nIndex;
            nHandle = tHandle.nHandle;
            break;
        }
    }
    return nHandle;
}
