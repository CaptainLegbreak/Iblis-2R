// iblis: std:c++17
// A functor's copy-into-storage slot: the base constructor's vtable store, the captures, then the derived vtable
// (the 0x14111AEB0 shape). match.py cannot mark a vftable, so both vtables are marked globals stored volatile.
struct D2Capture1408D81B0Strc
{
    char aState[0x328];                 // 0x00, copied by 0x140853430
};

struct D2Captures140866CB0Strc
{
    void* pOwner;                       // 0x000
    D2Capture1408D81B0Strc tState;      // 0x008
    int nValue;                         // 0x330
    void* pContext;                     // 0x338
};

struct D2Functor140866CB0Strc
{
    const void* pVTable;                // 0x000
    D2Captures140866CB0Strc tCaptures;  // 0x008
};

void String_140853430(D2Capture1408D81B0Strc* pThis, const D2Capture1408D81B0Strc* pOther);   // 0x0000000140853430
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern const void* const g_000000014166E1B8[];   // 0x000000014166E1B8

// 0x0000000140866CB0
D2Functor140866CB0Strc* sub_0000000140866CB0(D2Functor140866CB0Strc* pCopy, const D2Captures140866CB0Strc* pCaptures)
{
    *(const void* volatile*)&pCopy->pVTable = (const void*)((char*)g_000000014162BCF0);
    pCopy->tCaptures.pOwner = pCaptures->pOwner;
    String_140853430(&pCopy->tCaptures.tState, &pCaptures->tState);
    pCopy->tCaptures.nValue = pCaptures->nValue;
    pCopy->tCaptures.pContext = pCaptures->pContext;
    *(const void* volatile*)&pCopy->pVTable = g_000000014166E1B8;
    return pCopy;
}
