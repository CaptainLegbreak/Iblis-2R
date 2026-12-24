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
struct ItemLink_1400C0460
{
    Inventory* pInventory;                  // 0x00
    char unk0x08[0x8];
    Unit* pNext;                            // 0x10
};
struct ItemData_1400C0460
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x39];
    unsigned char nPage;                    // 0x55
    char unk0x56[0x4A];
    ItemLink_1400C0460 tLink;               // 0xA0
};
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData_1400C0460* pItemData;          // 0x10
    char unk0x18[0x70];
    void* pStatList;                        // 0x88
    char unk0x90[0x12D];
    unsigned char nItemsTxtVersion;         // 0x1BD
};
struct Inventory
{
    unsigned int dwSignature;               // 0x00
    char unk0x04[0xC];
    Unit* pFirstItem;                       // 0x10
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
struct ItemPacket_1400C0460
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
__forceinline Unit* CreateItemFromPacket(unsigned char nVersion, const ItemPacket_1400C0460* pPacket, const ItemPlace_14032B810* pPlace)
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
__forceinline void GetPlace(unsigned char v, const void* p, unsigned long long n, ItemPlace_14032B810* q) { sub_0000000140279650(v, p, n, 0, q, 0x69); }
__forceinline void GetPlace2(unsigned char v, const ItemPacket_1400C0460* p, unsigned long long n, ItemPlace_14032B810* q) { sub_0000000140279650(v, p->aData, n - 13, 0, q, 0x69); }
__forceinline void GetPlace3(unsigned char v, const ItemPacket_1400C0460* p, ItemPlace_14032B810* q) { const unsigned long long n = p->nPacketSize; sub_0000000140279650(v, p->aData, n - 13, 0, q, 0x69); }
inline ItemLink_1400C0460* ItemLink(Unit* pItem)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tLink;
}
inline Inventory* ITEMS_GetInventory(Unit* pItem)
{
    ItemLink_1400C0460* pLink = ItemLink(pItem);
    return pLink ? pLink->pInventory : nullptr;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    ItemLink_1400C0460* pLink = ItemLink(pItem);
    return pLink ? pLink->pNext : nullptr;
}
inline unsigned int ITEMS_CheckItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
inline ItemData_1400C0460* ITEMS_GetData(Unit* pItem) { if (pItem->nType != 4) return nullptr; return pItem->pItemData; }
inline void ITEMS_SetPage(Unit* pItem, unsigned char nPage)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData) pItem->pItemData->nPage = nPage;
}
inline bool ITEMS_IsInStorage(Unit* pItem)
{
    return pItem->nType == 4 && pItem->pItemData && (pItem->pItemData->nPage == 0 || pItem->pItemData->nPage == 4);
}
inline void ITEMS_SetItemFlag(Unit* pItem, unsigned int dwFlags, int bSet)
{
    if (pItem->nType != 4) return; ItemData_1400C0460* pData = pItem->pItemData; if (!pData) return; if (bSet) pData->dwItemFlags |= dwFlags; else pData->dwItemFlags &= ~dwFlags;
}
static __forceinline Context_140145EC0* GetContext()
{
    if (g_0000000141F40E20)
    {
        Context_140145EC0* (*pfnContextInit)(void* pContextData) = g_0000000141F40E20->pfnContextInit;
        return pfnContextInit(g_000000014198BDE8);
    }
    return &g_000000014198BDF8;
}
inline Unit* INVENTORY_GetFirstItem(Inventory* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline bool ITEMS_IsStoredType7(Unit* pItem)
{
    Record_14025BCE0* pRecord = sub_000000014025BCE0(pItem->nItemsTxtVersion, pItem->nClassId);
    return pRecord && pRecord->wType == 7;
}
__forceinline void ACHIEVEMENTS_CountRunes(int nPlayer, Unit* pItem)
{
    if (!GetContext()->pInterface || !(*(bool*)&g_0000000141EC1682) || !g_0000000141EC1681)
        return;
    if (!pItem || sub_000000014026E6D0(pItem) != 7)
        return;
    Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(sub_0000000140073B10(nPlayer)));
    if (!pInventory)
        return;
    unsigned long long nCount = 0;
    for (Unit* p = INVENTORY_GetFirstItem(pInventory); p; p = INVENTORY_GetNextItem(p))
    {
        if (p->nType != 4)
            break;
        if (ITEMS_IsStoredType7(p) && p->nMode == 0 && ITEMS_IsInStorage(p))
            ++nCount;
    }
    sub_000000014008EE70(nullptr, 0x20, nCount);
}

// Handles the packet that describes an item a player has: makes the item, or changes the one that is there.
// 0x00000001400C0460
void sub_00000001400C0460(const ItemPacket_1400C0460* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    const unsigned char nVersion = GetPlayerVersion();
    ItemPlace_14032B810 tPlace;
    sub_0000000140279650(nVersion, pPacket->aData, nSize - 13, 0, &tPlace, 0x69);
    if (pPacket->nOwnerType != 0)
        return;
    Unit* pOwner = sub_000000014006DD30(pPacket->nOwnerId, 0);
    if (!pOwner)
        return;
    Unit* pItem = sub_000000014006DD30(pPacket->nUnitId, 4);
    const unsigned char nPage = tPlace.nPage;
    if (pItem)
    {
        const unsigned int dwFlags = tPlace.dwFlags;
        if (dwFlags & 1)
        {
            Inventory* pInventory = static_cast<Inventory*>(sub_000000014027D6D0(pOwner));
            if (pInventory && ITEMS_GetInventory(pItem) == pInventory)
            {
                sub_0000000140284D40(pItem);
                if (pOwner->nType == 0)
                    sub_0000000140286B70(static_cast<Inventory*>(sub_000000014027D6D0(pOwner)));
                if (!ITEMS_CheckItemFlag(pItem, 0x100) && pItem->pStatList)
                    sub_0000000140252850(pItem->nItemsTxtVersion, pItem->pStatList);
            }
            sub_000000014006EE70(pPacket->nUnitId, 4);
            pItem = CreateItemFromPacket(nVersion, pPacket, &tPlace);
            if (!pItem)
                return;
        }
        else
        {
            sub_00000001400BED40(pItem, nullptr, tPlace.nX, tPlace.nY, tPlace.nMode, 0);
            ITEMS_SetPage(pItem, nPage);
            ITEMS_SetItemFlag(pItem, 0xFFFFFFFF, 0);
            ITEMS_SetItemFlag(pItem, dwFlags, 1);
        }
    }
    else
        pItem = CreateItemFromPacket(nVersion, pPacket, &tPlace);
    if (nPage == 0xFF)
        return;
    sub_00000001400C0180(tPlace.nX, tPlace.nY, nPage, pOwner, pItem);
    if (sub_0000000140275A00(pItem, pOwner))
        sub_00000001400BE470(pOwner);
    sub_00000001400C5930(pItem);
    unsigned int dwItemId = -1;
    if (pItem)
        dwItemId = pItem->nId;
    if (g_0000000141EDAFEC && g_0000000141EDAFDE == 0 && dwItemId == g_0000000141EDAFE3)
        sub_000000014017DE20();
    ACHIEVEMENTS_CountRunes(g_PlayerIndex, pItem);
}
