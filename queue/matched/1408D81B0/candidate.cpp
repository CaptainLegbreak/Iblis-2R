// iblis: std:c++17
// A functor's copy-into-storage slot: the base constructor's vtable store, the captures, then the derived vtable
// (the 0x14111AEB0 shape). match.py cannot mark a vftable, so both vtables are marked globals stored volatile.
struct D2Capture1408D81B0Strc
{
    char aState[0x328];                 // 0x00, copied by 0x1408C4930
};

struct D2Captures1408D81B0Strc
{
    void* pOwner;                       // 0x000
    D2Capture1408D81B0Strc tState;      // 0x008
    int nValue;                         // 0x330
    void* pContext;                     // 0x338
};

struct D2Functor1408D81B0Strc
{
    const void* pVTable;                // 0x000
    D2Captures1408D81B0Strc tCaptures;  // 0x008
};

void String_1408C4930(D2Capture1408D81B0Strc* pThis, const D2Capture1408D81B0Strc* pOther);   // 0x00000001408C4930
extern const void* const g_0000000141717B20[];   // 0x0000000141717B20
extern const void* const g_000000014175B3B0[];   // 0x000000014175B3B0

// 0x00000001408D81B0
D2Functor1408D81B0Strc* sub_00000001408D81B0(D2Functor1408D81B0Strc* pCopy, const D2Captures1408D81B0Strc* pCaptures)
{
    *(const void* volatile*)&pCopy->pVTable = (const void*)((char*)g_0000000141717B20);
    pCopy->tCaptures.pOwner = pCaptures->pOwner;
    String_1408C4930(&pCopy->tCaptures.tState, &pCaptures->tState);
    pCopy->tCaptures.nValue = pCaptures->nValue;
    pCopy->tCaptures.pContext = pCaptures->pContext;
    *(const void* volatile*)&pCopy->pVTable = g_000000014175B3B0;
    return pCopy;
}
