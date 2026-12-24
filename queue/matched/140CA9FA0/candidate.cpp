extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416AFE38[];   // 0x00000001416AFE38
void String_000000014005D040(void* pTo, const void* pFrom);   // 0x000000014005D040

struct sub_0000000140CA9FA0_Callable
{
    void** volatile pVtbl;
    bool bFlag;                             // 0x08
    void* pValue;                           // 0x10
    alignas(8) char tObject[8];             // 0x18
};

// 0x0000000140CA9FA0
sub_0000000140CA9FA0_Callable* sub_0000000140CA9FA0(const sub_0000000140CA9FA0_Callable* pThis, sub_0000000140CA9FA0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    pWhere->pValue = pThis->pValue;
    String_000000014005D040(&pWhere->tObject, &pThis->tObject);
    pWhere->pVtbl = g_00000001416AFE38;
    return pWhere;
}
