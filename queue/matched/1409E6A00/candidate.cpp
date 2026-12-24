// Unbinds a resource from the slots touched since the last flush: each live slot whose view belongs to pResource is
// queued as pending when its bit is in nQueueMask (unless it is already pending or retired), then cleared and handed
// to the target on its own. The touched range is then rebuilt from the live mask.
#include <intrin.h>

class Resource_1409E6A00
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
};

class View_1409E6A00
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetResource(Resource_1409E6A00** ppResource);
};

struct ResourceRef_1409E6A00
{
    Resource_1409E6A00* pResource;      // 0x00
    unsigned int nId;                   // 0x08
};

struct Slot_1409E6A00
{
    View_1409E6A00* pView;              // 0x00
    unsigned int nId;                   // 0x08
    unsigned int nPad;                  // 0x0C
};

struct Pending_1409E6A00
{
    Slot_1409E6A00 tSlot;
    unsigned int nIndex;
};

struct SlotTable_1409E6A00
{
    char pad0[0x1800];
    Pending_1409E6A00* pPending;        // 0x1800
    Pending_1409E6A00* pRetired;        // 0x1808
    unsigned int nPending;              // 0x1810
    unsigned int nRetired;              // 0x1814
    Slot_1409E6A00 aSlots[128];         // 0x1818
    unsigned long long nLiveMask;       // 0x2018
    unsigned int nFirst;                // 0x2020
    unsigned int nCount;                // 0x2024
};

void sub_00000001409E9B38(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x00000001409E9B38
// iblis: differs the original reaches this call through a compiler vcall thunk (virtual slot 25)

inline bool IsViewOf_1409E6A00(const Slot_1409E6A00& tSlot, const ResourceRef_1409E6A00* pRef)
{
    if (!tSlot.pView || !pRef->pResource || tSlot.nId != pRef->nId)
        return false;
    Resource_1409E6A00* pResource;
    tSlot.pView->GetResource(&pResource);
    pResource->Release();
    return pResource == pRef->pResource;
}

static __forceinline void SetSlot_1409E6A00(SlotTable_1409E6A00* pTable, unsigned int nIndex, const Slot_1409E6A00& tSlot)
{
    pTable->aSlots[nIndex] = tSlot;
    pTable->nLiveMask = (pTable->nLiveMask & ~(1ull << nIndex))
                      | ((unsigned long long)(pTable->aSlots[nIndex].pView != 0) << nIndex);
}

// 0x00000001409E6A00
void sub_00000001409E6A00(SlotTable_1409E6A00* pTable, void* pTarget, const ResourceRef_1409E6A00* pRef, unsigned long long nQueueMask)
{
    if (!pTable->nCount)
        return;

    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        unsigned int nIndex = pTable->nFirst + i;
        Slot_1409E6A00& tSlot = pTable->aSlots[nIndex];
        if (!IsViewOf_1409E6A00(tSlot, pRef))
            continue;

        if (nQueueMask & (1ull << nIndex))
        {
            Pending_1409E6A00* pIt = pTable->pPending;
            Pending_1409E6A00* pEnd = pTable->pPending + pTable->nPending;
            for (; pIt != pEnd; ++pIt)
                if (pIt->nIndex == nIndex)
                    break;
            if (pIt == pEnd)
            {
                Pending_1409E6A00* pIt2 = pTable->pRetired;
                Pending_1409E6A00* pEnd2 = pTable->pRetired + pTable->nRetired;
                for (; pIt2 != pEnd2; ++pIt2)
                    if (pIt2->nIndex == nIndex)
                        break;
                if (pIt2 == pEnd2)
                {
                    Pending_1409E6A00 tNew = { tSlot, nIndex };
                    *pEnd = tNew;
                    ++pTable->nPending;
                }
            }
        }
        tSlot.pView = 0;
        SetSlot_1409E6A00(pTable, nIndex, tSlot);
        sub_00000001409E9B38(pTarget, nIndex, 1, &tSlot);
    }

    pTable->nFirst = 0;
    pTable->nCount = 0;
    unsigned long nLow;
    if (_BitScanForward64(&nLow, pTable->nLiveMask))
        pTable->nFirst = nLow;
    unsigned long nHigh;
    if (_BitScanReverse64(&nHigh, pTable->nLiveMask))
        pTable->nCount = nHigh - pTable->nFirst + 1;
}
