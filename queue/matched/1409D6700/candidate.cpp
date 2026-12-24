extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Flushes the queued bindings of unordered access views (64 slots): records each in the slot table and its bit in the bound mask, hands
// each run of consecutive slots to the command list in one call, then recomputes the bound range and swaps the queue.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

// ID3D11DeviceContext, as far as OMSetRenderTargetsAndUnorderedAccessViews (slot 34).
struct DeviceContext_1409D6700;
struct DeviceContextVtbl_1409D6700
{
    void* aSlots[34];
    void (__stdcall* OMSetRenderTargetsAndUnorderedAccessViews)(DeviceContext_1409D6700* pThis, unsigned int nTargets, void* const* ppTargets,
        void* pDepth, unsigned int nFirst, unsigned int nCount, void* const* ppViews, const unsigned int* pInitialCounts);   // 0x110
};
struct DeviceContext_1409D6700
{
    const DeviceContextVtbl_1409D6700* pVtbl;
};

struct SlotState_1409D6700
{
    void* pBuffer;                          // 0x00
    unsigned long long nOffset;             // 0x08
};

struct Binding_1409D6700
{
    SlotState_1409D6700 tState;             // 0x00
    unsigned nSlot;                         // 0x10
};

struct Range_1409D6700
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Binder_1409D6700
{
    char aUnknown0[0xC00];                  // 0x0000
    Binding_1409D6700* pPending;            // 0x0C00
    Binding_1409D6700* pSpare;              // 0x0C08
    unsigned nPending;                      // 0x0C10
    unsigned nSpare;                        // 0x0C14
    SlotState_1409D6700 aSlots[64];         // 0x0C18
    unsigned long long nBoundMask;          // 0x1018
    Range_1409D6700 tRange;                 // 0x1020
};

inline void Record_1409D6700(Binder_1409D6700* pThis, const Binding_1409D6700* pBinding)
{
    unsigned nSlot = pBinding->nSlot;
    pThis->aSlots[nSlot] = pBinding->tState;
    pThis->nBoundMask = (pThis->nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(pBinding->tState.pBuffer != nullptr) << nSlot);
}

// 0x00000001409D6700
void sub_00000001409D6700(Binder_1409D6700* pThis, DeviceContext_1409D6700* pTarget)
{
    void* aBuffers[64];
    Binding_1409D6700* pBinding = pThis->pPending;
    while (pBinding != pThis->pPending + pThis->nPending)
    {
        Record_1409D6700(pThis, pBinding);
unsigned nCount = 1; void* p = pBinding->tState.pBuffer; _ReadWriteBarrier(); unsigned nLast = pBinding->nSlot; unsigned nStart = nLast; _ReadWriteBarrier(); ++pBinding; aBuffers[0] = p; 
        while (pBinding != pThis->pPending + pThis->nPending && nLast + 1 == pBinding->nSlot)
        {
            Record_1409D6700(pThis, pBinding);
            nLast = pBinding->nSlot;
            aBuffers[nCount++] = pBinding->tState.pBuffer;
            ++pBinding;
        }
        pTarget->pVtbl->OMSetRenderTargetsAndUnorderedAccessViews(pTarget, 0xFFFFFFFF, nullptr, nullptr, nStart, nCount, aBuffers, nullptr);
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

    Binding_1409D6700* pOld = pThis->pPending;
    pThis->pPending = pThis->pSpare;
    unsigned nSpare = pThis->nSpare;
    pThis->nSpare = 0;
    pThis->nPending = nSpare;
    pThis->pSpare = pOld;
}
