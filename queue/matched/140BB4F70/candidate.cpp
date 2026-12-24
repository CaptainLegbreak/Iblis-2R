// std::_Func_impl_no_alloc::_Copy/_Move of a small callable (a pointer and a 16-byte capture): writes the
// _Func_base vtable, copies the callable, then the derived vtable.
#include <new>

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A0E80[];   // 0x00000001416A0E80

struct Capture_140BB4F70
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct Captures_140BB4F70
{
    void* pObject;                          // 0x00
    Capture_140BB4F70 tCapture;             // 0x08

    Captures_140BB4F70(const Captures_140BB4F70& tOther) : pObject(tOther.pObject), tCapture(tOther.tCapture) {}
};

struct Callable_140BB4F70
{
    void** pVtbl;                           // 0x00
    Captures_140BB4F70 tCaptures;           // 0x08
};

typedef unsigned long long size_t;


// 0x0000000140BB4F70
Callable_140BB4F70* sub_0000000140BB4F70(const Callable_140BB4F70* pThis, Callable_140BB4F70* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    new (&pWhere->tCaptures) Captures_140BB4F70(pThis->tCaptures);
    pWhere->pVtbl = g_00000001416A0E80;
    return pWhere;
}
