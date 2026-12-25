// The virtual copy of a callable capturing a flag, a string and a pointer: base vtable, flag, the string from its
// data and size, the pointer, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014164A2C0[];   // 0x000000014164A2C0
struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_0000000140493490
{
    const char* pData;              // 0x00
    unsigned long long nSize;       // 0x08
    unsigned char pad10[0x18];
};

struct Callable_0000000140493490
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;              // 0x08
    Text_0000000140493490 tText;     // 0x10
    void* pContext;          // 0x38
};

// 0x0000000140493490
Callable_0000000140493490* sub_0000000140493490(const Callable_0000000140493490* pThis, Callable_0000000140493490* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pContext = pThis->pContext;
    pWhere->pVtbl = g_000000014164A2C0;
    return pWhere;
}
