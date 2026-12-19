extern int g_0000000141D38140;   // 0x0000000141D38140

struct Item_14092FA30
{
    char pad0x00[0x18];
    char tKey[1];                           // 0x18
};

struct Index_14092FA30
{
    char pad0x00[0x08];
};

struct Set_140934540
{
    char pad0x00[0x98];
};

struct Store_140934540
{
    char pad0x00[0x1F8];
    Set_140934540 tSet;                          // 0x1F8
    Index_14092FA30 tIndex;                 // 0x290
};

struct IListener_14092FA30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnKey(void* pKey);         // 0x10
};

struct Owner_140934540
{
    char pad0x00[0x08];
    IListener_14092FA30* pListener;         // 0x08
    char pad0x10[0x10];
    Store_140934540* pStore;                     // 0x20
};

void sub_000000014093DD30(Set_140934540* pSet, void* pArg, Item_14092FA30* pItem, Index_14092FA30* pIndex);   // 0x000000014093DD30
bool sub_000000014093DB90(Set_140934540* pSet, void* pArg, Item_14092FA30* pItem);   // 0x000000014093DB90
void sub_0000000140941650(Index_14092FA30* pIndex, int* pId, void* pKey);   // 0x0000000140941650

inline int FindId(Index_14092FA30* pIndex, void* pKey)
{
    int nId;
    sub_0000000140941650(pIndex, &nId, pKey);
    return nId;
}

// 0x0000000140934540
void sub_0000000140934540(Owner_140934540* pThis, Item_14092FA30** ppItem, void* pArg, bool bDirect)
{
    Store_140934540* pStore = pThis->pStore;
    if (bDirect)
    {
        sub_000000014093DD30(&pStore->tSet, pArg, *ppItem, &pStore->tIndex);
        return;
    }

    if (!sub_000000014093DB90(&pStore->tSet, pArg, *ppItem))
        return;

    if (FindId(&pStore->tIndex, (*ppItem)->tKey) == g_0000000141D38140)
        return;

    pThis->pListener->OnKey((*ppItem)->tKey);
}
