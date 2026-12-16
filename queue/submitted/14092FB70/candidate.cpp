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

struct Set_14092FB70
{
    char pad0x00[0x98];
};

struct Store_14092FB70
{
    char pad0x00[0x150];
    Set_14092FB70 tSet;                          // 0x150
    Index_14092FA30 tIndex;                 // 0x1E8
};

struct IListener_14092FA30
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnKey(void* pKey);         // 0x10
};

struct Owner_14092FB70
{
    char pad0x00[0x08];
    IListener_14092FA30* pListener;         // 0x08
    char pad0x10[0x10];
    Store_14092FB70* pStore;                     // 0x20
};

void sub_000000014093E080(Set_14092FB70* pSet, void* pArg, Item_14092FA30* pItem, Index_14092FA30* pIndex);   // 0x000000014093E080
bool sub_000000014093DF00(Set_14092FB70* pSet, void* pArg, Item_14092FA30* pItem);   // 0x000000014093DF00
void sub_0000000140941650(Index_14092FA30* pIndex, int* pId, void* pKey);   // 0x0000000140941650

inline int FindId(Index_14092FA30* pIndex, void* pKey)
{
    int nId;
    sub_0000000140941650(pIndex, &nId, pKey);
    return nId;
}

// 0x000000014092FB70
void sub_000000014092FB70(Owner_14092FB70* pThis, Item_14092FA30** ppItem, void* pArg, bool bDirect)
{
    Store_14092FB70* pStore = pThis->pStore;
    if (bDirect)
    {
        sub_000000014093E080(&pStore->tSet, pArg, *ppItem, &pStore->tIndex);
        return;
    }

    if (!sub_000000014093DF00(&pStore->tSet, pArg, *ppItem))
        return;

    if (FindId(&pStore->tIndex, (*ppItem)->tKey) == g_0000000141D38140)
        return;

    pThis->pListener->OnKey((*ppItem)->tKey);
}
