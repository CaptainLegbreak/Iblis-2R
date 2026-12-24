// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A4FA0[];   // 0x00000001416A4FA0

struct Capture_140C05270
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140C05270
{
    void* pObject;                          // 0x00
    Capture_140C05270 tCapture;             // 0x08

    Captures_140C05270(const Captures_140C05270& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_140C05270
{
    void** pVtbl;                           // 0x00
    Captures_140C05270 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140C05270
Callable_140C05270* sub_0000000140C05270(const Callable_140C05270* pThis, Callable_140C05270* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140C05270(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A4FA0;
    return pWhere;
}
