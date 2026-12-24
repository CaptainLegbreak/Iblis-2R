// The virtual copy of a callable whose capture holds a flag, a value and a text copied through its own constructor.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AFE38[];   // 0x00000001416AFE38

struct Text_0000000140CA9FF0
{
    const char* pData;
    unsigned long long nSize;
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Callable_0000000140CA9FF0
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;
    void* pValue;
    Text_0000000140CA9FF0 tText;
};

// 0x0000000140CA9FF0
Callable_0000000140CA9FF0* sub_0000000140CA9FF0(const Callable_0000000140CA9FF0* pThis, Callable_0000000140CA9FF0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pValue = pThis->pValue;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pVtbl = g_00000001416AFE38;
    return pWhere;
}
