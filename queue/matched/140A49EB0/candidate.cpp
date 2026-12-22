extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Flushes the queued 128-slot bindings: records each in the slot table and its bit in the bound mask, hands
// each run of consecutive slots to the command list in one call, then recomputes the bound range and swaps the queue.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

void sub_0000000140519EBC(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x0000000140519EBC
// iblis: differs called with four arguments here (rcx, edx, r8d and r9 are set)

struct SlotState_140A49EB0
{
    void* pBuffer;                          // 0x00
    unsigned long long nOffset;             // 0x08
};

struct Binding_140A49EB0
{
    SlotState_140A49EB0 tState;             // 0x00
    unsigned nSlot;                         // 0x10
};

struct Range_140A49EB0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Binder_140A49EB0
{
    char aUnknown0[0x1800];                 // 0x0000
    Binding_140A49EB0* pPending;            // 0x1800
    Binding_140A49EB0* pSpare;              // 0x1808
    unsigned nPending;                      // 0x1810
    unsigned nSpare;                        // 0x1814
    SlotState_140A49EB0 aSlots[128];        // 0x1818
    unsigned long long nBoundMask;          // 0x2018
    Range_140A49EB0 tRange;                 // 0x2020
};

inline void Record_140A49EB0(Binder_140A49EB0* pThis, const Binding_140A49EB0* pBinding)
{
    unsigned nSlot = pBinding->nSlot;
    pThis->aSlots[nSlot] = pBinding->tState;
    pThis->nBoundMask = (pThis->nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(pBinding->tState.pBuffer != nullptr) << nSlot);
}

// 0x0000000140A49EB0
void sub_0000000140A49EB0(Binder_140A49EB0* pThis, void* pTarget)
{
    void* aBuffers[128];
    Binding_140A49EB0* pBinding = pThis->pPending;
    while (pBinding != pThis->pPending + pThis->nPending)
    {
        Record_140A49EB0(pThis, pBinding);
unsigned nCount = 1; void* p = pBinding->tState.pBuffer; _ReadWriteBarrier(); unsigned nLast = pBinding->nSlot; unsigned nStart = nLast; _ReadWriteBarrier(); ++pBinding; aBuffers[0] = p; 
        while (pBinding != pThis->pPending + pThis->nPending && nLast + 1 == pBinding->nSlot)
        {
            Record_140A49EB0(pThis, pBinding);
            nLast = pBinding->nSlot;
            aBuffers[nCount++] = pBinding->tState.pBuffer;
            ++pBinding;
        }
        sub_0000000140519EBC(pTarget, nStart, nCount, aBuffers);
// iblis: differs called with four arguments here (rcx, edx, r8d and r9 are set)
    }

    pThis->tRange.nFirst = 0;
    pThis->tRange.nCount = 0;
    const unsigned long long nMask = pThis->nBoundMask;
    unsigned long nFirst;
    if (_BitScanForward64(&nFirst, nMask))
        pThis->tRange.nFirst = nFirst;
    unsigned long nLast;
    if (_BitScanReverse64(&nLast, nMask))
        pThis->tRange.nCount = nLast - pThis->tRange.nFirst + 1;

    Binding_140A49EB0* pOld = pThis->pPending;
    pThis->pPending = pThis->pSpare;
    unsigned nSpare = pThis->nSpare;
    pThis->nSpare = 0;
    pThis->nPending = nSpare;
    pThis->pSpare = pOld;
}
