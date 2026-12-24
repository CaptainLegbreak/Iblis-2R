// std::_Func_impl_no_alloc::_Move of a callable holding one owning pointer, which is taken from the source: writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166BA90[];   // 0x000000014166BA90

struct Captures_1407CAE30
{
    void* pObject;                          // 0x00

    Captures_1407CAE30(Captures_1407CAE30&& tOther) : pObject(tOther.pObject)
    {
        tOther.pObject = nullptr;
    }
};

struct Callable_1407CAE30
{
    void** pVtbl;                           // 0x00
    Captures_1407CAE30 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001407CAE30
Callable_1407CAE30* sub_00000001407CAE30(Callable_1407CAE30* pThis, Callable_1407CAE30* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_1407CAE30(static_cast<Captures_1407CAE30&&>(pThis->tCaptures));
    pWhere->pVtbl = g_000000014166BA90;
    return pWhere;
}
