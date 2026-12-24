// The virtual copy of a callable holding a flag and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416B08E8[];   // 0x00000001416B08E8

void String_000000014005D040(void* pDest, const void* pSource);   // 0x000000014005D040

struct sub_0000000140CB41F0_Callable
{
    void** pVtbl;         // +0x00
    bool bFlag;           // +0x08
    char unk0x09[0x07];   // +0x09
    char aMember[0x08];   // +0x10
};

// 0x0000000140CB41F0
sub_0000000140CB41F0_Callable* sub_0000000140CB41F0(const sub_0000000140CB41F0_Callable* pThis, sub_0000000140CB41F0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D040(pWhere->aMember, pThis->aMember);
    pWhere->pVtbl = g_00000001416B08E8;
    return pWhere;
}
