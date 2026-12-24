extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern void* g_00000001416D0878[];   // 0x00000001416D0878

struct Message_000000014119FAD0
{
    void MergeFrom(const Message_000000014119FAD0& from);   // 0x000000014119FAD0
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int nLocale;                            // 0x20, a four-character code such as 'enUS'
};


struct Callable_141076790
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    Message_000000014119FAD0 tLocale;               // 0x18
    void* p40;                              // 0x40
};

// Clones the callable into pWhere: copies the bound pointers, default-builds the locale member, copies it over,
// copies the last pointer, then sets the final vtable.
// 0x0000000141076790
Callable_141076790* sub_0000000141076790(const Callable_141076790* pThis, Callable_141076790* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->p08 = pThis->p08;
    pWhere->p10 = pThis->p10;
    Message_000000014119FAD0* pLocale = &pWhere->tLocale;
    pLocale->pVtbl = g_00000001416F3A18;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_000000014119FAD0*)(&pThis->tLocale));
    pWhere->p40 = pThis->p40;
    pWhere->pVtbl = g_00000001416D0878;
    return pWhere;
}
