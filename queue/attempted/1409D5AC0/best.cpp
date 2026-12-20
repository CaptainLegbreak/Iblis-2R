// Frees the decoder's working buffers through its allocator, clears the running counts, and saves the emptied
// state as the restart point.
// C-style allocator: the free hook gets the allocator itself as its first argument.
struct IMemory_00000001409D5AC0
{
    void* pContext;                                                     // 0x00
    void* (*pfnAlloc)(IMemory_00000001409D5AC0* pSelf, unsigned long long nSize);   // 0x08
    void (*pfnFree)(IMemory_00000001409D5AC0* pSelf, void* pMemory);    // 0x10
};

struct State_00000001409D5AC0
{
    int nCount;                         // 0x00
    int nPad04;
    void* pBufferA;                     // 0x08
    void* pBufferB;                     // 0x10
    void* pBufferC;                     // 0x18
    unsigned long long nSizeC;          // 0x20
    void* pBufferD;                     // 0x28
    unsigned long long nUsed;           // 0x30
    int nPending;                       // 0x38
    int nPad3C;
    void* pBufferE;                     // 0x40
};

struct Decoder_00000001409D5AC0
{
    IMemory_00000001409D5AC0* pMemory;  // 0x00
    unsigned long long nPosition;       // 0x08
    int nErrors;                        // 0x10
    int nPad14;
    State_00000001409D5AC0 tCurrent;    // 0x18
    State_00000001409D5AC0 tSaved;      // 0x60
};

// 0x00000001409D5AC0
void sub_00000001409D5AC0(Decoder_00000001409D5AC0* pThis)
{
    IMemory_00000001409D5AC0* pMemory = pThis->pMemory;
    if (pThis->tCurrent.pBufferA)
        pMemory->pfnFree(pMemory, pThis->tCurrent.pBufferA);
    pThis->tCurrent.pBufferA = nullptr;
    if (pThis->tCurrent.pBufferB)
        pMemory->pfnFree(pMemory, pThis->tCurrent.pBufferB);
    pThis->tCurrent.pBufferB = nullptr;
    if (pThis->tCurrent.pBufferC)
        pMemory->pfnFree(pMemory, pThis->tCurrent.pBufferC);
    pThis->tCurrent.pBufferC = nullptr;
    if (pThis->tCurrent.pBufferD)
        pMemory->pfnFree(pMemory, pThis->tCurrent.pBufferD);
    pThis->tCurrent.pBufferD = nullptr;
    if (pThis->tCurrent.pBufferE)
        pMemory->pfnFree(pMemory, pThis->tCurrent.pBufferE);
    pThis->tCurrent.pBufferE = nullptr;
    pThis->tCurrent.nUsed = 0;
    pThis->nPosition = 0;
    pThis->nErrors = 0;
    pThis->tCurrent.nCount = 0;
    pThis->tCurrent.nPending = 0;
    pThis->tSaved = pThis->tCurrent;
}
