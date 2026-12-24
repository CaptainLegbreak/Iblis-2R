// Unbinds the bound slots whose resource overlaps the given one: each is recorded as pending when the mask asks for it
// (unless a pending add or remove already names it), cleared and set to null on the context; the bound range follows.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

extern "C" void* memset(void*, int, unsigned long long);
struct Range_1409E6130
{
    unsigned int nFirst ;                    // 0x00
    unsigned int nCount ;                    // 0x04
};

struct Slot_1409E3600
{
    void* pView;                            // 0x00
    void* pResource;                        // 0x08
};

struct Pending_1409E6130
{
    Slot_1409E3600 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

bool sub_00000001409E82D0(const Slot_1409E3600* pSlot, void* pResource);   // 0x00000001409E82D0
void sub_00000001404ABB2C(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x00000001404ABB2C
// iblis: differs a vcall thunk for slot 8; this call passes the slot's own arguments

inline Pending_1409E6130* FindPending_1409E6130(Pending_1409E6130* pFirst, Pending_1409E6130* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct Binder_1409E6130
{
    char aUnknown0[0x1800];                 // 0x0000
    Pending_1409E6130* pAdded;              // 0x1800
    Pending_1409E6130* pRemoved;            // 0x1808
    unsigned int nAdded;                    // 0x1810
    unsigned int nRemoved;                  // 0x1814
    Slot_1409E3600 aSlots[128];             // 0x1818
    unsigned long long nBoundMask;          // 0x2018
    union
    {
        Range_1409E6130 tRange;             // 0x2020
        struct
        {
            unsigned int nStart;            // 0x2020
            unsigned int nCount;            // 0x2024
        };
    };

    void SetSlot(unsigned int nSlot, const Slot_1409E3600& tSlot)
    {
        aSlots[nSlot] = tSlot;
        nBoundMask = ((unsigned long long)(aSlots[nSlot].pView != nullptr) << nSlot) | (nBoundMask & ~(1ull << nSlot));
    }

    void UpdateRange()
    {
nStart = 0;
        nCount = 0;
        const unsigned long long nMask = nBoundMask;
        unsigned long nFirst;
        if (_BitScanForward64(&nFirst, nMask))
            nStart = nFirst;
        unsigned long nLast;
        if (_BitScanReverse64(&nLast, nMask))
            nCount = nLast - nStart + 1;
    }

    void Unbind(void* pContext, void* pResource, unsigned long long nPendingMask);
};

// 0x00000001409E6130
void Binder_1409E6130::Unbind(void* pContext, void* pResource, unsigned long long nPendingMask)
{
    if (!nCount)
        return;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nSlot = nStart + i;
        Slot_1409E3600* pSlot = &aSlots[nSlot];
        if (!sub_00000001409E82D0(pSlot, pResource))
            continue;
        if (nPendingMask & (1ull << nSlot))
        {
            Pending_1409E6130* pAddedEnd = pAdded + nAdded;
            if (FindPending_1409E6130(pAdded, pAddedEnd, nSlot) == pAddedEnd)
            {
                Pending_1409E6130* pRemovedEnd = pRemoved + nRemoved;
                if (FindPending_1409E6130(pRemoved, pRemovedEnd, nSlot) == pRemovedEnd)
                {
                    *pAddedEnd = Pending_1409E6130{ *pSlot, nSlot };
                    ++nAdded;
                }
            }
        }
        pSlot->pView = nullptr;
        SetSlot(nSlot, *pSlot);
        sub_00000001404ABB2C(pContext, nSlot, 1, pSlot);
    }
    UpdateRange();
}
