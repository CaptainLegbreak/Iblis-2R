// The virtual copy of a callable whose captures are an int, a byte range and a flag: base vtable, captures copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417908B0[];   // 0x00000001417908B0
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_140C6B9C0
{
    void** pVtbl;              // 0x00
    int nValue;                // 0x08
    const void* pData;         // 0x10
    unsigned long long nSize;  // 0x18
    void* pUnk20[3];           // 0x20
    bool bFlag;                // 0x38
};

// 0x0000000140C6B9C0
Callable_140C6B9C0* sub_0000000140C6B9C0(const Callable_140C6B9C0* pThis, Callable_140C6B9C0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->nValue = pThis->nValue;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->bFlag = pThis->bFlag;
    pWhere->pVtbl = g_00000001417908B0;
    return pWhere;
}
