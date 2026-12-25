// The virtual copy of a callable whose capture holds a flag, a text copied through its own constructor, and a value.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B23E0[];   // 0x00000001416B23E0

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_0000000140CD0D20
{
    const char* pData;
    unsigned long long nSize;
    char unk0x10[0x18];
};

struct Callable_0000000140CD0D20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    bool bFlag;   // 0x08
    Text_0000000140CD0D20 tText;   // 0x10
    void* pValue;   // 0x38
};

// 0x0000000140CD0D20
Callable_0000000140CD0D20* sub_0000000140CD0D20(const Callable_0000000140CD0D20* pThis, Callable_0000000140CD0D20* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    sub_000000014005CDB0((String_1400357E0*)&pWhere->tText, (const char*)pThis->tText.pData, pThis->tText.nSize);
    pWhere->pValue = pThis->pValue;
    pWhere->pVtbl = g_00000001416B23E0;
    return pWhere;
}
