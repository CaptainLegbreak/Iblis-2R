struct String_1400357E0;
// Constructs a callable from its moved-in lambda: base vtable, captures (the second one moved), the string capture
// assigned from its bytes, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170B880[];   // 0x000000014170B880
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1412B2DA0
{
    const void* pData;         // 0x00
    unsigned long long nSize;  // 0x08
    char pad10[0x18];
};

struct Lambda_1412B2DA0
{
    void* pFirst;              // 0x00
    void* pOwned;              // 0x08
    String_1412B2DA0 tText;    // 0x10
    void* pLast;               // 0x38
};

struct Callable_1412B2DA0
{
    void** pVtbl;              // 0x00
    void* pFirst;              // 0x08
    void* pOwned;              // 0x10
    String_1412B2DA0 tText;    // 0x18
    void* pLast;               // 0x40
};

// 0x00000001412B2DA0
Callable_1412B2DA0* sub_00000001412B2DA0(Callable_1412B2DA0* pWhere, Lambda_1412B2DA0* pLambda)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pFirst = pLambda->pFirst;
    pWhere->pOwned = pLambda->pOwned;
    pLambda->pOwned = nullptr;
    const String_1412B2DA0& tText = pLambda->tText;
    sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(&pWhere->tText), reinterpret_cast<const char*>(tText.pData), tText.nSize);
    pWhere->pLast = pLambda->pLast;
    pWhere->pVtbl = g_000000014170B880;
    return pWhere;
}
