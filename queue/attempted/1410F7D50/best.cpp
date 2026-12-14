extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDB80[];   // 0x00000001417BDB80

struct Locale_1410FAB30
{
    void** pVtbl;                           // 0x00
    void* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int nLocale;                            // 0x20, a four-character code such as 'enUS'
};

void sub_0000000141224340(Locale_1410FAB30* pDest, const Locale_1410FAB30* pSrc);   // 0x0000000141224340

struct Bound_1410F7D50
{
    Locale_1410FAB30 tLocale;               // 0x00
    char unk0x28[0x10];
    void* p38;                              // 0x38
};

struct Source_1410F7D50
{
    void* p00;                              // 0x00
    Bound_1410F7D50 tBound;                 // 0x08
};

struct Callable_1410F7D50
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    Locale_1410FAB30 tLocale;               // 0x10
    char unk0x38[0x10];
    void* p48;                              // 0x48
};

// Builds the callable from its bound state: copies the first pointer, default-builds the locale member, copies it over,
// copies the last pointer, then sets the final vtable.
// 0x00000001410F7D50
Callable_1410F7D50* sub_00000001410F7D50(Callable_1410F7D50* pThis, const Source_1410F7D50* pSource)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->p08 = pSource->p00;
    const Bound_1410F7D50* pBound = &pSource->tBound;
    Locale_1410FAB30* pLocale = &pThis->tLocale;
    pLocale->pVtbl = g_00000001417E0FB0;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    sub_0000000141224340(pLocale, &pBound->tLocale);
    pThis->p48 = pBound->p38;
    pThis->pVtbl = g_00000001417BDB80;
    return pThis;
}
