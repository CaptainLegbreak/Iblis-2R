// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166FB50[];   // 0x000000014166FB50

struct Capture_1408B8040
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1408B8040
{
    void* pObject;                          // 0x00
    Capture_1408B8040 tCapture;             // 0x08

    Captures_1408B8040(const Captures_1408B8040& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_1408B8040
{
    void** pVtbl;                           // 0x00
    Captures_1408B8040 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001408B8040
Callable_1408B8040* sub_00000001408B8040(const Callable_1408B8040* pThis, Callable_1408B8040* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1408B8040(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166FB50;
    return pWhere;
}
