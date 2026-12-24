extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416F3A18[];   // 0x00000001416F3A18
extern void* g_00000001416D0640[];   // 0x00000001416D0640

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

struct Payload_1412F4B00
{
    void* aData[2];

    Payload_1412F4B00(const Payload_1412F4B00& other);   // 0x000000014007E0E0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Callable_141073870
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char aUnk11[0x07];
    Payload_1412F4B00 tObject;              // 0x18
    char aUnk28[0x18];
    Message_000000014119FAD0 tLocale;               // 0x40
    void* p68;                              // 0x68
};

// Clones the callable into pWhere: copies the pointer and flag, copy-constructs the object, default-builds the locale
// member and copies it over, copies the last pointer, then sets the final vtable.
// 0x0000000141073870
Callable_141073870* sub_0000000141073870(const Callable_141073870* pThis, Callable_141073870* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->p08 = pThis->p08;
    pWhere->b10 = pThis->b10;
    new (&pWhere->tObject) Payload_1412F4B00(pThis->tObject);
    Message_000000014119FAD0* pLocale = &pWhere->tLocale;
    pLocale->pVtbl = g_00000001416F3A18;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_000000014119FAD0*)(&pThis->tLocale));
    pWhere->p68 = pThis->p68;
    pWhere->pVtbl = g_00000001416D0640;
    return pWhere;
}
