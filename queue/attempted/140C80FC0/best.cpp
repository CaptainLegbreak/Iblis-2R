// The virtual copy of a callable: base vtable, the first capture copied, the second copied by its own constructor, derived vtable.
extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417929D8[];   // 0x00000001417929D8
void sub_000000014006B8F0(void* pTo, const void* pFrom);   // 0x000000014006B8F0

struct CopyCallable_140C80FC0
{
    void** pVtbl;
    void* pFirst;
    char second[8];
};

// 0x0000000140C80FC0
CopyCallable_140C80FC0* sub_0000000140C80FC0(const CopyCallable_140C80FC0* pThis, CopyCallable_140C80FC0* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->pFirst = pThis->pFirst;
    sub_000000014006B8F0(pWhere->second, pThis->second);
    pWhere->pVtbl = g_00000001417929D8;
    return pWhere;
}
