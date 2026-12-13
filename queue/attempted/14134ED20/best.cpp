// A blz::function functor's copy into new storage (its vtable's copy slot): the base functor vtable is stored
// first, then the captured int, then this functor's own vtable. The vtable pointer is volatile so that the base
// vtable store survives, as a constructor's does.
struct D2FunctorStrc
{
    const void* volatile pVTable;           // 0x00
    int nCapture;                           // 0x08
};

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_00000001417FA148[];   // 0x00000001417FA148

// 0x000000014134ED20
D2FunctorStrc* sub_000000014134ED20(const D2FunctorStrc* pThis, D2FunctorStrc* pDest)
{
    pDest->pVTable = g_0000000141717548;
    pDest->nCapture = pThis->nCapture;
    pDest->pVTable = g_00000001417FA148;
    return pDest;
}
