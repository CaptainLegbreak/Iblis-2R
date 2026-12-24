// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164E728[];   // 0x000000014164E728

struct Capture_14058E5F0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_14058E5F0
{
    void* pObject;                          // 0x00
    Capture_14058E5F0 tCapture;             // 0x08

    Captures_14058E5F0(const Captures_14058E5F0& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_14058E5F0
{
    void** pVtbl;                           // 0x00
    Captures_14058E5F0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x000000014058E5F0
Callable_14058E5F0* sub_000000014058E5F0(const Callable_14058E5F0* pThis, Callable_14058E5F0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_14058E5F0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014164E728;
    return pWhere;
}
