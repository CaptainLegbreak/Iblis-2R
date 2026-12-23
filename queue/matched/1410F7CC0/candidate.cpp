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

struct Payload_14113D830
{
    void* aData[5];

    Payload_14113D830(const Payload_14113D830& other);   // 0x000000014006B8F0
};
typedef unsigned long long size_t;
inline void* __cdecl operator new(size_t nSize, void* pWhere) noexcept
{
    (void)nSize;
    return pWhere;
}

struct Bound_1410F7CC0
{
    void* p00;                              // 0x00
    bool b08;                               // 0x08
    char aUnk09[0x07];
    Payload_14113D830 tObject;              // 0x10
    Message_0000000141224340 tLocale;               // 0x38
    void* p60;                              // 0x60
};

struct Callable_1410F7CC0
{
    void** volatile pVtbl;                  // 0x00
    void* p08;                              // 0x08
    bool b10;                               // 0x10
    char aUnk11[0x07];
    Payload_14113D830 tObject;              // 0x18
    Message_0000000141224340 tLocale;               // 0x40
    void* p68;                              // 0x68
};

// Builds the callable from the bound arguments: copies the pointer and flag, copy-constructs the object, default-builds
// the locale member and copies it over, copies the last pointer, then sets the final vtable.
// 0x00000001410F7CC0
Callable_1410F7CC0* sub_00000001410F7CC0(Callable_1410F7CC0* pThis, const Bound_1410F7CC0* pBound)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->p08 = pBound->p00;
    pThis->b10 = pBound->b08;
    new (&pThis->tObject) Payload_14113D830(pBound->tObject);
    Message_0000000141224340* pLocale = &pThis->tLocale;
    pLocale->pVtbl = g_00000001417E0FB0;
    pLocale->nLocale = 'enUS';
    pLocale->p08 = nullptr;
    pLocale->n14 = 0;
    pLocale->n18 = 0;
    pLocale->n1C = 0;
    pLocale->n10 = 0;
    pLocale->MergeFrom(*(const Message_0000000141224340*)(&pBound->tLocale));
    pThis->p68 = pBound->p60;
    pThis->pVtbl = g_00000001417BDC50;
    return pThis;
}
