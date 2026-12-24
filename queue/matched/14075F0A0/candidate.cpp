// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a 12-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_0000000141668288[];   // 0x0000000141668288

struct Capture_14075F0A0
{
    float x;                                // 0x00
    float y;                                // 0x04
    float z;                                // 0x08
};

struct Captures_14075F0A0
{
    Capture_14075F0A0 tValue;               // 0x00
};

struct Callable_14075F0A0
{
    void** pVtbl;                           // 0x00
    Captures_14075F0A0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x000000014075F0A0
Callable_14075F0A0* sub_000000014075F0A0(const Callable_14075F0A0* pThis, Callable_14075F0A0* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    new (&pWhere->tCaptures) Captures_14075F0A0(pThis->tCaptures);
    pWhere->pVtbl = g_0000000141668288;
    return pWhere;
}
