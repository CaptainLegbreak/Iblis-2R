#include "D2Assert.h"

struct D2ActiveRoomStrc;
struct D2UnitStrc;

struct ItemPlace_14032B810
{
    char _unk0x00[0x04];
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    char _unk0x08[0x0C - 0x08];
    unsigned int dwFlags;                   // 0x0C
    unsigned char nStorePage;               // 0x10
    char _unk0x11[0x18 - 0x11];
};

struct D2ItemDataStrc
{
    char _unk0x00[0x55];
    unsigned char nInvPage;                 // 0x55
    char _unk0x56[0xA0 - 0x56];
    char tNode[1];                          // 0xA0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x10 - 0x04];
    D2ItemDataStrc* pItemData;              // 0x10
    char _unk0x18[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};

struct D2InventoryStrc
{
    unsigned int dwSignature;               // 0x00
    char _unk0x04[0x40 - 0x04];
    D2UnitStrc* pCursorItem;                // 0x40
};

struct D2GSPacketSrv9C
{
    char _unk0x00[0x02];
    unsigned char nPacketSize;              // 0x02
    char _unk0x03[0x04 - 0x03];
    int nItemId;                            // 0x04
    unsigned char pBitstream[1];            // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
D2UnitStrc* sub_0000000140073B10(int nPlayer);   // 0x0000000140073B10
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave, ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* sub_000000014027D6D0(D2UnitStrc* pUnit);   // 0x000000014027D6D0
void sub_0000000140284D40(D2UnitStrc* pItem);   // 0x0000000140284D40
void sub_000000014015F290(void* pItem);   // 0x000000014015F290
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
// iblis: differs the original passes the type as an int here
D2UnitStrc* sub_00000001400BDB40(unsigned char nVersion, D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace, unsigned short nX, unsigned short nY);   // 0x00000001400BDB40
void sub_00000001400C5930(D2UnitStrc* pUnit);   // 0x00000001400C5930
D2ActiveRoomStrc* sub_000000014006EF50(int nX, int nY);   // 0x000000014006EF50
void sub_00000001400BED40(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bArg);   // 0x00000001400BED40

// The helpers defined inline have no call here: the link inlined them (bodies after Iblis-Codex).
inline unsigned char CLIENT_GetDataSet()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (!pPlayer)
        {
            return 0;
        }
        return pPlayer->nDataSet;
    }
    return g_0000000141D67CD0;
}

inline D2ItemDataStrc* ITEMS_GetItemData(D2UnitStrc* pItem)
{
    return (pItem && pItem->dwUnitType == 4 && pItem->pItemData) ? pItem->pItemData : nullptr;
}

inline void* ITEMS_GetNode(D2UnitStrc* pItem)
{
    if (pItem && pItem->dwUnitType == 4)
    {
        if (D2ItemDataStrc* pItemData = pItem->pItemData)
        {
            return pItemData->tNode;
        }
        else
        {
            return nullptr;
        }
    }
    return nullptr;
}

inline D2UnitStrc* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
    {
        return nullptr;
    }
    return pInventory->pCursorItem;
}

inline void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage)
{
    if (pItem && pItem->dwUnitType == 4 && pItem->pItemData)
    {
        pItem->pItemData->nInvPage = nPage;
    }
}

inline D2ActiveRoomStrc* CUNIT_FindRoomBySubtile(int nX, int nY)
{
    if (!nX && !nY)
    {
        return nullptr;
    }
    return sub_000000014006EF50(nX, nY);
}

inline void ITEM_PlaceItem(D2UnitStrc* pItem, unsigned short nX, unsigned short nY, int nMode, const unsigned char& nPage)
{
    D2ActiveRoomStrc* pRoom = nullptr;
    if (nX || nY)
    {
        pRoom = sub_000000014006EF50(nX, nY);
    }

    sub_00000001400BED40(pItem, pRoom, nX, nY, nMode, 0);
    ITEMS_SetInvPage(pItem, nPage);
}

// The server's packet for an item that falls to the ground: takes it off the cursor and places it, created anew when needed.
// After Iblis-Codex's ITEM_HandleDropToGround.
// 0x00000001400BFD00
void ITEM_HandleDropToGround(D2GSPacketSrv9C* pPacket)
{ D2GSPacketSrv9C*& l_pPacket = pPacket;
    struct W_nPacketSize_2 { unsigned long long v; }; W_nPacketSize_2 w_nPacketSize; w_nPacketSize.v = l_pPacket->nPacketSize; unsigned long long& nPacketSize = w_nPacketSize.v;
    const unsigned char nDataSet = CLIENT_GetDataSet();
    ItemPlace_14032B810 tItemSave;
    const unsigned char* pBitstream = &pPacket->pBitstream[0];
    sub_0000000140279650(nDataSet, pBitstream, nPacketSize - 8, 0, &tItemSave, 0x69);

    D2UnitStrc* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    D2UnitStrc* pItem = sub_000000014006DD30(l_pPacket->nItemId, 4);
    if (pItem)
    {
        D2InventoryStrc* pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(pPlayer));
        D2UnitStrc* pCursorItem = INVENTORY_GetCursorItem(pInventory);
        if (pCursorItem && pCursorItem == pItem)
        {
            if (ITEMS_GetNode(pCursorItem))
            {
                sub_0000000140284D40(pCursorItem);
            }
            sub_000000014015F290(INVENTORY_GetCursorItem(pInventory));
        }

        if (tItemSave.dwFlags & 1)
        {
            sub_000000014006EE70(l_pPacket->nItemId, 4);
            pItem = sub_00000001400BDB40(nDataSet, l_pPacket, &tItemSave, tItemSave.nX, tItemSave.nY);
        }
    }
    else
    {
        pItem = sub_00000001400BDB40(nDataSet, l_pPacket, &tItemSave, tItemSave.nX, tItemSave.nY);
    }

    D2_ASSERT(pItem);
    sub_00000001400C5930(pItem);
    ITEM_PlaceItem(pItem, tItemSave.nX, tItemSave.nY, 5, tItemSave.nStorePage);
}
