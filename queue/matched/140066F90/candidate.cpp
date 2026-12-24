// The virtual copy of a callable holding a pointer and a member object: base vtable, pointer, member copy, derived vtable.
extern void* g_000000014162BBF0[];   // 0x000000014162BBF0
extern void* g_000000014162BCD0[];   // 0x000000014162BCD0

void Array_14005FBB0(void* pDest, const void* pSource);   // 0x000000014005FBB0

struct sub_0000000140066F90_Callable
{
    void** pVtbl;         // +0x00
    void* pValue;         // +0x08
    char aMember[0x08];   // +0x10
};

// 0x0000000140066F90
sub_0000000140066F90_Callable* sub_0000000140066F90(const sub_0000000140066F90_Callable* pThis, sub_0000000140066F90_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162BBF0;
    pWhere->pValue = pThis->pValue;
    Array_14005FBB0(pWhere->aMember, pThis->aMember);
    pWhere->pVtbl = g_000000014162BCD0;
    return pWhere;
}
