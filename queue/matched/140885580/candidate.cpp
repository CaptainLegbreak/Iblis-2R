// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166EC68[];   // 0x000000014166EC68

struct Captures_140885580
{
    void* pObject;                          // 0x00

    Captures_140885580(Captures_140885580&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_140885580
{
    void** pVtbl;                           // 0x00
    Captures_140885580 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140885580
Callable_140885580* sub_0000000140885580(Callable_140885580* pThis, Callable_140885580* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_140885580(static_cast<Captures_140885580&&>(pThis->tCaptures));
    pWhere->pVtbl = g_000000014166EC68;
    return pWhere;
}
