// A blz::function functor's copy into new storage (its vtable's copy slot): the base functor vtable is stored
// first, then the 16 captured bytes, then this functor's own vtable. The vtable pointer is volatile so that the
// base vtable store survives, as a constructor's does.
struct D2CaptureStrc
{
    long long nA;                           // 0x00
    long long nB;                           // 0x08
};

struct D2FunctorStrc
{
    const void* volatile pVTable;           // 0x00
    D2CaptureStrc tCapture;                 // 0x08
};

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417BF6A0[];   // 0x00000001417BF6A0

// 0x000000014111BAA0
D2FunctorStrc* sub_000000014111BAA0(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->tCapture = pThis->tCapture;
    pDest->pVTable = g_00000001417BF6A0;
    return pDest;
}
