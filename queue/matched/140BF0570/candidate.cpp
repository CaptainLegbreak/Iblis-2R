// The virtual copy of a callable whose captures are an int, a byte range and a flag: base vtable, captures copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3B08[];   // 0x00000001416A3B08
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_140BF0570
{
    void** pVtbl;              // 0x00
    int nValue;                // 0x08
    const void* pData;         // 0x10
    unsigned long long nSize;  // 0x18
    void* pUnk20[3];           // 0x20
    bool bFlag;                // 0x38
};

// 0x0000000140BF0570
Callable_140BF0570* sub_0000000140BF0570(const Callable_140BF0570* pThis, Callable_140BF0570* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_00000001416A3B08;
    return pWhere;
}
