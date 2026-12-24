#include "D2Assert.h"
#include <emmintrin.h>

struct Unit;
struct Inventory;
struct Unit_1400C5930;

struct Record_14025BCE0
{
    char unk0x00[0x12E];
    short wType;                            // 0x12E
    char unk0x130[0x90];
};
struct ItemLink_ITM
{
    Inventory* pInventory;                  // 0x00
    char unk0x08[0x8];
    Unit* pNext;                            // 0x10
};
struct ItemData_ITM
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x38];
    unsigned char nBodyLoc;                 // 0x54
    unsigned char nPage;                    // 0x55
    char unk0x56[0x4A];
    ItemLink_ITM tLink;               // 0xA0
};
struct DynamicPath_ITM
{
    unsigned short nOffsetX;                // 0x00
    unsigned short nPosX;                   // 0x02
};
struct Path_ITM
{
    union
    {
        DynamicPath_ITM tDynamic;           // 0x00
        struct { char unk0x00[0x10]; int nPosX; } tStatic;   // 0x00
    };
};
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData_ITM* pItemData;          // 0x10
    char unk0x18[0x20];
    Path_ITM* pPath;                        // 0x38
    char unk0x40[0x48];
    void* pStatList;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
    char unk0x18[0x28];
    Unit* pCursorItem;                      // 0x40
};

// Which item to make, and where.
struct ItemPlace_14032B810
{
    int nClassId;                           // 0x00
    unsigned short nX;                      // 0x04
    unsigned short nY;                      // 0x06
    unsigned char nMode;                    // 0x08
    unsigned char aUnk09[3];
    unsigned int dwFlags;                   // 0x0C
    unsigned char nPage;                    // 0x10
    unsigned char nBodyLoc;                 // 0x11
    unsigned char aUnk12[2];
    int nSocketed;                          // 0x14
};

// The packet that describes an item somebody has: its size, the two units' ids and the packed item.
#pragma pack(push, 1)
struct ItemPacket_ITM
{
    unsigned char nPacketId;                // 0x00
    unsigned char nAction;                  // 0x01
    unsigned char nPacketSize;              // 0x02
    unsigned char nUnk03;                   // 0x03
    int nUnitId;                            // 0x04
    unsigned char nOwnerType;               // 0x08
    int nOwnerId;                           // 0x09
    unsigned char aData[1];                 // 0x0D
};
#pragma pack(pop)

struct Context_140145EC0
{
    void* pInterface;                       // 0x00
};
struct Client_1400FFA10
{
    char unk0x00[0x80];
    Context_140145EC0* (*pfnContextInit)(void* pContextData);   // 0x80
};

extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern unsigned char g_0000000141D67CD0;   // 0x0000000141D67CD0
extern Client_1400FFA10* g_0000000141F40E20;   // 0x0000000141F40E20
extern char g_000000014198BDE8[];   // 0x000000014198BDE8
extern Context_140145EC0 g_000000014198BDF8;   // 0x000000014198BDF8
extern bool g_0000000141EC1681;   // 0x0000000141EC1681
extern unsigned char g_0000000141EC1682;   // 0x0000000141EC1682
extern int g_0000000141EDAFEC;   // 0x0000000141EDAFEC
extern unsigned char g_0000000141EDAFDE;   // 0x0000000141EDAFDE
#pragma pack(push, 1)
extern unsigned int g_0000000141EDAFE3;   // 0x0000000141EDAFE3
#pragma pack(pop)

Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_0000000140279650(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_14032B810* pPlace, int nVersion);   // 0x0000000140279650
unsigned long long sub_0000000140279890(Unit* pItem, const void* pData, unsigned long long nSize, int bSave,
                                        int nVersion, int* pError);   // 0x0000000140279890
