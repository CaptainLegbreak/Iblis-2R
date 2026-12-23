extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417E0FB0[];   // 0x00000001417E0FB0
extern void* g_00000001417BDC50[];   // 0x00000001417BDC50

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

struct Payload_1413832F0
{
    void* aData[2];

    Payload_1413832F0(const Payload_1413832F0& other);   // 0x000000014008D6F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Callable_1410F7C10
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char aUnk11[0x07];
    Payload_1413832F0 tObject;              // 0x18
    char aUnk28[0x18];
    Message_0000000141224340 tLocale;               // 0x40
    void* p68;                              // 0x68
};

// Clones the callable into pWhere: copies the pointer and flag, copy-constructs the object, default-builds the locale
// member and copies it over, copies the last pointer, then sets the final vtable.
// 0x00000001410F7C10
Callable_1410F7C10* sub_00000001410F7C10(const Callable_1410F7C10* pThis, Callable_1410F7C10* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->p08 = pThis->p08;
    pWhere->b10 = pThis->b10;
    new (&pWhere->tObject) Payload_1413832F0(pThis->tObject);
    Message_0000000141224340* pLocale = &pWhere->tLocale;
    pLocale->pVtbl = g_00000001417E0FB0;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_0000000141224340*)(&pThis->tLocale));
    pWhere->p68 = pThis->p68;
    pWhere->pVtbl = g_00000001417BDC50;
    return pWhere;
}
