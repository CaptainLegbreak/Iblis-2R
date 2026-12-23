extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E5118[];   // 0x00000001417E5118
extern void* g_00000001417BF730[];   // 0x00000001417BF730

struct Message_1412486C0
{
    void MergeFrom(const Message_1412486C0& from);   // 0x00000001412486C0
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
};


struct Callable_14111B010
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Message_1412486C0 tInner;                       // 0x10
};

// Clones the callable into pWhere: copies the bound object, default-builds the inner member, copies it over, then sets the final vtable.
// 0x000000014111B010
Callable_14111B010* sub_000000014111B010(const Callable_14111B010* pThis, Callable_14111B010* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    Message_1412486C0* pInner = &pWhere->tInner;
    pInner->pVtbl = g_00000001417E5118;
    pInner->p08 = nullptr;
    pInner->p20 = nullptr;
    pInner->p28 = nullptr;
    pInner->n30 = 0;
    pInner->p10 = nullptr;
    pInner->p18 = nullptr;
    pInner->MergeFrom(*(const Message_1412486C0*)(&pThis->tInner));
    pWhere->pVtbl = g_00000001417BF730;
    return pWhere;
}
