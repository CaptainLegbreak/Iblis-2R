// The virtual copy of a callable whose capture holds a flag, a value and a text copied through its own constructor.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179EE70[];   // 0x000000014179EE70

struct Text_0000000140D49F00
{
    const char* pData;
    unsigned long long nSize;
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Callable_0000000140D49F00
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;
    void* pValue;
    Text_0000000140D49F00 tText;
};

// 0x0000000140D49F00
Callable_0000000140D49F00* sub_0000000140D49F00(const Callable_0000000140D49F00* pThis, Callable_0000000140D49F00* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pValue = pThis->pValue;
    sub_000000014005CDA0((String_140035890*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pVtbl = g_000000014179EE70;
    return pWhere;
}
