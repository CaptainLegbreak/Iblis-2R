// The virtual copy of a callable whose captures are a pointer, a string and a second pointer: base vtable, captures
// copied, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417FF7B8[];   // 0x00000001417FF7B8
struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_141376FF0
{
    void** pVtbl;                           // 0x00
    void* pOwner;                           // 0x08
    const void* pData;                      // 0x10
    unsigned long long nSize;               // 0x18
    char pad20[0x18];
    void* pTarget;                          // 0x38
};

// 0x0000000141376FF0
Callable_141376FF0* sub_0000000141376FF0(const Callable_141376FF0* pThis, Callable_141376FF0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pOwner = pThis->pOwner;
    sub_000000014005CDA0((String_140035890*)&pWhere->pData, (const char*)pThis->pData, pThis->nSize);
    pWhere->pTarget = pThis->pTarget;
    pWhere->pVtbl = g_00000001417FF7B8;
    return pWhere;
}
