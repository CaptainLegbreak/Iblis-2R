struct Store_140F46D30
{
    char aUnknown00[0x30];
    char aItems[0x10];
};

extern Store_140F46D30 g_0000000141FA2680;   // 0x0000000141FA2680

struct Handler_0000000140F48990;

struct HandlerVtbl_0000000140F48990
{
    void* slots[0x50 / 8];
    bool (*Handle)(Handler_0000000140F48990* pThis, const Store_140F46D30& store, void* pArg2, void* pArg1);   // 0x50
};

struct Handler_0000000140F48990
{
    HandlerVtbl_0000000140F48990* pVtbl;    // 0x00
};

struct Owner_0000000140F48990
{
    unsigned char aUnknown00[0x18];
    Handler_0000000140F48990* pHandler;     // 0x18
    Store_140F46D30* pStore;                // 0x20
};

// Passes a copy of the owner's store (or the default store) to its handler.
// 0x0000000140F48990
bool sub_0000000140F48990(Owner_0000000140F48990* pOwner, void* pArg1, void* pArg2)
{
    Handler_0000000140F48990* pHandler = pOwner->pHandler;
    if (!pHandler)
        return false;
    Store_140F46D30 store = pOwner->pStore ? *pOwner->pStore : g_0000000141FA2680;
    return pHandler->pVtbl->Handle(pHandler, store, pArg2, pArg1);
}
