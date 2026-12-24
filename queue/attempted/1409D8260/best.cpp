extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
// Flushes the queued vertex-buffer bindings: records each in the slot table and its bit in the bound mask, hands
// each run of consecutive slots to the command list in one call, then recomputes the bound range and swaps the queue.
extern "C" unsigned char _BitScanForward64(unsigned long* pIndex, unsigned long long nMask);
extern "C" unsigned char _BitScanReverse64(unsigned long* pIndex, unsigned long long nMask);
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

struct CommandList_1409D8260;

struct CommandListTable_1409D8260
{
    void* aSlots[68];
    void (*SetBuffers)(CommandList_1409D8260* pThis, unsigned nStartSlot, unsigned nCount, void* const* ppBuffers, void* pReserved);
};

struct CommandList_1409D8260
{
    CommandListTable_1409D8260* pVtbl;
};

struct SlotState_1409D8260
{
    void* pBuffer;                          // 0x00
    unsigned long long nOffset;             // 0x08
};

struct Binding_1409D8260
{
    SlotState_1409D8260 tState;             // 0x00
    unsigned nSlot;                         // 0x10
};

struct Range_1409D8260
{
    int nFirst;                             // 0x00
    int nCount;                             // 0x04
};

struct Binder_1409D8260
{
    char aUnknown0[0xC00];                  // 0x0000
    Binding_1409D8260* pPending;            // 0x0C00
    Binding_1409D8260* pSpare;              // 0x0C08
    unsigned nPending;                      // 0x0C10
    unsigned nSpare;                        // 0x0C14
    SlotState_1409D8260 aSlots[64];         // 0x0C18
    unsigned long long nBoundMask;          // 0x1018
    Range_1409D8260 tRange;                 // 0x1020
};

inline void Record_1409D8260(Binder_1409D8260* pThis, const Binding_1409D8260* pBinding)
{
    unsigned nSlot = pBinding->nSlot;
    pThis->aSlots[nSlot] = pBinding->tState;
    pThis->nBoundMask = (pThis->nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(pBinding->tState.pBuffer != nullptr) << nSlot);
}

// 0x00000001409D8260
void sub_00000001409D8260(Binder_1409D8260* pThis, CommandList_1409D8260* pList)
{
    void* aBuffers[64];
    Binding_1409D8260* pBinding = pThis->pPending;
    while (pBinding != pThis->pPending + pThis->nPending)
    {
        Record_1409D8260(pThis, pBinding);
        unsigned nCount = 1;
        void* p = pBinding->tState.pBuffer;
        _ReadWriteBarrier();
        unsigned nLast = pBinding->nSlot;
        unsigned nStart = nLast;
        _ReadWriteBarrier();
        aBuffers[0] = p;
        ++pBinding;
        while (pBinding != pThis->pPending + pThis->nPending && nLast + 1 == pBinding->nSlot)
        {
            Record_1409D8260(pThis, pBinding);
            nLast = pBinding->nSlot;
            aBuffers[nCount++] = pBinding->tState.pBuffer;
            ++pBinding;
        }
        pList->pVtbl->SetBuffers(pList, nStart, nCount, aBuffers, nullptr);
    }

    unsigned long long nMask = pThis->nBoundMask;
    pThis->tRange = Range_1409D8260{};
    unsigned long nLow;
    int nFirst = _BitScanForward64(&nLow, nMask) ? (int)nLow : 0;
    pThis->tRange.nFirst = nFirst;
    unsigned long nHigh;
    if (_BitScanReverse64(&nHigh, nMask))
        pThis->tRange.nCount = (int)nHigh - nFirst + 1;

    Binding_1409D8260* pOld = pThis->pPending;
    pThis->pPending = pThis->pSpare;
    unsigned nSpare = pThis->nSpare;
    pThis->nSpare = 0;
    pThis->nPending = nSpare;
    pThis->pSpare = pOld;
}
