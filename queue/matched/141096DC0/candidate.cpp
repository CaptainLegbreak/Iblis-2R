struct D2Capture14111B470Strc
{
    void* aCapture[2];                  // 0x00
    double fCapture;                    // 0x10
};

struct D2Functor141096DC0Strc
{
    const void* pVTable;                // 0x00
    D2Capture14111B470Strc tCapture;         // 0x08
};

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern const void* const g_00000001416D1CD0[];   // 0x00000001416D1CD0

// The functor's copy-into-storage slot: the base constructor's vtable store, the captures, then the derived vtable.
// Both vtable stores are volatile: match.py cannot mark a vftable, so the vtables are written as marked globals
// and the stores must stay in the constructor order.
// 0x0000000141096DC0
D2Functor141096DC0Strc* sub_0000000141096DC0(const D2Functor141096DC0Strc* pThis, void* pStorage)
{
    D2Functor141096DC0Strc* pCopy = (D2Functor141096DC0Strc*)pStorage;
    *(const void* volatile*)&pCopy->pVTable = (const void*)g_000000014162B7F8;
    pCopy->tCapture = pThis->tCapture;
    *(const void* volatile*)&pCopy->pVTable = g_00000001416D1CD0;
    return pCopy;
}
