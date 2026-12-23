// The virtual copy of a callable whose captures are a pointer, a flag, a number, a byte range and one more pointer:
// base vtable, captures copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141790970[];   // 0x0000000141790970
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_140C6BC60
{
    void** pVtbl;              // 0x00
    void* pContext;            // 0x08
    bool bFlag;                // 0x10
    unsigned char aPad11[7];   // 0x11
    int nValue;                // 0x18
    const void* pData;         // 0x20
    unsigned long long nSize;  // 0x28
    unsigned char aRest[0x18]; // 0x30
    void* pExtra;              // 0x48
};

// 0x0000000140C6BC60
Callable_140C6BC60* sub_0000000140C6BC60(const Callable_140C6BC60* pThis, Callable_140C6BC60* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_0000000141790970;
    return pWhere;
}
