// Flushes the slots touched since the last flush: each live slot that is not yet listed as pending or as
// retired is appended to the pending list, then the slot is cleared along with its bit in the live mask.
// The touched range is handed to the target in one call with a zeroed scratch block and then reset.

extern "C" void* memset(void* p, int c, unsigned long long n);
#pragma intrinsic(memset)

struct Slot_1409E3E20
{
    void* pObject;
    unsigned long long nData;
};

struct Pending_1409E3E20
{
    Slot_1409E3E20 tSlot;
    unsigned int nIndex;
};

struct SlotTable_1409E3E20
{
    char pad0[0x1800];
    Pending_1409E3E20* pPending;     // 0x1800
    Pending_1409E3E20* pRetired;     // 0x1808
    unsigned int nPending;           // 0x1810
    unsigned int nRetired;           // 0x1814
    Slot_1409E3E20 aSlots[128];      // 0x1818
    unsigned long long nLiveMask;    // 0x2018
    unsigned int nFirst;             // 0x2020
    unsigned int nCount;             // 0x2024
};

void sub_00000001409E9C0C(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x00000001409E9C0C
// iblis: differs the original reaches this call through a compiler vcall thunk (virtual slot 67)

static __forceinline void SetSlot_1409E3E20(SlotTable_1409E3E20* pTable, unsigned int nIndex, const Slot_1409E3E20& tSlot)
{
    pTable->aSlots[nIndex] = tSlot;
    pTable->nLiveMask = (pTable->nLiveMask & ~(1ull << nIndex))
                      | ((unsigned long long)(pTable->aSlots[nIndex].pObject != 0) << nIndex);
}

// 0x00000001409E3E20
void sub_00000001409E3E20(SlotTable_1409E3E20* pTable, void* pTarget)
{
    if (!pTable->nCount)
        return;

    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        unsigned int nIndex = pTable->nFirst + i;
        Slot_1409E3E20& tSlot = pTable->aSlots[nIndex];
        if (!tSlot.pObject)
            continue;

        Pending_1409E3E20* pIt = pTable->pPending;
        Pending_1409E3E20* pEnd = pTable->pPending + pTable->nPending;
        for (; pIt != pEnd; ++pIt)
            if (pIt->nIndex == nIndex)
                break;
        if (pIt == pEnd)
        {
            Pending_1409E3E20* pIt2 = pTable->pRetired;
            Pending_1409E3E20* pEnd2 = pTable->pRetired + pTable->nRetired;
            for (; pIt2 != pEnd2; ++pIt2)
                if (pIt2->nIndex == nIndex)
                    break;
            if (pIt2 == pEnd2)
            {
                Pending_1409E3E20 tNew = { tSlot, nIndex };
                *pEnd = tNew;
                ++pTable->nPending;
            }
        }
        tSlot.pObject = 0;
        SetSlot_1409E3E20(pTable, nIndex, tSlot);
    }

    char aScratch[0x400];
    memset(aScratch, 0, sizeof(aScratch));
    sub_00000001409E9C0C(pTarget, pTable->nFirst, pTable->nCount, aScratch);
    pTable->nFirst = 0;
    pTable->nCount = 0;
}
