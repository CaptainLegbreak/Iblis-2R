// The virtual copy of a callable capturing a flag, a string and a pointer: base vtable, flag, the string from its
// data and size, the pointer, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164B010[];   // 0x000000014164B010
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_00000001404A1180
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char pad10[0x18];
};

struct Callable_00000001404A1180
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    Text_00000001404A1180 tText;     // 0x10
    void* pContext;          // 0x38
};

// 0x00000001404A1180
Callable_00000001404A1180* sub_00000001404A1180(const Callable_00000001404A1180* pThis, Callable_00000001404A1180* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_000000014164B010;
    return pWhere;
}
