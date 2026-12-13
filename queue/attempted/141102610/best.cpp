// Copy-constructs the callable into pWhere: the base vtable (0x141717548) is set, the first capture is copied,
// the captured text is copied from its data and size, the last capture is copied, then the derived vtable is installed.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BE4E8[];   // 0x00000001417BE4E8

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

struct Callable_141102610
{
    void** pVtbl;                           // 0x00
    void* pTarget;                          // 0x08
    const char* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
    char aText20[0x38 - 0x20];
    void* pTail;                            // 0x38
};

// 0x0000000141102610
Callable_141102610* sub_0000000141102610(const Callable_141102610* pThis, Callable_141102610* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pTarget = pThis->pTarget;
    sub_000000014005CDA0(&pWhere->pData, pThis->pData, pThis->nSize);
    pWhere->pTail = pThis->pTail;
    pWhere->pVtbl = g_00000001417BE4E8;
    return pWhere;
}
