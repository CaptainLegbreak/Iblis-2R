// Unbinds a resource from the unordered-access slots touched since the last flush: each live slot whose view belongs to pResource is
// queued as pending when its bit is in nQueueMask (unless it is already pending or retired), then cleared and handed
// to the target on its own. The touched range is then rebuilt from the live mask.
#include <intrin.h>

class Resource_1409E67F0
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
};

class View_1409E67F0
{
public:
    virtual void QueryInterface();
    virtual void AddRef();
    virtual unsigned long Release();
    virtual void GetDevice();
    virtual void GetPrivateData();
    virtual void SetPrivateData();
    virtual void SetPrivateDataInterface();
    virtual void GetResource(Resource_1409E67F0** ppResource);
};

struct ResourceRef_1409E67F0
{
    Resource_1409E67F0* pResource;      // 0x00
    unsigned int nId;                   // 0x08
};

struct Slot_1409E67F0
{
    View_1409E67F0* pView;              // 0x00
    unsigned int nId;                   // 0x08
    unsigned int nPad;                  // 0x0C
};

struct Pending_1409E67F0
{
    Slot_1409E67F0 tSlot;
    unsigned int nIndex;
};

struct SlotTable_1409E67F0
{
    char pad0[0xC00];
    Pending_1409E67F0* pPending;        // 0xC00
    Pending_1409E67F0* pRetired;        // 0xC08
    unsigned int nPending;              // 0xC10
    unsigned int nRetired;              // 0xC14
    Slot_1409E67F0 aSlots[64];          // 0xC18
    unsigned long long nLiveMask;       // 0x1018
    unsigned int nFirst;                // 0x1020
    unsigned int nCount;                // 0x1024
};

class Context_1409E67F0
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33();
    virtual void OMSetRenderTargetsAndUnorderedAccessViews(unsigned int nRenderTargets, void* const* ppRenderTargets,
        void* pDepthStencil, unsigned int nUavStart, unsigned int nUavs, void* ppUavs,
        const unsigned int* pInitialCounts);
};

inline bool IsViewOf_1409E67F0(const Slot_1409E67F0& tSlot, const ResourceRef_1409E67F0* pRef)
{
    if (!tSlot.pView || !pRef->pResource || tSlot.nId != pRef->nId)
        return false;
    Resource_1409E67F0* pResource;
    tSlot.pView->GetResource(&pResource);
    pResource->Release();
    return pResource == pRef->pResource;
}

static __forceinline void SetSlot_1409E67F0(SlotTable_1409E67F0* pTable, unsigned int nIndex, const Slot_1409E67F0& tSlot)
{
    pTable->aSlots[nIndex] = tSlot;
    pTable->nLiveMask = (pTable->nLiveMask & ~(1ull << nIndex))
                      | ((unsigned long long)(pTable->aSlots[nIndex].pView != 0) << nIndex);
}

// 0x00000001409E67F0
void sub_00000001409E67F0(SlotTable_1409E67F0* pTable, Context_1409E67F0* pContext, const ResourceRef_1409E67F0* pRef, unsigned long long nQueueMask)
{
    if (!pTable->nCount)
        return;

    for (unsigned int i = 0; i < pTable->nCount; ++i)
    {
        unsigned int nIndex = pTable->nFirst + i;
        Slot_1409E67F0& tSlot = pTable->aSlots[nIndex];
        if (!IsViewOf_1409E67F0(tSlot, pRef))
            continue;

        if (nQueueMask & (1ull << nIndex))
        {
            Pending_1409E67F0* pIt = pTable->pPending;
            Pending_1409E67F0* pEnd = pTable->pPending + pTable->nPending;
            for (; pIt != pEnd; ++pIt)
                if (pIt->nIndex == nIndex)
                    break;
            if (pIt == pEnd)
            {
                Pending_1409E67F0* pIt2 = pTable->pRetired;
                Pending_1409E67F0* pEnd2 = pTable->pRetired + pTable->nRetired;
                for (; pIt2 != pEnd2; ++pIt2)
                    if (pIt2->nIndex == nIndex)
                        break;
                if (pIt2 == pEnd2)
                {
                    Pending_1409E67F0 tNew = { tSlot, nIndex };
                    *pEnd = tNew;
                    ++pTable->nPending;
                }
            }
        }
        tSlot.pView = 0;
        SetSlot_1409E67F0(pTable, nIndex, tSlot);
        pContext->OMSetRenderTargetsAndUnorderedAccessViews(0xFFFFFFFF, 0, 0, nIndex, 1, &tSlot, 0);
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
