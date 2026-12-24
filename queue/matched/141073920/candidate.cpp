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

struct Payload_1410B91F0
{
    void* aData[5];

    Payload_1410B91F0(const Payload_1410B91F0& other);   // 0x00000001400660D0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_141073920
{
    void* p00;                              // 0x00
    bool b08;                               // 0x08
    char aUnk09[0x07];
    Payload_1410B91F0 tObject;              // 0x10
    Message_000000014119FAD0 tLocale;               // 0x38
    void* p60;                              // 0x60
};

struct Callable_141073920
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char aUnk11[0x07];
    Payload_1410B91F0 tObject;              // 0x18
    Message_000000014119FAD0 tLocale;               // 0x40
    void* p68;                              // 0x68
};

// Builds the callable from the bound arguments: copies the pointer and flag, copy-constructs the object, default-builds
// the locale member and copies it over, copies the last pointer, then sets the final vtable.
// 0x0000000141073920
Callable_141073920* sub_0000000141073920(Callable_141073920* pThis, const Bound_141073920* pBound)
{
    pThis->pVtbl = g_000000014162B7F8;
    pThis->p08 = pBound->p00;
    pThis->b10 = pBound->b08;
    new (&pThis->tObject) Payload_1410B91F0(pBound->tObject);
    Message_000000014119FAD0* pLocale = &pThis->tLocale;
    pLocale->pVtbl = g_00000001416F3A18;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_000000014119FAD0*)(&pBound->tLocale));
    pThis->p68 = pBound->p60;
    pThis->pVtbl = g_00000001416D0640;
    return pThis;
}
