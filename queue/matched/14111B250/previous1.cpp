extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E4F50[];   // 0x00000001417E4F50
extern void* g_00000001417BF520[];   // 0x00000001417BF520

struct Inner_14111B250
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    void* p28;                              // 0x28
    int n30;                                // 0x30
};

void sub_00000001412464E0(Inner_14111B250* pDest, const Inner_14111B250* pSrc);   // 0x00000001412464E0

struct Callable_14111B250
{
    void** volatile pVtbl;                  // 0x00
    void* pObject;                          // 0x08
    Inner_14111B250 tInner;                       // 0x10
};

// Clones the callable into pWhere: copies the bound object, default-builds the inner member, copies it over, then sets the final vtable.
// 0x000000014111B250
Callable_14111B250* sub_000000014111B250(const Callable_14111B250* pThis, Callable_14111B250* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pObject = pThis->pObject;
    Inner_14111B250* pInner = &pWhere->tInner;
    pInner->pVtbl = g_00000001417E4F50;
    pInner->p08 = nullptr;
    pInner->p20 = nullptr;
    pInner->p28 = nullptr;
    pInner->n30 = 0;
    pInner->p10 = nullptr;
    pInner->p18 = nullptr;
    sub_00000001412464E0(pInner, &pThis->tInner);
    pWhere->pVtbl = g_00000001417BF520;
    return pWhere;
}