Unit* sub_000000014006DD30(int nUnitId, int nUnitType);   // 0x000000014006DD30
void* sub_000000014027D6D0(Unit* pUnit);   // 0x000000014027D6D0
void sub_0000000140284D40(Unit* pItem);   // 0x0000000140284D40
Unit* sub_0000000140286B70(Inventory* pInventory);   // 0x0000000140286B70
void sub_0000000140252850(unsigned char nVersion, void* pStatList);   // 0x0000000140252850
void sub_000000014006EE70(unsigned int dwUnitId, int nUnitType);   // 0x000000014006EE70
Unit* sub_000000014027DC70(unsigned char nVersion, int nType);   // 0x000000014027DC70
Unit* sub_000000014006F640(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, bool bFlag);   // 0x000000014006F640
void sub_00000001400BED40(Unit* pItem, void* pRoom, int nX, int nY, int nMode, int bNew);   // 0x00000001400BED40
void sub_00000001400C0180(int nX, int nY, unsigned char nPage, Unit* pOwner, Unit* pItem);   // 0x00000001400C0180
int sub_0000000140275A00(Unit* pItem, Unit* pUnit);   // 0x0000000140275A00
void sub_00000001400BE470(Unit* pUnit);   // 0x00000001400BE470
void sub_00000001400C5930(Unit* pUnit);   // 0x00000001400C5930
void sub_000000014017DE20();   // 0x000000014017DE20
int sub_000000014026E6D0(Unit* pItem);   // 0x000000014026E6D0
Record_14025BCE0* sub_000000014025BCE0(unsigned char nVersion, unsigned int nIndex);   // 0x000000014025BCE0
void sub_000000014008EE70(void* pUnused, unsigned char nAchievement, unsigned long long nCount);   // 0x000000014008EE70

inline unsigned char GetPlayerVersion()
{
    if (sub_0000000140073B10(g_PlayerIndex))
    {
        Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
        if (!pPlayer)
            return 0;
        return pPlayer->nItemsTxtVersion;
    }
    return g_0000000141D67CD0;
}
__forceinline Unit* CreateItem(unsigned char nVersion, int nId, const ItemPlace_14032B810* pPlace)
{
    void* pUnit = sub_000000014027DC70(nVersion, 4);
    if (!pUnit)
        return nullptr;
    return sub_000000014006F640(pUnit, nId, pPlace->nClassId, 0, 0, 4, pPlace->nMode, false);
}
extern int g_00000001419D4168;   // 0x00000001419D4168
void sub_000000014006EEE0(int nUnitId, int nUnitType);   // 0x000000014006EEE0
inline void NextLocalUnitId() { if (++g_00000001419D4168 == -1) g_00000001419D4168 = 0; }
inline Unit* CreateLocalItem(int nClassId, int nMode)
{
    NextLocalUnitId();
    Unit* pUnit = sub_000000014027DC70(g_0000000141D67CD0, 4);
    if (!pUnit)
        return nullptr;
    pUnit->nMode |= 0x600000;
    return sub_000000014006F640(pUnit, g_00000001419D4168, nClassId, 0, 0, 4, nMode, false);
}
inline bool Decode(Unit* pItem, const unsigned char* pData, unsigned long long nSize)
{
    int nError;
    sub_0000000140279890(pItem, pData, nSize, 0, 0x69, &nError);
    return nError == 0;
}
// 0x00000001400BDC60's body.
__forceinline Unit* CreateItemFromPacket(unsigned char nVersion, const ItemPacket_ITM* pPacket, const ItemPlace_14032B810* pPlace)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    Unit* pItem = CreateItem(nVersion, pPacket->nUnitId, pPlace);
    if (!Decode(pItem, pPacket->aData, nSize))
    {
        sub_000000014006EE70(pPacket->nUnitId, 4);
        return nullptr;
    }
    return pItem;
}
inline ItemLink_ITM* ItemLink(Unit* pItem)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tLink;
}
inline Inventory* ITEMS_GetInventory(Unit* pItem)
{
    ItemLink_ITM* pLink = ItemLink(pItem);
    return pLink ? pLink->pInventory : nullptr;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    ItemLink_ITM* pLink = ItemLink(pItem);
    return pLink ? pLink->pNext : nullptr;
}
inline unsigned int ITEMS_CheckItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
inline ItemData_ITM* ITEMS_GetData(Unit* pItem) { if (pItem->nType != 4) return nullptr; return pItem->pItemData; }
inline void ITEMS_SetPage(Unit* pItem, unsigned char nPage)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData) pItem->pItemData->nPage = nPage;
}

