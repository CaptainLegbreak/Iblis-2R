// The virtual copy of a callable whose captures are a pointer, a string and a second pointer: base vtable, captures
// copied, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001417126B8[];   // 0x00000001417126B8
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_1412E8380
{
    void** pVtbl;                           // 0x00
    void* pOwner;                           // 0x08
    const void* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
    char pad20[0x18];
    void* pTarget;                          // 0x38
};

// 0x00000001412E8380
Callable_1412E8380* sub_00000001412E8380(const Callable_1412E8380* pThis, Callable_1412E8380* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pOwner = pThis->pOwner;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pTarget = pThis->pTarget;
    pWhere->pVtbl = g_00000001417126B8;
    return pWhere;
}
