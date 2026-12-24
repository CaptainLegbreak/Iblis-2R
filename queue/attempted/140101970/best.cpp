#include "D2Assert.h"
#include <cstring>

struct ItemPlace_14032B810
{
    char _unk0x00[0x04];
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    unsigned char nMode;                    // 0x08
    char _unk0x09[0x10 - 0x09];
    unsigned char nPage;                    // 0x10
    char _unk0x11[0x18 - 0x11];
};
struct D2ItemDataStrc
{
    char _unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    int mode;                             // 0x00C
    D2ItemDataStrc* pItemData;              // 0x010
    char _unk0x018[0x1BD - 0x18];
    unsigned char nDataSet;                 // 0x1BD
};
struct D2GSPacketSrv9C
{
    unsigned char nPacketId;                // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nPacketSize;              // 0x02
    unsigned char nItemType;                // 0x03
    int nItemId;                            // 0x04
    unsigned char aData[0xF4];              // 0x08
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
D2UnitStrc* sub_0000000140073B10(int nId);   // 0x0000000140073B10
D2UnitStrc* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave, ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
D2UnitStrc* sub_00000001400BDB40(unsigned char nVersion, D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace, unsigned short nX, unsigned short nY);   // 0x00000001400BDB40
void sub_00000001400C5930(D2UnitStrc* pUnit);   // 0x00000001400C5930
// iblis: differs the same object, seen through the types this unit names
int sub_0000000140075CF0(D2UnitStrc* pUnit, int nMode);   // 0x0000000140075CF0
void sub_00000001400BEBE0(D2UnitStrc* pItem);   // 0x00000001400BEBE0
void sub_00000001400BFB20(D2GSPacketSrv9C* pPacket);   // 0x00000001400BFB20
void sub_00000001400BFD00(D2GSPacketSrv9C* pPacket);   // 0x00000001400BFD00
void sub_00000001400BFEF0(D2GSPacketSrv9C* pPacket);   // 0x00000001400BFEF0
void sub_00000001400C25D0(const D2GSPacketSrv9C* pPacket);   // 0x00000001400C25D0
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400C2BF0(D2GSPacketSrv9C* pPacket);   // 0x00000001400C2BF0
void sub_00000001400C2F10(D2GSPacketSrv9C* pPacket);   // 0x00000001400C2F10
void sub_00000001400C3330(D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace);   // 0x00000001400C3330
// iblis: differs the same object, seen through the types this unit names
void sub_00000001400C3190(D2GSPacketSrv9C* pPacket, ItemPlace_14032B810* pPlace);   // 0x00000001400C3190
void sub_00000001400C4320(D2GSPacketSrv9C* pPacket);   // 0x00000001400C4320
void sub_00000001400C2730(D2GSPacketSrv9C* pPacket);   // 0x00000001400C2730

inline unsigned char UNITS_GetDataSet(D2UnitStrc* pUnit)
{
    return !pUnit ? 0 : pUnit->nDataSet;
}
// The item tables' version: the player's, or the game's while there is no player.
inline unsigned char GetTableVersion()
{
    return sub_0000000140073B10(g_PlayerIndex) ? UNITS_GetDataSet(sub_0000000140073B10(g_PlayerIndex)) : g_0000000141D67CD0;
}
inline unsigned int ITEMS_CheckItemFlag(D2UnitStrc* pItem, unsigned int dwFlag)
{
    if (pItem->dwUnitType == 4 && pItem->pItemData)
        return pItem->pItemData->dwItemFlags & dwFlag;
    return 0;
}

inline void ITEM_HandleAddToGround(D2GSPacketSrv9C* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize - 8;
    const unsigned char nVersion = GetTableVersion();
    ItemPlace_14032B810 tPlace;
    sub_0000000140279650(nVersion, pPacket->aData, nSize, 0, &tPlace, 0x69);
    D2UnitStrc* pItem = sub_00000001400BDB40(nVersion, pPacket, &tPlace, tPlace.nX, tPlace.nY);
    D2_ASSERT(pItem);
    sub_00000001400C5930(pItem);
    if (pItem->mode == 3 && ITEMS_CheckItemFlag(pItem, 0x2000))
    {
        sub_0000000140075CF0(pItem, 5);
        sub_00000001400BEBE0(pItem);
    }
}

inline void ITEM_HandleRemoveFromBelt(D2GSPacketSrv9C* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize - 8;
    ItemPlace_14032B810 tPlace;
    sub_0000000140279650(GetTableVersion(), pPacket->aData, nSize, 0, &tPlace, 0x69);
    D2UnitStrc* pItem = sub_000000014006DD30(pPacket->nItemId, 4);
    if (!pItem)
        return;
    if (pItem->mode == 2)
        sub_00000001400C3330(pPacket, &tPlace);
    else if (pItem->mode == 4)
        sub_00000001400C3190(pPacket, &tPlace);
}

// Hands an item packet of the world to the handler of its action (Iblis-Codex SCMD_HandleItemActionWorld).
// 0x0000000140101970
void SCMD_HandleItemActionWorld(const D2GSPacketSrv9C* pPacket)
{
    D2GSPacketSrv9C tPacket;
    memset(&tPacket, 0, sizeof(tPacket));
    const unsigned long long nSize = pPacket->nPacketSize;
    if (nSize - 8 > sizeof(tPacket.aData))
        return;
    memcpy(&tPacket, pPacket, nSize);

    switch (tPacket.nAction)
    {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 16:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        D2_ASSERT(false);
    case 0:
        ITEM_HandleAddToGround(&tPacket);
        break;
    case 1:
        sub_00000001400BFB20(&tPacket);
        break;
    case 2:
        sub_00000001400BFD00(&tPacket);
        break;
    case 3:
        sub_00000001400BFEF0(&tPacket);
        break;
    case 10:
        sub_00000001400C25D0(&tPacket);
        break;
    case 13:
        sub_00000001400C2BF0(&tPacket);
        break;
    case 14:
        sub_00000001400C2F10(&tPacket);
        break;
    case 15:
        ITEM_HandleRemoveFromBelt(&tPacket);
        break;
    case 17:
        sub_00000001400C4320(&tPacket);
        break;
    case 11:
    case 12:
        sub_00000001400C2730(&tPacket);
        break;
    }
}
