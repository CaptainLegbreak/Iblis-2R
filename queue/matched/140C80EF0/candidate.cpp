// The virtual copy of a callable holding a flag and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_0000000141792A08[];   // 0x0000000141792A08

unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct sub_0000000140C80EF0_Callable
{
    void** pVtbl;         // +0x00
    bool bFlag;           // +0x08
    char unk0x09[0x07];   // +0x09
    char aMember[0x08];   // +0x10
};

// 0x0000000140C80EF0
sub_0000000140C80EF0_Callable* sub_0000000140C80EF0(const sub_0000000140C80EF0_Callable* pThis, sub_0000000140C80EF0_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->bFlag = pThis->bFlag;
    ((void*)sub_000000014006B8F0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember));
    pWhere->pVtbl = g_0000000141792A08;
    return pWhere;
}
