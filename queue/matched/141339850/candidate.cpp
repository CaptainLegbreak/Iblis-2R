struct String_140035890;
// Constructs a callable from its moved-in lambda: base vtable, captures (the second one moved), the string capture
// assigned from its bytes, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417F8E88[];   // 0x00000001417F8E88
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_141339850
{
    const void* pData;         // 0x00
    unsigned long long nSize;  // 0x08
    char pad10[0x18];
};

struct Lambda_141339850
{
    void* pFirst;              // 0x00
    void* pOwned;              // 0x08
    String_141339850 tText;    // 0x10
    void* pLast;               // 0x38
};

struct Callable_141339850
{
    void** pVtbl;              // 0x00
    void* pFirst;              // 0x08
    void* pOwned;              // 0x10
    String_141339850 tText;    // 0x18
    void* pLast;               // 0x40
};

// 0x0000000141339850
Callable_141339850* sub_0000000141339850(Callable_141339850* pWhere, Lambda_141339850* pLambda)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pLambda->pFirst;
    pWhere->pOwned = pLambda->pOwned;
    pLambda->pOwned = nullptr;
    const String_141339850& tText = pLambda->tText;
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(&pWhere->tText), reinterpret_cast<const char*>(tText.pData), tText.nSize);
    pWhere->pLast = pLambda->pLast;
    pWhere->pVtbl = g_00000001417F8E88;
    return pWhere;
}
