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

struct Set_1409344A0
{
    char pad0x00[0x98];
};

struct Store_1409344A0
{
    char pad0x00[0x2A0];
    Set_1409344A0 tSet;                          // 0x2A0
    Index_14092FA30 tIndex;                 // 0x338
};

struct IListener_14092FA30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnKey(void* pKey);         // 0x10
};

struct Owner_1409344A0
{
    char pad0x00[0x08];
    IListener_14092FA30* pListener;         // 0x08
    char pad0x10[0x10];
    Store_1409344A0* pStore;                     // 0x20
};

void sub_000000014093D8B0(Set_1409344A0* pSet, void* pArg, Item_14092FA30* pItem, Index_14092FA30* pIndex);   // 0x000000014093D8B0
bool sub_000000014093D650(Set_1409344A0* pSet, void* pArg, Item_14092FA30* pItem);   // 0x000000014093D650
void sub_0000000140941650(Index_14092FA30* pIndex, int* pId, void* pKey);   // 0x0000000140941650

inline int FindId(Index_14092FA30* pIndex, void* pKey)
{
    int nId;
    sub_0000000140941650(pIndex, &nId, pKey);
    return nId;
}

// 0x00000001409344A0
void sub_00000001409344A0(Owner_1409344A0* pThis, Item_14092FA30** ppItem, void* pArg, bool bDirect)
{
    Store_1409344A0* pStore = pThis->pStore;
    if (bDirect)
    {
        sub_000000014093D8B0(&pStore->tSet, pArg, *ppItem, &pStore->tIndex);
        return;
    }

    if (!sub_000000014093D650(&pStore->tSet, pArg, *ppItem))
        return;

    if (FindId(&pStore->tIndex, (*ppItem)->tKey) == g_0000000141D38140)
        return;

    pThis->pListener->OnKey((*ppItem)->tKey);
}
