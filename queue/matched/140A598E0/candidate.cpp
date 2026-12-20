// Unbinds a resource from the slots touched since the last flush: each live slot whose view belongs to pResource is
// queued as pending when its bit is in nQueueMask (unless it is already pending or retired), then cleared and handed
// to the target on its own. The touched range is then rebuilt from the live mask.
#include <intrin.h>

class Resource_140A598E0
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
};

class View_140A598E0
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetResource(Resource_140A598E0** ppResource);
};

struct ResourceRef_140A598E0
{
    Resource_140A598E0* pResource;      // 0x00
    unsigned int nId;                   // 0x08
};

struct Slot_140A598E0
{
    View_140A598E0* pView;              // 0x00
    unsigned int nId;                   // 0x08
    unsigned int nPad;                  // 0x0C
};

struct Pending_140A598E0
{
    Slot_140A598E0 tSlot;
    unsigned int nIndex;
};

struct SlotTable_140A598E0
{
    char pad0[0x1800];
    Pending_140A598E0* pPending;        // 0x1800
    Pending_140A598E0* pRetired;        // 0x1808
    unsigned int nPending;              // 0x1810
    unsigned int nRetired;              // 0x1814
    Slot_140A598E0 aSlots[128];         // 0x1818
    unsigned long long nLiveMask;       // 0x2018
    unsigned int nFirst;                // 0x2020
    unsigned int nCount;                // 0x2024
};

void sub_0000000140519EBC(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x0000000140519EBC
// iblis: differs the original reaches this call through a compiler vcall thunk (virtual slot 8)

inline bool IsViewOf_140A598E0(const Slot_140A598E0& tSlot, const ResourceRef_140A598E0* pRef)
{
    if (!tSlot.pView || !pRef->pResource || tSlot.nId != pRef->nId)
        return false;
    Resource_140A598E0* pResource;
    tSlot.pView->GetResource(&pResource);
    pResource->Release();
    return pResource == pRef->pResource;
}

static __forceinline void SetSlot_140A598E0(SlotTable_140A598E0* pTable, unsigned int nIndex, const Slot_140A598E0& tSlot)
{
    pTable->aSlots[nIndex] = tSlot;
    pTable->nLiveMask = (pTable->nLiveMask & ~(1ull << nIndex))
                      | ((unsigned long long)(pTable->aSlots[nIndex].pView != 0) << nIndex);
}

// 0x0000000140A598E0
void sub_0000000140A598E0(SlotTable_140A598E0* pTable, void* pTarget, const ResourceRef_140A598E0* pRef, unsigned long long nQueueMask)
{
    if (!pTable->nCount)
        return;

    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        unsigned int nIndex = pTable->nFirst + i;
        Slot_140A598E0& tSlot = pTable->aSlots[nIndex];
        if (!IsViewOf_140A598E0(tSlot, pRef))
            continue;

        if (nQueueMask & (1ull << nIndex))
        {
            Pending_140A598E0* pIt = pTable->pPending;
            Pending_140A598E0* pEnd = pTable->pPending + pTable->nPending;
            for (; pIt != pEnd; ++pIt)
                if (pIt->nIndex == nIndex)
                    break;
            if (pIt == pEnd)
            {
                Pending_140A598E0* pIt2 = pTable->pRetired;
                Pending_140A598E0* pEnd2 = pTable->pRetired + pTable->nRetired;
                for (; pIt2 != pEnd2; ++pIt2)
                    if (pIt2->nIndex == nIndex)
                        break;
                if (pIt2 == pEnd2)
                {
                    Pending_140A598E0 tNew = { tSlot, nIndex };
                    *pEnd = tNew;
                    ++pTable->nPending;
                }
            }
        }
        tSlot.pView = 0;
        SetSlot_140A598E0(pTable, nIndex, tSlot);
        sub_0000000140519EBC(pTarget, nIndex, 1, &tSlot);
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
