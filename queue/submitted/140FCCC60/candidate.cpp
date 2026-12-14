struct Store_140FCB000
{
    char aUnknown00[0x30];
    char aItems[0x10];
};

extern Store_140FCB000 g_0000000142091C90;   // 0x0000000142091C90

struct Handler_0000000140FCCC60;

struct HandlerVtbl_0000000140FCCC60
{
    void* slots[0x50 / 8];
    bool (*Handle)(Handler_0000000140FCCC60* pThis, const Store_140FCB000& store, void* pArg2, void* pArg1);   // 0x50
};

struct Handler_0000000140FCCC60
{
    HandlerVtbl_0000000140FCCC60* pVtbl;    // 0x00
};

struct Owner_0000000140FCCC60
{
    unsigned char aUnknown00[0x18];
    Handler_0000000140FCCC60* pHandler;     // 0x18
    Store_140FCB000* pStore;                // 0x20
};

// Passes a copy of the owner's store (or the default store) to its handler.
// 0x0000000140FCCC60
bool sub_0000000140FCCC60(Owner_0000000140FCCC60* pOwner, void* pArg1, void* pArg2)
{
    Handler_0000000140FCCC60* pHandler = pOwner->pHandler;
    if (!pHandler)
        return false;
    Store_140FCB000 store = pOwner->pStore ? *pOwner->pStore : g_0000000142091C90;
    return pHandler->pVtbl->Handle(pHandler, store, pArg2, pArg1);
}
