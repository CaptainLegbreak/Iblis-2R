// Copy-constructs the callable into pWhere: the base constructor sets the base vtable (0x14162B7F8), the first capture
// is copied, the captured text is copied from its data and size, then the derived vtable is installed.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141715950[];   // 0x0000000141715950

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_141307D30
{
    void** pVtbl;                           // 0x00
    void* pTarget;                          // 0x08
    const char* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
};

// 0x0000000141307D30
Callable_141307D30* sub_0000000141307D30(const Callable_141307D30* pThis, Callable_141307D30* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pTarget = pThis->pTarget;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141715950;
    return pWhere;
}
