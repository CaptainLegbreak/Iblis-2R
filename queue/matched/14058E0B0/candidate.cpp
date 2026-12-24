// Ported by tools/clone_port.py from the verified 0x00000001403AD460 (sub_00000001403AD460): the same code once relocations are masked.
// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014164E758[];   // 0x000000014164E758

struct Capture_1403AD460
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1403AD460
{
    Capture_1403AD460 tFirst;               // 0x00
    Capture_1403AD460 tSecond;              // 0x10

};

struct Callable_1403AD460
{
    void** pVtbl;                           // 0x00
    Captures_1403AD460 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x000000014058E0B0
Callable_1403AD460* sub_000000014058E0B0(const Callable_1403AD460* pThis, Callable_1403AD460* pWhere)
{
    pWhere->pVtbl = (void**)g_000000014162BCF0;
    new (&pWhere->tCaptures) Captures_1403AD460(pThis->tCaptures);
    pWhere->pVtbl = g_000000014164E758;
    return pWhere;
}
