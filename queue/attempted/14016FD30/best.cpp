// Constructs a callable by moving its captures in: a value copied by its own helper, a pointer, and a range whose
// two ends are taken from the source.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014171D628[];   // 0x000000014171D628

void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Captures_14016FD30
{
    unsigned long long nObject;             // 0x00, copied by its own helper
    char unk0x08[0x28 - 0x08];
    void* pOwner;                           // 0x28
    void* pFirst;                           // 0x30
    void* pLast;                            // 0x38
};

struct Callable_14016FD30
{
    void** pVtbl;                           // 0x00
    unsigned long long nObject;             // 0x08
    char unk0x10[0x30 - 0x10];
    void* pOwner;                           // 0x30
    void* pFirst;                           // 0x38
    void* pLast;                            // 0x40
};

// 0x000000014016FD30
Callable_14016FD30* sub_000000014016FD30(Callable_14016FD30* pThis, Captures_14016FD30* pCaptures)
{
    pThis->pVtbl = g_0000000141717548;
    pThis->nObject = 1;
    sub_000000014008F8C0(&pThis->nObject, &pCaptures->nObject);
    pThis->pOwner = pCaptures->pOwner;
    pThis->pFirst = pCaptures->pFirst;
    pThis->pLast = pCaptures->pLast;
    pCaptures->pFirst = 0;
    pCaptures->pLast = 0;
    pThis->pVtbl = g_000000014171D628;
    return pThis;
}
