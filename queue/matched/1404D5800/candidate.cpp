// The virtual copy of a callable whose captures are a flag and a byte range: base vtable, captures copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141736370[];   // 0x0000000141736370
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_1404D5800
{
    void** pVtbl;              // 0x00
    bool bFlag;                // 0x08
    const void* pData;         // 0x10
    unsigned long long nSize;  // 0x18
};

// 0x00000001404D5800
Callable_1404D5800* sub_00000001404D5800(const Callable_1404D5800* pThis, Callable_1404D5800* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141736370;
    return pWhere;
}
