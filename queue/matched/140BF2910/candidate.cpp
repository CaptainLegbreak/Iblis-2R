// 0x0000000140BF2910  the virtual move of a three-field callable: base vtable, fields copied with the owned one moved out, derived vtable

extern void* g_000000014162B7F8[];   // 0x000000014162B7F8
extern void* g_00000001416A3CF8[];   // 0x00000001416A3CF8

struct sub_0000000140BF2910_Callable
{
    void** pVtbl;
    struct Owner
    {
        void* pData;
        void* pOwned;
        void MoveFrom(Owner& other) { pData = other.pData; pOwned = other.pOwned; other.pOwned = nullptr; }
    } owner;
    void* pCapture3;
};

// 0x0000000140BF2910
sub_0000000140BF2910_Callable* sub_0000000140BF2910(sub_0000000140BF2910_Callable* pThis, sub_0000000140BF2910_Callable* pWhere)
{
    pWhere->pVtbl = g_000000014162B7F8;
    pWhere->owner.MoveFrom(pThis->owner);
    pWhere->pCapture3 = pThis->pCapture3;

    pWhere->pVtbl = g_00000001416A3CF8;
    return pWhere;
}
