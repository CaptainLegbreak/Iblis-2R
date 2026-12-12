// The virtual copy of a callable holding a pointer and a member object: base vtable, pointer, member copy, derived vtable.
extern void* g_0000000141717A20[];   // 0x0000000141717A20
extern void* g_0000000141717B00[];   // 0x0000000141717B00

void sub_0000000140064AB0(void* pDest, const void* pSource);   // 0x0000000140064AB0

struct sub_000000014006C990_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;         // +0x08
    char aMember[0x08];   // +0x10
};

// 0x000000014006C990
sub_000000014006C990_Callable* sub_000000014006C990(const sub_000000014006C990_Callable* pThis, sub_000000014006C990_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717A20;
    pWhere->pValue = pThis->pValue;
    sub_0000000140064AB0(pWhere->aMember, pThis->aMember);
    pWhere->pVtbl = g_0000000141717B00;
    return pWhere;
}
