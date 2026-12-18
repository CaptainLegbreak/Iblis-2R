// 0x00000001401C3A90  ITEM_HandleEquipItem
// Based on Iblis-Codex's ITEM_HandleEquipItem (1.14d 0x004C2E90, Source/D2Client/UNIT/Item.cpp): the server equips
// an item on a unit. D2R reads the item through the data set of the local player, creates the unit first
// (0x140098D80) and reads the item into it separately (redirected by D2RLoader), and logs a failed socket insert.
// The item creation is Codex's ITEM_CreateOwnedItem, inlined (see the parked 0x1401C4DB0 for the same shape).
#include "D2Assert.h"

struct D2InventoryStrc;
struct D2ActiveRoomStrc;
struct D2UnitStrc;

#pragma pack(push, 1)
struct D2GSPacketSrv9D
{
    unsigned char nHeader;                           // +0x00
    unsigned char nAction;                           // +0x01
    unsigned char nPacketSize;                       // +0x02
    unsigned char nComponent;                        // +0x03
    int nItemId;                                     // +0x04
    unsigned char nUnitType;                         // +0x08
    int nUnitId;                                     // +0x09
    unsigned char pBitstream[244];                   // +0x0D
};
#pragma pack(pop)

struct D2ItemSaveStrc
{
    int nClassId;                                    // +0x00
    unsigned short nX;                               // +0x04
    unsigned short nY;                               // +0x06
    unsigned char bMode;                             // +0x08
    unsigned char nPad09;                            // +0x09
    unsigned short nPad0A;                           // +0x0A
    unsigned int dwFlags;                            // +0x0C
    unsigned char nStorePage;                        // +0x10
    unsigned char nBodyloc;                          // +0x11
    unsigned short nPad12;                           // +0x12
    int nItemFileIndex;                              // +0x14
};

struct D2ClientGlobalsStrc
{
    char _unk0x000[0x9CF];
    unsigned char nDataFlag;                         // +0x9CF
};

