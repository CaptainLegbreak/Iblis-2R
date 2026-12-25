extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F7910[];   // 0x00000001416F7910
extern void* g_00000001416D1D90[];   // 0x00000001416D1D90

struct Message_00000001411C2970
{
    void MergeFrom(const Message_00000001411C2970& from);   // 0x00000001411C2970
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
};


struct Callable_1410963B0
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Message_00000001411C2970 tInner;                       // 0x10
};

// Clones the callable into pWhere: copies the bound object, default-builds the inner member, copies it over, then sets the final vtable.
// 0x00000001410963B0
Callable_1410963B0* sub_00000001410963B0(const Callable_1410963B0* pThis, Callable_1410963B0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    Message_00000001411C2970* pInner = &pWhere->tInner;
    pInner->pVtbl = g_00000001416F7910;
    pInner->p08 = nullptr;
    pInner->p20 = nullptr;
    pInner->p28 = nullptr;
    pInner->n30 = 0;
    pInner->p10 = nullptr;
    pInner->p18 = nullptr;
    pInner->MergeFrom(*(const Message_00000001411C2970*)(&pThis->tInner));
    pWhere->pVtbl = g_00000001416D1D90;
    return pWhere;
}
