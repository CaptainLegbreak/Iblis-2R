extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Flushes the queued 128-slot bindings: records each in the slot table and its bit in the bound mask, hands
// each run of consecutive slots to the command list in one call, then recomputes the bound range and swaps the queue.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

void sub_00000001404ABB2C(void* pTarget, unsigned int nFirst, unsigned int nCount, void* pScratch); // 0x00000001404ABB2C
// iblis: differs called with four arguments here (rcx, edx, r8d and r9 are set)

struct SlotState_1409D71C0
{
    void* pBuffer;                          // 0x00
    unsigned long long nOffset;             // 0x08
};

struct Binding_1409D71C0
{
    SlotState_1409D71C0 tState;             // 0x00
    unsigned nSlot;                         // 0x10
};

struct Range_1409D71C0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Binder_1409D71C0
{
    char aUnknown0[0x1800];                 // 0x0000
    Binding_1409D71C0* pPending;            // 0x1800
    Binding_1409D71C0* pSpare;              // 0x1808
    unsigned nPending;                      // 0x1810
    unsigned nSpare;                        // 0x1814
    SlotState_1409D71C0 aSlots[128];        // 0x1818
    unsigned long long nBoundMask;          // 0x2018
    Range_1409D71C0 tRange;                 // 0x2020
};

inline void Record_1409D71C0(Binder_1409D71C0* pThis, const Binding_1409D71C0* pBinding)
{
    unsigned nSlot = pBinding->nSlot;
    pThis->aSlots[nSlot] = pBinding->tState;
    pThis->nBoundMask = (pThis->nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(pBinding->tState.pBuffer != nullptr) << nSlot);
}

// 0x00000001409D71C0
void sub_00000001409D71C0(Binder_1409D71C0* pThis, void* pTarget)
{
    void* aBuffers[128];
    Binding_1409D71C0* pBinding = pThis->pPending;
    while (pBinding != pThis->pPending + pThis->nPending)
    {
        Record_1409D71C0(pThis, pBinding);
unsigned nCount = 1; void* p = pBinding->tState.pBuffer; _ReadWriteBarrier(); unsigned nLast = pBinding->nSlot; unsigned nStart = nLast; _ReadWriteBarrier(); ++pBinding; aBuffers[0] = p; 
        while (pBinding != pThis->pPending + pThis->nPending && nLast + 1 == pBinding->nSlot)
        {
            Record_1409D71C0(pThis, pBinding);
            nLast = pBinding->nSlot;
            aBuffers[nCount++] = pBinding->tState.pBuffer;
            ++pBinding;
        }
        sub_00000001404ABB2C(pTarget, nStart, nCount, aBuffers);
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

    Binding_1409D71C0* pOld = pThis->pPending;
    pThis->pPending = pThis->pSpare;
    unsigned nSpare = pThis->nSpare;
    pThis->nSpare = 0;
    pThis->nPending = nSpare;
    pThis->pSpare = pOld;
}