D2ClientGlobalsStrc* sub_0000000140076010_GetClientGlobals();   // 0x0000000140076010
int sub_000000014008B2D0();   // 0x000000014008B2D0
D2UnitStrc* sub_0000000140098D80(unsigned char nDataSet, int nItemId, int nClassId, int a4, int a5, int nUnitType, int nQuality);   // 0x0000000140098D80
D2UnitStrc* sub_000000014009A480(int nPlayerId);   // 0x000000014009A480
D2UnitStrc* sub_000000014009A5D0_FindUnit(int nUnitId, int nUnitType);   // 0x000000014009A5D0
void CUNIT_RemoveClientSideUnit(int nUnitId, int nUnitType);   // 0x000000014009B290
void sub_000000014010F450(int nUnitId);   // 0x000000014010F450
void sub_000000014014F550(D2UnitStrc* pItem);   // 0x000000014014F550
void GFX_ClearGfxBytes(D2UnitStrc* pUnit, unsigned char nComponent);   // 0x0000000140152140
void sub_0000000140152300(D2UnitStrc* pUnit, unsigned char nValue);   // 0x0000000140152300
void GFX_RefreshUnitGfx(D2UnitStrc* pUnit, int nArg);   // 0x0000000140153110
void sub_00000001401C2670(D2UnitStrc* pItem, unsigned char nBodyLoc);   // 0x00000001401C2670
void sub_00000001401C35E0(D2UnitStrc* pItem, D2ActiveRoomStrc* pRoom, int nX, int nY, int nMode, int bInit);   // 0x00000001401C35E0
void ITEM_ClearUninterruptableState(D2UnitStrc* hItem);   // 0x00000001401C6A40
void ITEM_RemoveBodyItem(D2UnitStrc* pUnit, D2UnitStrc* pItem);   // 0x00000001401C7DE0
int sub_00000001401C7FE0(D2InventoryStrc* pInventory, D2UnitStrc* pItem, unsigned char nBodyLoc);   // 0x00000001401C7FE0
void ITEM_ApplyItemStats(D2UnitStrc* pItem, D2UnitStrc* pUnit, int nUnused, int bForce);   // 0x00000001401C8510
void sub_00000001401C8750(D2UnitStrc* pUnit);   // 0x00000001401C8750
void sub_00000001401C9610(D2UnitStrc* pUnit);   // 0x00000001401C9610
unsigned char UNITS_GetDataSet(const D2UnitStrc* pUnit);   // 0x000000014034A0E0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A330
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
int UNITS_GetUnitType(D2UnitStrc* pUnit);   // 0x000000014034B9D0
void sub_000000014036D730(D2UnitStrc* pItem, unsigned char nBodyLoc);   // 0x000000014036D730
void ITEMS_SetInvPage(D2UnitStrc* pItem, unsigned char nPage);   // 0x000000014036DE20
void* sub_0000000140374FF0(unsigned char nDataSet, unsigned char* pBitstream, unsigned long long nSize, int nVersion, D2ItemSaveStrc* pItemSave);   // 0x0000000140374FF0
// iblis: differs ITEMS_GetCompactItemDataFromBitstream (data set, bitstream, size, version, out record); its verified definition is typed with five void* arguments
int sub_00000001403758F0(unsigned int dwFlags, int nFlag);   // 0x00000001403758F0
int sub_00000001403856E0(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nPage);   // 0x00000001403856E0
D2UnitStrc* INVENTORY_GetCursorItem(const D2InventoryStrc* pInventory);   // 0x0000000140388A70
void sub_0000000140389990(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140389990
void sub_0000000140389B60(D2InventoryStrc* pInventory, D2UnitStrc* pItem);   // 0x0000000140389B60
void LOGMANAGER_WriteLogLine(const char* szLine);   // 0x0000000140A21B90
// Call redirected by D2RLoader to D2RCore; original callee unknown.
void sub_0000000143E2B6A6_Unknown(D2UnitStrc* pItem, const unsigned char* pBitstream, unsigned long long nSize, int a4, void* a5, int nVersion, int* pFailed);

static __forceinline D2UnitStrc* CUNIT_GetLocalPlayer()
{
    return sub_000000014009A480(sub_000000014008B2D0());
}

static __forceinline D2UnitStrc* ITEM_CreateOwnedItem(unsigned char nDataSet, D2GSPacketSrv9D* pPacket, D2ItemSaveStrc* pItemSave)
{
    const unsigned char nPacketSize = pPacket->nPacketSize;
    D2UnitStrc* pItem = sub_0000000140098D80(nDataSet, pPacket->nItemId, pItemSave->nClassId, 0, 0, 4, pItemSave->bMode);
    int nFail;
    sub_0000000143E2B6A6_Unknown(pItem, pPacket->pBitstream, nPacketSize - 0x0D, 0, nullptr, 0x69, &nFail);
    if (nFail)
    {
        CUNIT_RemoveClientSideUnit(pPacket->nItemId, 4);
        return nullptr;
    }

    return pItem;
}

// 0x00000001401C3A90
void ITEM_HandleEquipItem(D2GSPacketSrv9D* pPacket)
{
    D2ItemSaveStrc tItemSave;
    const unsigned char nPacketSize = pPacket->nPacketSize;
    const unsigned char nDataSet = CUNIT_GetLocalPlayer() ? UNITS_GetDataSet(CUNIT_GetLocalPlayer()) : sub_0000000140076010_GetClientGlobals()->nDataFlag;
    sub_0000000140374FF0(nDataSet, pPacket->pBitstream, nPacketSize - 0x0D, 0, &tItemSave);

    D2UnitStrc* pPlayer = CUNIT_GetLocalPlayer();
    if (!pPlayer)
    {
        return;
    }

    D2UnitStrc* pUnit = sub_000000014009A5D0_FindUnit(pPacket->nUnitId, pPacket->nUnitType);
    if (!pUnit)
    {
        return;
    }

    D2UnitStrc* pItem = sub_000000014009A5D0_FindUnit(pPacket->nItemId, 4);
    if (pItem)
    {
        if (sub_00000001403758F0(tItemSave.dwFlags, 1))
        {
            ITEM_RemoveBodyItem(pUnit, pItem);
            pItem = ITEM_CreateOwnedItem(nDataSet, pPacket, &tItemSave);
        }
        else
        {
            const unsigned char nStorePage = tItemSave.nStorePage;
            sub_00000001401C35E0(pItem, nullptr, 0, 0, tItemSave.bMode, 0);
            ITEMS_SetInvPage(pItem, nStorePage);
        }
    }
    else
    {
        pItem = ITEM_CreateOwnedItem(nDataSet, pPacket, &tItemSave);
    }

    if (pItem)
    {
        sub_000000014036D730(pItem, tItemSave.nBodyloc);
    }

#line 1515 "D2Client\\src\\Unit\\Item.cpp"
    D2InventoryStrc* pInventory = UNITS_GetInventory(pUnit, __FILE__, __LINE__);
    if (!pInventory)
    {
        return;
    }

    int nPage = 3;
    if (tItemSave.nBodyloc == 0x0B || tItemSave.nBodyloc == 0x0C)
    {
        nPage = 4;
    }

    if (!sub_00000001403856E0(pInventory, pItem, nPage))
    {
        LOGMANAGER_WriteLogLine("[INVENTORY ERROR] Trying to add a nullptr item!\n");
        return;
    }

    if (!sub_00000001401C7FE0(pInventory, pItem, tItemSave.nBodyloc))
    {
        return;
    }

    if (tItemSave.nBodyloc == 4 || tItemSave.nBodyloc == 5)
    {
        sub_00000001401C8750(pUnit);
    }

    if (nPage == 3)
    {
        sub_0000000140389B60(pInventory, pItem);
    }

    sub_0000000140152300(pUnit, 0);
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
        break;

    default:
        return;
    }

    const unsigned char nComponent = pPacket->nComponent;
    if (nComponent == 0 || nComponent == 1)
    {
        GFX_ClearGfxBytes(pUnit, nComponent);
    }

    GFX_RefreshUnitGfx(pUnit, 0);
    if (pUnit == pPlayer)
    {
        sub_00000001401C2670(pItem, tItemSave.nBodyloc);
        if (!sub_00000001403758F0(tItemSave.dwFlags, 8))
        {
            sub_0000000140389990(pInventory, nullptr);
            sub_000000014014F550(INVENTORY_GetCursorItem(pInventory));
        }
    }

    if (tItemSave.nBodyloc < 0x0B)
    {
        ITEM_ApplyItemStats(pItem, pUnit, 0, 0);
    }

    sub_00000001401C9610(pUnit);
    sub_00000001401C9610(pUnit);
    ITEM_ClearUninterruptableState(pItem);
#line 1583 "D2Client\\src\\Unit\\Item.cpp"
    sub_000000014010F450(UNITS_GetUnitId(pItem, __FILE__, __LINE__));
}
