struct D2Capture14111B210Strc
{
    void* aCapture[2];                  // 0x00
    double fCapture;                    // 0x10
};

struct D2Functor14111B210Strc
{
    const void* pVTable;                // 0x00
    D2Capture14111B210Strc tCapture;         // 0x08
};

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417BF860[];   // 0x00000001417BF860

// The functor's copy-into-storage slot: the base constructor's vtable store, the captures, then the derived vtable.
// Both vtable stores are volatile: match.py cannot mark a vftable, so the vtables are written as marked globals
// and the stores must stay in the constructor order.
// 0x000000014111B210
D2Functor14111B210Strc* sub_000000014111B210(const D2Functor14111B210Strc* pThis, void* pStorage)
{
    D2Functor14111B210Strc* pCopy = (D2Functor14111B210Strc*)pStorage;
    *(const void* volatile*)&pCopy->pVTable = g_0000000141717548;
    pCopy->tCapture = pThis->tCapture;
    *(const void* volatile*)&pCopy->pVTable = g_00000001417BF860;
    return pCopy;
}
