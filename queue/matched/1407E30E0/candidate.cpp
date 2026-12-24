// The virtual copy of a callable holding one counted member: base vtable, member preset to 1 then copied, derived vtable.
extern const void* const g_000000014162BCF0[];   // 0x000000014162BCF0
extern void* g_000000014166C648[];   // 0x000000014166C648

unsigned long long* sub_00000001407E2490(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001407E2490

struct sub_00000001407E30E0_Callable
{
    void** pVtbl;               // +0x00
    unsigned long long nMember; // +0x08
};

// 0x00000001407E30E0
sub_00000001407E30E0_Callable* sub_00000001407E30E0(const sub_00000001407E30E0_Callable* pThis, sub_00000001407E30E0_Callable* pWhere)
{
    pWhere->pVtbl = (void**)((char*)g_000000014162BCF0);
    unsigned long long* pMember = &pWhere->nMember;
    *pMember = 1;
    sub_00000001407E2490((unsigned long long*)pMember, (const unsigned long long*)&pThis->nMember);
    pWhere->pVtbl = g_000000014166C648;
    return pWhere;
}
