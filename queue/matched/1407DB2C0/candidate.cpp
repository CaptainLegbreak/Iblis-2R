// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (two 16-byte captures): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014166C140[];   // 0x000000014166C140

struct Capture_1407DB2C0
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_1407DB2C0
{
    Capture_1407DB2C0 tFirst;               // 0x00
    Capture_1407DB2C0 tSecond;              // 0x10

};

struct Callable_1407DB2C0
{
    void** pVtbl;                           // 0x00
    Captures_1407DB2C0 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x00000001407DB2C0
Callable_1407DB2C0* sub_00000001407DB2C0(const Callable_1407DB2C0* pThis, Callable_1407DB2C0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_1407DB2C0(pThis->tCaptures);
    pWhere->pVtbl = g_000000014166C140;
    return pWhere;
}
