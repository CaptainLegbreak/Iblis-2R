// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014162FAC8[];   // 0x000000014162FAC8

struct Capture_1400C5CC0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1400C5CC0
{
    void* pObject;                          // 0x00
    Capture_1400C5CC0 tCapture;             // 0x08

    Captures_1400C5CC0(const Captures_1400C5CC0& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_1400C5CC0
{
    void** pVtbl;                           // 0x00
    Captures_1400C5CC0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001400C5CC0
Callable_1400C5CC0* sub_00000001400C5CC0(const Callable_1400C5CC0* pThis, Callable_1400C5CC0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1400C5CC0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014162FAC8;
    return pWhere;
}
