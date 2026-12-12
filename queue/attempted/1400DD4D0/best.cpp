// std::_Func_impl_no_alloc::_Move/_Copy of a small callable (a pointer and a 16-byte capture), slots 2 and 3 of the
// vtable at 0x14171B3A8, written with explicit vtable stores: the _Func_base table first, then the derived one.
struct Capture
{
    void* pFirst;                           // 0x00
    void* pSecond;                          // 0x08
};

struct FuncImpl
{
    const void* pVtable;                    // 0x00
    void* pObject;                          // 0x08
    Capture tCapture;                       // 0x10
};

extern const void* const g_0000000141717548[];   // 0x0000000141717548
extern const void* const g_000000014171B3A8[];   // 0x000000014171B3A8

// 0x00000001400DD4D0
FuncImpl* sub_00000001400DD4D0(const FuncImpl* pThis, FuncImpl* pWhere)
{
    *(const void* volatile*)&pWhere->pVtable = g_0000000141717548;   // non-original: volatile keeps the base store
    pWhere->pObject = pThis->pObject;
    pWhere->tCapture = pThis->tCapture;
    *(const void* volatile*)&pWhere->pVtable = g_000000014171B3A8;
    return pWhere;
}
