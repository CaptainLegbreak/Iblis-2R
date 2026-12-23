// The virtual copy of a callable holding one counted member: base vtable, member preset to 1 then copied, derived vtable.
extern char g_0000000141717B20[];   // 0x0000000141717B20
extern void* g_00000001417597A0[];   // 0x00000001417597A0

void sub_0000000140853640(void* pDest, const void* pSource);   // 0x0000000140853640

struct sub_0000000140854290_Callable
{
    void** pVtbl;               // +0x00
    unsigned long long nMember; // +0x08
};

// 0x0000000140854290
sub_0000000140854290_Callable* sub_0000000140854290(const sub_0000000140854290_Callable* pThis, sub_0000000140854290_Callable* pWhere)
{
    pWhere->pVtbl = (void**)g_0000000141717B20;
    unsigned long long* pMember = &pWhere->nMember;
    *pMember = 1;
    sub_0000000140853640(pMember, &pThis->nMember);
    pWhere->pVtbl = g_00000001417597A0;
    return pWhere;
}
