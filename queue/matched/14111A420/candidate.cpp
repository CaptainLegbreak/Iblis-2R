extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E4FE8[];   // 0x00000001417E4FE8
extern void* g_00000001417BFAD0[];   // 0x00000001417BFAD0

struct Message_0000000141247D80
{
    void MergeFrom(const Message_0000000141247D80& from);   // 0x0000000141247D80
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
};


struct Callable_14111A420
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Message_0000000141247D80 tInner;                       // 0x10
};

// Clones the callable into pWhere: copies the bound object, default-builds the inner member, copies it over, then sets the final vtable.
// 0x000000014111A420
Callable_14111A420* sub_000000014111A420(const Callable_14111A420* pThis, Callable_14111A420* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    Message_0000000141247D80* pInner = &pWhere->tInner;
    pInner->pVtbl = g_00000001417E4FE8;
    pInner->p08 = nullptr;
    pInner->p20 = nullptr;
    pInner->p28 = nullptr;
    pInner->n30 = 0;
    pInner->p10 = nullptr;
    pInner->p18 = nullptr;
    pInner->MergeFrom(*(const Message_0000000141247D80*)(&pThis->tInner));
    pWhere->pVtbl = g_00000001417BFAD0;
    return pWhere;
}
