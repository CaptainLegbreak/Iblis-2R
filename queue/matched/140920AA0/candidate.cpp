// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141672958[];   // 0x0000000141672958

struct Capture_140920AA0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140920AA0
{
    Capture_140920AA0 tFirst;               // 0x00
    Capture_140920AA0 tSecond;              // 0x10

};

struct Callable_140920AA0
{
    void** pVtbl;                           // 0x00
    Captures_140920AA0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140920AA0
Callable_140920AA0* sub_0000000140920AA0(const Callable_140920AA0* pThis, Callable_140920AA0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140920AA0(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141672958;
    return pWhere;
}
