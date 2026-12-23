// The virtual copy of a callable holding a pointer and a member object: base vtable, flag, member copy, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417BD900[];   // 0x00000001417BD900

unsigned long long* sub_000000014006B8F0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014006B8F0

struct sub_00000001410F5070_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;          // +0x08
    char aMember[0x08];   // +0x10
};

// 0x00000001410F5070
sub_00000001410F5070_Callable* sub_00000001410F5070(const sub_00000001410F5070_Callable* pThis, sub_00000001410F5070_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pValue = pThis->pValue;
    ((void*)sub_000000014006B8F0((unsigned long long*)pWhere->aMember, (const unsigned long long*)pThis->aMember));
    pWhere->pVtbl = g_00000001417BD900;
    return pWhere;
}
