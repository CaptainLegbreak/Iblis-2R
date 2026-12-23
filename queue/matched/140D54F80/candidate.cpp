// The virtual copy of a callable whose capture holds a flag, a text copied through its own constructor, and a value.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179F9A0[];   // 0x000000014179F9A0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_0000000140D54F80
{
    const char* pData;
    unsigned long long nSize;
    char unk0x10[0x18];
};

struct Callable_0000000140D54F80
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;   // 0x08
    Text_0000000140D54F80 tText;   // 0x10
    void* pValue;   // 0x38
};

// 0x0000000140D54F80
Callable_0000000140D54F80* sub_0000000140D54F80(const Callable_0000000140D54F80* pThis, Callable_0000000140D54F80* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDA0((String_140035890*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_000000014179F9A0;
    return pWhere;
}
