// 0x00000001412A0C80  the virtual move of a three-field callable: base vtable, fields copied with the owned one moved out, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_000000014170A030[];   // 0x000000014170A030

struct sub_00000001412A0C80_Callable
{
    void** pVtbl;
    struct Owner
    {
        void* pData;
        void* pOwned;
        void MoveFrom(Owner& other) { pData = other.pData; pOwned = other.pOwned; other.pData = nullptr; other.pOwned = nullptr; }
    } owner;
    void* pCapture3;
};

// 0x00000001412A0C80
sub_00000001412A0C80_Callable* sub_00000001412A0C80(sub_00000001412A0C80_Callable* pThis, sub_00000001412A0C80_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->owner.MoveFrom(pThis->owner);
    pWhere->pCapture3 = pThis->pCapture3;

    pWhere->pVtbl = g_000000014170A030;
    return pWhere;
}
