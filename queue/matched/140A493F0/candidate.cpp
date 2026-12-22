extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Flushes the queued bindings of unordered access views (64 slots): records each in the slot table and its bit in the bound mask, hands
// each run of consecutive slots to the command list in one call, then recomputes the bound range and swaps the queue.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

// ID3D11DeviceContext, as far as OMSetRenderTargetsAndUnorderedAccessViews (slot 34).
struct DeviceContext_140A493F0;
struct DeviceContextVtbl_140A493F0
{
    void* aSlots[34];
    void (__stdcall* OMSetRenderTargetsAndUnorderedAccessViews)(DeviceContext_140A493F0* pThis, unsigned int nTargets, void* const* ppTargets,
        void* pDepth, unsigned int nFirst, unsigned int nCount, void* const* ppViews, const unsigned int* pInitialCounts);   // 0x110
};
struct DeviceContext_140A493F0
{
    const DeviceContextVtbl_140A493F0* pVtbl;
};

struct SlotState_140A493F0
{
    void* pBuffer;                          // 0x00
    unsigned long long nOffset;             // 0x08
};

struct Binding_140A493F0
{
    SlotState_140A493F0 tState;             // 0x00
    unsigned nSlot;                         // 0x10
};

struct Range_140A493F0
{
    unsigned int nFirst;                    // 0x00
    unsigned int nCount;                    // 0x04
};

struct Binder_140A493F0
{
    char aUnknown0[0xC00];                  // 0x0000
    Binding_140A493F0* pPending;            // 0x0C00
    Binding_140A493F0* pSpare;              // 0x0C08
    unsigned nPending;                      // 0x0C10
    unsigned nSpare;                        // 0x0C14
    SlotState_140A493F0 aSlots[64];         // 0x0C18
    unsigned long long nBoundMask;          // 0x1018
    Range_140A493F0 tRange;                 // 0x1020
};

inline void Record_140A493F0(Binder_140A493F0* pThis, const Binding_140A493F0* pBinding)
{
    unsigned nSlot = pBinding->nSlot;
    pThis->aSlots[nSlot] = pBinding->tState;
    pThis->nBoundMask = (pThis->nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(pBinding->tState.pBuffer != nullptr) << nSlot);
}

// 0x0000000140A493F0
void sub_0000000140A493F0(Binder_140A493F0* pThis, DeviceContext_140A493F0* pTarget)
{
    void* aBuffers[64];
    Binding_140A493F0* pBinding = pThis->pPending;
    while (pBinding != pThis->pPending + pThis->nPending)
    {
        Record_140A493F0(pThis, pBinding);
unsigned nCount = 1; void* p = pBinding->tState.pBuffer; _ReadWriteBarrier(); unsigned nLast = pBinding->nSlot; unsigned nStart = nLast; _ReadWriteBarrier(); ++pBinding; aBuffers[0] = p; 
        while (pBinding != pThis->pPending + pThis->nPending && nLast + 1 == pBinding->nSlot)
        {
            Record_140A493F0(pThis, pBinding);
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

    Binding_140A493F0* pOld = pThis->pPending;
    pThis->pPending = pThis->pSpare;
    unsigned nSpare = pThis->nSpare;
    pThis->nSpare = 0;
    pThis->nPending = nSpare;
    pThis->pSpare = pOld;
}
