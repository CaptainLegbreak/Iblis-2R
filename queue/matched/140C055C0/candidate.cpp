// The virtual copy of a callable holding a flag and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A5088[];   // 0x00000001416A5088

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct sub_0000000140C055C0_Callable
{
    void** pVtbl;         // +0x00
    bool bFlag;           // +0x08
    char unk0x09[0x07];   // +0x09
    char aMember[0x08];   // +0x10
};

// 0x0000000140C055C0
sub_0000000140C055C0_Callable* sub_0000000140C055C0(const sub_0000000140C055C0_Callable* pThis, sub_0000000140C055C0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->bFlag = pThis->bFlag;
    ((void*)sub_00000001400660D0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember));
    pWhere->pVtbl = g_00000001416A5088;
    return pWhere;
}