struct GridInfo;
extern const GridInfo g_GridInfo;   // 0x0000000141995918
struct Grid_ITM
{
    char unk0x00[0x18];
    Unit** ppItems;                         // 0x18
};
Grid_ITM* sub_0000000140285100(Inventory* pInventory, unsigned long long nIndex, const GridInfo* pInfo);   // 0x0000000140285100
void sub_00000001400BD550(Unit* pUnit);   // 0x00000001400BD550
void sub_0000000140288930(Inventory* pInventory, Unit* pItem);   // 0x0000000140288930
void sub_00000001400E2B10(Unit* pUnit, unsigned char nComponent);   // 0x00000001400E2B10
int sub_0000000140288A60(Unit* pUnit, Inventory* pInventory, unsigned char bUnused);   // 0x0000000140288A60
int sub_00000001402D4920(Unit* pUnit, Unit* pItem, int bEquip, int bForce);   // 0x00000001402D4920
Unit* sub_00000001400BDC60(unsigned char nVersion, const ItemPacket_ITM* pPacket, const ItemPlace_14032B810* pPlace, void* pUnused4, void* pUnused5, int nUnused6, int bLocal);   // 0x00000001400BDC60
void sub_0000000140286E80(Inventory* pInventory, Unit* pItem);   // 0x0000000140286E80
void sub_000000014015F290(void* pItem);   // 0x000000014015F290

enum { BODYLOC_RHAND = 4, BODYLOC_LHAND = 5, BODYLOC_COUNT = 13 };

inline bool BodyLocOk(int n) { return n >= 0 && n < BODYLOC_COUNT; }
inline Unit* INVENTORY_GetItemFromBodyLoc(Inventory* pInventory, unsigned char nBodyLoc)
{
    if (pInventory->dwSignature == 0x1020304 && BodyLocOk(nBodyLoc))
    {
        Grid_ITM* pGrid = sub_0000000140285100(pInventory, 0, &g_GridInfo);
        if (pGrid)
            return pGrid->ppItems[nBodyLoc];
    }
    return nullptr;
}
inline void GFX_RequeuePlayerMode(Unit* pUnit, unsigned char nBodyLoc)
{
    if (nBodyLoc == BODYLOC_RHAND || nBodyLoc == BODYLOC_LHAND)
        sub_00000001400BD550(pUnit);
}
inline void INVENTORY_GetSecondWieldingWeapon(Unit* pUnit, Inventory* pInventory, Unit** ppItem, unsigned char nBodyLoc)
{
    if (pInventory->dwSignature != 0x1020304 || *ppItem || !BodyLocOk(nBodyLoc))
        return;
    Grid_ITM* pGrid = sub_0000000140285100(pInventory, 0, &g_GridInfo);
    if (!pGrid)
        return;
    const int bTwoHanded = sub_0000000140288A60(pUnit, pInventory, true) == 2;
    if (nBodyLoc == BODYLOC_RHAND)
    {
        if (bTwoHanded)
            *ppItem = pGrid->ppItems[BODYLOC_LHAND];
    }
    else if (nBodyLoc == BODYLOC_LHAND)
    {
        if (bTwoHanded)
            *ppItem = pGrid->ppItems[BODYLOC_RHAND];
    }
}
inline Unit* INVENTORY_RemoveItemFromInventory(Inventory* pInventory, Unit* pItem)
{
    if (!pItem)
        return nullptr;
    ItemLink_ITM* pLink = ItemLink(pItem);
    if (!pLink || pLink->pInventory != pInventory)
        return nullptr;
    sub_0000000140284D40(pItem);
    return pItem;
}
inline void STATLIST_ExpireUnitStatlist(Unit* pOwner, Unit* pUnit)
{
    if (pUnit->pStatList)
        sub_0000000140252850(pUnit->nItemsTxtVersion, pUnit->pStatList);
}
inline void ITEM_PlaceItem(Unit* pItem, void* pRoom, int nX, int nY, int nMode, int bNew, unsigned char nPage)
{
    sub_00000001400BED40(pItem, pRoom, nX, nY, nMode, bNew);
    if (pItem->nType == 4 && pItem->pItemData)
        pItem->pItemData->nPage = nPage;
}
inline void ITEMS_SetBodyLocation(Unit* pItem, unsigned char nBodyLoc)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        pItem->pItemData->nBodyLoc = nBodyLoc;
}
inline Unit* INVENTORY_GetCursorItem(Inventory* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}

