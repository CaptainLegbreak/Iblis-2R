// The virtual copy of a callable whose capture is one object and one pointer: the object starts empty and is then
// copied from the source's, then the pointer is copied.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416A3B38[];   // 0x00000001416A3B38

#pragma pack(push, 4)
struct Message_00000001410F2100
{
    void MergeFrom(const Message_00000001410F2100& from);   // 0x00000001410F2100
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr store
    void* pFirst;   // 0x08
    int nCount;   // 0x10
    void* pSecond;   // 0x14
    void* pThird;   // 0x1C
};
#pragma pack(pop)


struct Bound_0000000140BF0A20
{
    Message_00000001410F2100 tObject;   // 0x00
    void* pExtra;   // 0x28

    void CopyFrom(const Bound_0000000140BF0A20& other)
    {
        tObject.pVtbl = g_00000001416DE220;
        tObject.pFirst = 0;
        tObject.pSecond = 0;
        tObject.pThird = 0;
        tObject.nCount = 0;
        (&tObject)->MergeFrom(*(const Message_00000001410F2100*)(&other.tObject));
        pExtra = other.pExtra;
    }
};

struct Callable_0000000140BF0A20
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Bound_0000000140BF0A20 tBound;   // 0x08
};

// 0x0000000140BF0A20
Callable_0000000140BF0A20* sub_0000000140BF0A20(const Callable_0000000140BF0A20* pThis, Callable_0000000140BF0A20* pWhere)
{
    const Bound_0000000140BF0A20* pFrom = &pThis->tBound;
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->tBound.CopyFrom(*pFrom);
    pWhere->pVtbl = g_00000001416A3B38;
    return pWhere;
}
