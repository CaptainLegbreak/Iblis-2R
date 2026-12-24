// The virtual copy of a callable holding a pointer and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416D0490[];   // 0x00000001416D0490

unsigned long long* sub_00000001400660D0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x00000001400660D0

struct sub_0000000141070BF0_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;          // +0x08
    char aMember[0x08];   // +0x10
};

// 0x0000000141070BF0
sub_0000000141070BF0_Callable* sub_0000000141070BF0(const sub_0000000141070BF0_Callable* pThis, sub_0000000141070BF0_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pValue = pThis->pValue;
    ((void*)sub_00000001400660D0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember));
    pWhere->pVtbl = g_00000001416D0490;
    return pWhere;
}