// Takes an item off a player's body: out of the inventory and its body slot, and with the new flags into the hand.
// 0x00000001400C1EF0
void sub_00000001400C1EF0(const ItemPacket_ITM* pPacket, const ItemPlace_14032B810* pItemSave)
{
    Unit* pUnit = sub_000000014006DD30(pPacket->nOwnerId, pPacket->nOwnerType);
    if (!pUnit)
        return;
    D2_ASSERT(pUnit->nType == 0);
    Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(pUnit));
    D2_ASSERT(pInventory);
    const unsigned char nVersion = pUnit->nItemsTxtVersion;
    const unsigned char nLoc = pItemSave->nBodyLoc;
    Unit* pItem = INVENTORY_GetItemFromBodyLoc(pInventory, nLoc);
    GFX_RequeuePlayerMode(pUnit, pItemSave->nBodyLoc);
    sub_0000000140288930(pInventory, pItem);
    sub_00000001400E2B10(pUnit, pPacket->nUnk03);
    INVENTORY_GetSecondWieldingWeapon(pUnit, pInventory, &pItem, pItemSave->nBodyLoc);
    Unit* pRemoved = INVENTORY_RemoveItemFromInventory(pInventory, pItem);
    D2_ASSERT(pRemoved);
    D2_ASSERT(pRemoved == pItem);
    if (pUnit->nType == 0)
        sub_0000000140286B70(static_cast<Inventory*>(sub_000000014027D6D0(pUnit)));
    if (!ITEMS_CheckItemFlag(pRemoved, 0x100))
        STATLIST_ExpireUnitStatlist(pUnit, pRemoved);
    sub_00000001402D4920(pUnit, pRemoved, 1, 1);
    const unsigned int dwFlags = pItemSave->dwFlags;
    if (!(dwFlags & 0x20))
    {
    if (dwFlags & 1)
    {
        sub_000000014006EE70(pPacket->nUnitId, 4);
        if (pUnit == sub_0000000140073B10(g_PlayerIndex))
        {
            pItem = sub_00000001400BDC60(nVersion, pPacket, pItemSave, nullptr, nullptr, 0, 0);
            D2_ASSERT(pItem);
        }
    }
    else
        ITEM_PlaceItem(pItem, nullptr, 0, 0, pItemSave->nMode, 0, pItemSave->nPage);
    if (pUnit == sub_0000000140073B10(g_PlayerIndex))
    {
        ITEMS_SetBodyLocation(pItem, 0);
        sub_0000000140286E80(pInventory, pItem);
        sub_000000014015F290(INVENTORY_GetCursorItem(pInventory));
        sub_00000001400C5930(pItem);
    }
    }
    else
        sub_000000014006EE70(pPacket->nUnitId, 4);
}
