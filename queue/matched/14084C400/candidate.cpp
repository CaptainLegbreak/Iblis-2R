// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417592B0[];   // 0x00000001417592B0

struct Capture_14084C400
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_14084C400
{
    Capture_14084C400 tFirst;               // 0x00
    Capture_14084C400 tSecond;              // 0x10

};

struct Callable_14084C400
{
    void** pVtbl;                           // 0x00
    Captures_14084C400 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x000000014084C400
Callable_14084C400* sub_000000014084C400(const Callable_14084C400* pThis, Callable_14084C400* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    new (&pWhere->tCaptures) Captures_14084C400(pThis->tCaptures);
    pWhere->pVtbl = g_00000001417592B0;
    return pWhere;
}
