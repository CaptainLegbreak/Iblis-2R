extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416DE220[];   // 0x00000001416DE220
extern void* g_00000001416A31C0[];   // 0x00000001416A31C0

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


struct Bound_140BE5190
{
    Message_00000001410F2100 tObject;        // 0x00
    char unk0x24[0x28 - 0x24];
    void* pTail;                            // 0x28
};
struct Event140BE5190
{
    void** pVTable;                         // 0x00
    Bound_140BE5190 tBound;                 // 0x08
};

__forceinline void CopyBound_140BE5190(Bound_140BE5190* pTo, const Bound_140BE5190* pFrom)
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

// Copies the callable into pWhere: the object starts empty and is copied from the source's, then the tail pointer.
// 0x0000000140BE5190
Event140BE5190* sub_0000000140BE5190(const Event140BE5190* pThis, Event140BE5190* pWhere)
{
    const Bound_140BE5190* pFrom = &pThis->tBound;
    pWhere->pVTable = g_000000014162B7F8;
    CopyBound_140BE5190(&pWhere->tBound, pFrom);
    pWhere->pVTable = g_00000001416A31C0;
    return pWhere;
}
