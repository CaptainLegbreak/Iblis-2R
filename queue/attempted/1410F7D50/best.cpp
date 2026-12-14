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

struct Value_1410F7D50
{
    Locale_1410FAB30 tLocale;               // 0x00
    char unk0x28[0x10];
    void* pTail;                            // 0x38
};

struct Bound_1410F7D50
{
    void* pHead;                            // 0x00
    Value_1410F7D50 tValue;                 // 0x08
};

struct Callable_1410F7D50
{
    void** volatile pVtbl;                  // 0x00
    Bound_1410F7D50 tBound;                 // 0x08
};

__forceinline void CopyLocale_1410F7D50(Locale_1410FAB30* pTo, const Locale_1410FAB30* pFrom)
{
    pTo->pVtbl = g_00000001417E0FB0;
    pTo->p08 = nullptr;
    pTo->n14 = 0;
    pTo->n18 = 0;
    pTo->n1C = 0;
    pTo->n10 = 0;
    pTo->nLocale = 'enUS';
    sub_0000000141224340(pTo, pFrom);
}

__forceinline void CopyValue_1410F7D50(Value_1410F7D50* pTo, const Value_1410F7D50* pFrom)
{
    CopyLocale_1410F7D50(&pTo->tLocale, &pFrom->tLocale);
    pTo->pTail = pFrom->pTail;
}

__forceinline void CopyBound_1410F7D50(Bound_1410F7D50* pTo, const Bound_1410F7D50* pFrom)
{
    pTo->pHead = pFrom->pHead;
    CopyValue_1410F7D50(&pTo->tValue, &pFrom->tValue);
}

// Builds the callable from its bound state: the head pointer, the locale and the tail pointer.
// 0x00000001410F7D50
Callable_1410F7D50* sub_00000001410F7D50(Callable_1410F7D50* pThis, const Bound_1410F7D50* pFrom)
{
    pThis->pVtbl = g_0000000141717548;
    CopyBound_1410F7D50(&pThis->tBound, pFrom);
    pThis->pVtbl = g_00000001417BDB80;
    return pThis;
}
