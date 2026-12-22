// The virtual copy of a callable holding a flag and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_000000014179DEA0[];   // 0x000000014179DEA0

void String_000000014005D060(void* pDest, const void* pSource);   // 0x000000014005D060

struct sub_0000000140D37600_Callable
{
    void** pVtbl;         // +0x00
    bool bFlag;           // +0x08
    char unk0x09[0x07];   // +0x09
    char aMember[0x08];   // +0x10
};

// 0x0000000140D37600
sub_0000000140D37600_Callable* sub_0000000140D37600(const sub_0000000140D37600_Callable* pThis, sub_0000000140D37600_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    String_000000014005D060(pWhere->aMember, pThis->aMember);
    pWhere->pVtbl = g_000000014179DEA0;
    return pWhere;
}
