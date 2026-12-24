// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014169F248[];   // 0x000000014169F248

struct Capture_140B96150
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140B96150
{
    void* pObject;                          // 0x00
    Capture_140B96150 tCapture;             // 0x08

    Captures_140B96150(const Captures_140B96150& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_140B96150
{
    void** pVtbl;                           // 0x00
    Captures_140B96150 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140B96150
Callable_140B96150* sub_0000000140B96150(const Callable_140B96150* pThis, Callable_140B96150* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140B96150(pThis->tCaptures);
    pWhere->pVtbl = g_000000014169F248;
    return pWhere;
}
