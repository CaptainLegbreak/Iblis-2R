extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416D2300[];   // 0x00000001416D2300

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


struct Bound_141095CF0
{
    Message_00000001410F2100 tObject;        // 0x00
    char unk0x24[0x30 - 0x24];
    void* pTail;                            // 0x30
};
struct Callable_141095CF0
{
    void** pVtbl;                           // 0x00
    void* pContext;                         // 0x08
    Bound_141095CF0 tBound;                 // 0x10
};

__forceinline void CopyBound_141095CF0(Bound_141095CF0* pTo, const Bound_141095CF0* pFrom)
{
    Message_00000001410F2100* pObject = &pTo->tObject;
    pObject->pVtbl = g_00000001416DE220;
    pObject->pFirst = 0;
    pObject->pSecond = 0;
    pObject->pThird = 0;
    pObject->nCount = 0;
    pObject->MergeFrom(*(const Message_00000001410F2100*)(&pFrom->tObject));
    pTo->pTail = pFrom->pTail;
}

// Copies the callable into pWhere: the context, then the bound object (starting empty) and tail pointer.
// 0x0000000141095CF0
Callable_141095CF0* sub_0000000141095CF0(const Callable_141095CF0* pThis, Callable_141095CF0* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->pContext = pThis->pContext;
    CopyBound_141095CF0(&pWhere->tBound, &pThis->tBound);
    pWhere->pVtbl = g_00000001416D2300;
    return pWhere;
}
