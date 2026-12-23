// Unbinds the bound slots whose resource overlaps the given one: each is recorded as pending when the mask asks for it
// (unless a pending add or remove already names it), cleared and set to null on the context; the bound range follows.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

extern "C" void* memset(void*, int, unsigned long long);
struct Range_140A58E20
{
    unsigned int nFirst ;                    // 0x00
    unsigned int nCount ;                    // 0x04
};

struct Slot_140A562F0
{
    void* pView;                            // 0x00
    void* pResource;                        // 0x08
};

struct Pending_140A58E20
{
    Slot_140A562F0 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

bool sub_0000000140A5AFC0(const Slot_140A562F0* pSlot, void* pResource);   // 0x0000000140A5AFC0
void sub_0000000140519EBC(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x0000000140519EBC
// iblis: differs a vcall thunk for slot 8; this call passes the slot's own arguments

inline Pending_140A58E20* FindPending_140A58E20(Pending_140A58E20* pFirst, Pending_140A58E20* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct Binder_140A58E20
{
    char aUnknown0[0x1800];                 // 0x0000
    Pending_140A58E20* pAdded;              // 0x1800
    Pending_140A58E20* pRemoved;            // 0x1808
    unsigned int nAdded;                    // 0x1810
    unsigned int nRemoved;                  // 0x1814
    Slot_140A562F0 aSlots[128];             // 0x1818
    unsigned long long nBoundMask;          // 0x2018
    union
    {
        Range_140A58E20 tRange;             // 0x2020
        struct
        {
            unsigned int nStart;            // 0x2020
            unsigned int nCount;            // 0x2024
        };
    };

    void SetSlot(unsigned int nSlot, const Slot_140A562F0& tSlot)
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

// 0x0000000140A58E20
void Binder_140A58E20::Unbind(void* pContext, void* pResource, unsigned long long nPendingMask)
{
    if (!nCount)
        return;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nSlot = nStart + i;
        Slot_140A562F0* pSlot = &aSlots[nSlot];
        if (!sub_0000000140A5AFC0(pSlot, pResource))
            continue;
        if (nPendingMask & (1ull << nSlot))
        {
            Pending_140A58E20* pAddedEnd = pAdded + nAdded;
            if (FindPending_140A58E20(pAdded, pAddedEnd, nSlot) == pAddedEnd)
            {
                Pending_140A58E20* pRemovedEnd = pRemoved + nRemoved;
                if (FindPending_140A58E20(pRemoved, pRemovedEnd, nSlot) == pRemovedEnd)
                {
                    *pAddedEnd = Pending_140A58E20{ *pSlot, nSlot };
                    ++nAdded;
                }
            }
        }
        pSlot->pView = nullptr;
        SetSlot(nSlot, *pSlot);
        sub_0000000140519EBC(pContext, nSlot, 1, pSlot);
    }
    UpdateRange();
}
