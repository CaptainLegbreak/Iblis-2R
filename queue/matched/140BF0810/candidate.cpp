// The virtual copy of a callable whose captures are a pointer, a flag, a number, a byte range and one more pointer:
// base vtable, captures copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3B98[];   // 0x00000001416A3B98
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_140BF0810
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

// 0x0000000140BF0810
Callable_140BF0810* sub_0000000140BF0810(const Callable_140BF0810* pThis, Callable_140BF0810* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    pWhere->bFlag = pThis->bFlag;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pExtra = pThis->pExtra;
    pWhere->pVtbl = g_00000001416A3B98;
    return pWhere;
}
