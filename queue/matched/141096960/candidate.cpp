extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F7878[];   // 0x00000001416F7878
extern void* g_00000001416D2360[];   // 0x00000001416D2360

struct Message_1411C3D20
{
    void MergeFrom(const Message_1411C3D20& from);   // 0x00000001411C3D20
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
};


struct Callable_141096960
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Message_1411C3D20 tInner;                       // 0x10
};

// Clones the callable into pWhere: copies the bound object, default-builds the inner member, copies it over, then sets the final vtable.
// 0x0000000141096960
Callable_141096960* sub_0000000141096960(const Callable_141096960* pThis, Callable_141096960* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pObject = pThis->pObject;
    Message_1411C3D20* pInner = &pWhere->tInner;
    pInner->pVtbl = g_00000001416F7878;
    pInner->p08 = nullptr;
    pInner->p20 = nullptr;
    pInner->p28 = nullptr;
    pInner->n30 = 0;
    pInner->p10 = nullptr;
    pInner->p18 = nullptr;
    pInner->MergeFrom(*(const Message_1411C3D20*)(&pThis->tInner));
    pWhere->pVtbl = g_00000001416D2360;
    return pWhere;
}
