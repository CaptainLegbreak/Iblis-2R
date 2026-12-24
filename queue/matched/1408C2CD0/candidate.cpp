extern int g_0000000141C48F60;   // 0x0000000141C48F60

struct Item_1408BE1C0
{
    char pad0x00[0x18];
    char tKey[1];                           // 0x18
};

struct Index_1408BE1C0
{
    char pad0x00[0x08];
};

struct Set_1408C2CD0
{
    char pad0x00[0x98];
};

struct Store_1408C2CD0
{
    char pad0x00[0x1F8];
    Set_1408C2CD0 tSet;                          // 0x1F8
    Index_1408BE1C0 tIndex;                 // 0x290
};

struct IListener_1408BE1C0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnKey(void* pKey);         // 0x10
};

struct Owner_1408C2CD0
{
    char pad0x00[0x08];
    IListener_1408BE1C0* pListener;         // 0x08
    char pad0x10[0x10];
    Store_1408C2CD0* pStore;                     // 0x20
};

void sub_00000001408CC4C0(Set_1408C2CD0* pSet, void* pArg, Item_1408BE1C0* pItem, Index_1408BE1C0* pIndex);   // 0x00000001408CC4C0
bool sub_00000001408CC320(Set_1408C2CD0* pSet, void* pArg, Item_1408BE1C0* pItem);   // 0x00000001408CC320
void sub_00000001408CFDE0(Index_1408BE1C0* pIndex, int* pId, void* pKey);   // 0x00000001408CFDE0

inline int FindId(Index_1408BE1C0* pIndex, void* pKey)
{
    int nId;
    sub_00000001408CFDE0(pIndex, &nId, pKey);
    return nId;
}

// 0x00000001408C2CD0
void sub_00000001408C2CD0(Owner_1408C2CD0* pThis, Item_1408BE1C0** ppItem, void* pArg, bool bDirect)
{
    Store_1408C2CD0* pStore = pThis->pStore;
    if (bDirect)
    {
        sub_00000001408CC4C0(&pStore->tSet, pArg, *ppItem, &pStore->tIndex);
        return;
    }

    if (!sub_00000001408CC320(&pStore->tSet, pArg, *ppItem))
        return;

    if (FindId(&pStore->tIndex, (*ppItem)->tKey) == g_0000000141C48F60)
        return;

    pThis->pListener->OnKey((*ppItem)->tKey);
}
