// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166BA78[];   // 0x000000014166BA78

struct Captures_1407CAD80
{
    void* pObject;                          // 0x00

    Captures_1407CAD80(Captures_1407CAD80&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_1407CAD80
{
    void** pVtbl;                           // 0x00
    Captures_1407CAD80 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001407CAD80
Callable_1407CAD80* sub_00000001407CAD80(Callable_1407CAD80* pThis, Callable_1407CAD80* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_1407CAD80(static_cast<Captures_1407CAD80&&>(pThis->tCaptures));
    pWhere->pVtbl = g_000000014166BA78;
    return pWhere;
}
