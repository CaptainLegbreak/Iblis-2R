// 0x0000000140C6DD60  the virtual move of a three-field callable: base vtable, fields copied with the owned one moved out, derived vtable

extern void* g_0000000141717548[];   // 0x0000000141717548
extern void* g_00000001417912A0[];   // 0x00000001417912A0

struct sub_0000000140C6DD60_Callable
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

// 0x0000000140C6DD60
sub_0000000140C6DD60_Callable* sub_0000000140C6DD60(sub_0000000140C6DD60_Callable* pThis, sub_0000000140C6DD60_Callable* pWhere)
{
    pWhere->pVtbl = g_0000000141717548;
    pWhere->owner.MoveFrom(pThis->owner);
    pWhere->pCapture3 = pThis->pCapture3;

    pWhere->pVtbl = g_00000001417912A0;
    return pWhere;
}
