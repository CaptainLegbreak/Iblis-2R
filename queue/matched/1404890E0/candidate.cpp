// The virtual copy of a callable whose captures are a flag and a byte range: base vtable, captures copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_0000000141649900[];   // 0x0000000141649900
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_1404890E0
{
    void** pVtbl;              // 0x00
    bool bFlag;                // 0x08
    const void* pData;         // 0x10
    unsigned long long nSize;  // 0x18
};

// 0x00000001404890E0
Callable_1404890E0* sub_00000001404890E0(const Callable_1404890E0* pThis, Callable_1404890E0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pVtbl = g_0000000141649900;
    return pWhere;
}
