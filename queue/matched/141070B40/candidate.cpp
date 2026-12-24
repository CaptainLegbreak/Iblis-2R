// The virtual copy of a callable whose capture is one object: the object starts empty and is then copied from the source's.
extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D0360[];   // 0x00000001416D0360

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


struct Callable_0000000141070B40
{
    void** volatile pVtbl;   // volatile stands in for the compiler-written vptr: it keeps both stores in place
    Message_00000001410F2100 tObject;   // 0x08
};

// 0x0000000141070B40
Callable_0000000141070B40* sub_0000000141070B40(const Callable_0000000141070B40* pThis, Callable_0000000141070B40* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    Message_00000001410F2100* pObject = &pWhere->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pThis->tObject));
    pWhere->pVtbl = g_00000001416D0360;
    return pWhere;
}
