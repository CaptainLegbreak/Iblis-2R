// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_00000001416AF5A0[];   // 0x00000001416AF5A0

struct Capture_140C93EE0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140C93EE0
{
    Capture_140C93EE0 tFirst;               // 0x00
    Capture_140C93EE0 tSecond;              // 0x10

};

struct Callable_140C93EE0
{
    void** pVtbl;                           // 0x00
    Captures_140C93EE0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140C93EE0
Callable_140C93EE0* sub_0000000140C93EE0(const Callable_140C93EE0* pThis, Callable_140C93EE0* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_140C93EE0(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416AF5A0;
    return pWhere;
}
