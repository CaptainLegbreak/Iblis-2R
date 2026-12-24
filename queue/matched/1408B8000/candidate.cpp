// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166FB20[];   // 0x000000014166FB20

struct Capture_1408B8000
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1408B8000
{
    void* pObject;                          // 0x00
    Capture_1408B8000 tCapture;             // 0x08

    Captures_1408B8000(const Captures_1408B8000& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_1408B8000
{
    void** pVtbl;                           // 0x00
    Captures_1408B8000 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001408B8000
Callable_1408B8000* sub_00000001408B8000(const Callable_1408B8000* pThis, Callable_1408B8000* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1408B8000(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166FB20;
    return pWhere;
}
