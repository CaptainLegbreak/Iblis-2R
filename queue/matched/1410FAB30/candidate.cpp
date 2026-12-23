extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDE90[];   // 0x00000001417BDE90

struct Message_0000000141224340
{
    void MergeFrom(const Message_0000000141224340& from);   // 0x0000000141224340
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int nLocale;                            // 0x20, a four-character code such as 'enUS'
};


struct Callable_1410FAB30
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
    Message_0000000141224340 tLocale;               // 0x18
    void* p40;                              // 0x40
};

// Clones the callable into pWhere: copies the bound pointers, default-builds the locale member, copies it over,
// copies the last pointer, then sets the final vtable.
// 0x00000001410FAB30
Callable_1410FAB30* sub_00000001410FAB30(const Callable_1410FAB30* pThis, Callable_1410FAB30* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->p08 = pThis->p08;
    pWhere->p10 = pThis->p10;
    Message_0000000141224340* pLocale = &pWhere->tLocale;
    pLocale->pVtbl = g_00000001417E0FB0;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_0000000141224340*)(&pThis->tLocale));
    pWhere->p40 = pThis->p40;
    pWhere->pVtbl = g_00000001417BDE90;
    return pWhere;
}
