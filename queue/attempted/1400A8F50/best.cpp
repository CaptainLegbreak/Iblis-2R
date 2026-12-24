#include <emmintrin.h>

struct Unit;
struct Inventory;
struct Unit_1400AE410;

struct Record_140214DE0
{
    char unk0x00[0x12E];
    short wType;                            // 0x12E
    char unk0x130[0x90];
};
struct ItemLink_1400A8F50
{
    Inventory* pInventory;                  // 0x00
    char unk0x08[0x8];
    Unit* pNext;                            // 0x10
};
struct ItemData_1400A8F50
{
    char unk0x00[0x18];
    unsigned int dwItemFlags;               // 0x18
    char unk0x1C[0x39];
    unsigned char nPage;                    // 0x55
    char unk0x56[0x4A];
    ItemLink_1400A8F50 tLink;               // 0xA0
};
struct Unit
{
    int nType;                              // 0x00
    int nClassId;                           // 0x04
    int nId;                                // 0x08
    int nMode;                              // 0x0C
    ItemData_1400A8F50* pItemData;          // 0x10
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
struct ItemPlace_1402E24B0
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
struct ItemPacket_1400A8F50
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

struct Context_1401203D0
{
    void* pInterface;                       // 0x00
};
struct Client_1400E3830
{
    char unk0x00[0x80];
    Context_1401203D0* (*pfnContextInit)(void* pContextData);   // 0x80
};

extern int g_PlayerIndex;   // 0x0000000141DD2314
extern unsigned char g_0000000141C78ABF;   // 0x0000000141C78ABF
extern Client_1400E3830* g_0000000141E51BB0;   // 0x0000000141E51BB0
extern char g_000000014189CDE8[];   // 0x000000014189CDE8
extern Context_1401203D0 g_000000014189CDF8;   // 0x000000014189CDF8
extern bool g_0000000141DD23A9;   // 0x0000000141DD23A9
extern unsigned char g_0000000141DD23AA;   // 0x0000000141DD23AA
extern int g_0000000141DEBD7C;   // 0x0000000141DEBD7C
extern unsigned char g_0000000141DEBD6E;   // 0x0000000141DEBD6E
#pragma pack(push, 1)
extern unsigned int g_0000000141DEBD73;   // 0x0000000141DEBD73
#pragma pack(pop)

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
int sub_00000001402328B0(unsigned char nTableVersion, const void* pData, unsigned long long nSize, int bSave,
                         ItemPlace_1402E24B0* pPlace, int nVersion);   // 0x00000001402328B0
unsigned long long sub_0000000140232AF0(Unit* pItem, const void* pData, unsigned long long nSize, int bSave,
                                        int nVersion, int* pError);   // 0x0000000140232AF0
Unit* sub_0000000140067470(int nUnitId, int nUnitType);   // 0x0000000140067470
void* sub_0000000140236970(Unit* pUnit);   // 0x0000000140236970
void sub_000000014023DD50(Unit* pItem);   // 0x000000014023DD50
Unit* sub_000000014023FBB0(Inventory* pInventory);   // 0x000000014023FBB0
void sub_000000014020D2B0(unsigned char nVersion, void* pStatList);   // 0x000000014020D2B0
void sub_0000000140067700(unsigned int dwUnitId, int nUnitType);   // 0x0000000140067700
Unit* sub_0000000140236D60(unsigned char nVersion, int nType);   // 0x0000000140236D60
Unit* sub_0000000140067E60(void* pUnit, int nId, int nClassId, int nX, int nY, int nType, int nMode, bool bFlag);   // 0x0000000140067E60
void sub_00000001400A7B50(Unit* pItem, void* pRoom, int nX, int nY, int nMode, int bNew);   // 0x00000001400A7B50
void sub_00000001400A8C80(int nX, int nY, unsigned char nPage, Unit* pOwner, Unit* pItem);   // 0x00000001400A8C80
int sub_000000014022ED30(Unit* pItem, Unit* pUnit);   // 0x000000014022ED30
void sub_00000001400A7280(Unit* pUnit);   // 0x00000001400A7280
void sub_00000001400AE410(Unit* pUnit);   // 0x00000001400AE410
void sub_000000014014BC90();   // 0x000000014014BC90
int sub_0000000140227820(Unit* pItem);   // 0x0000000140227820
Record_140214DE0* sub_0000000140214DE0(unsigned char nVersion, unsigned int nIndex);   // 0x0000000140214DE0
void sub_000000014007F3F0(void* pUnused, unsigned char nAchievement, unsigned long long nCount);   // 0x000000014007F3F0

inline unsigned char GetPlayerVersion()
{
    if (sub_000000014006B290(g_PlayerIndex))
    {
        Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
        if (!pPlayer)
            return 0;
        return pPlayer->nItemsTxtVersion;
    }
    return g_0000000141C78ABF;
}
__forceinline Unit* CreateItem(unsigned char nVersion, int nId, const ItemPlace_1402E24B0* pPlace)
{
    void* pUnit = sub_0000000140236D60(nVersion, 4);
    if (!pUnit)
        return nullptr;
    return sub_0000000140067E60(pUnit, nId, pPlace->nClassId, 0, 0, 4, pPlace->nMode, false);
}
extern int g_00000001418E5188;   // 0x00000001418E5188
void sub_0000000140067750(int nUnitId, int nUnitType);   // 0x0000000140067750
inline void NextLocalUnitId() { if (++g_00000001418E5188 == -1) g_00000001418E5188 = 0; }
inline Unit* CreateLocalItem(int nClassId, int nMode)
{
    NextLocalUnitId();
    Unit* pUnit = sub_0000000140236D60(g_0000000141C78ABF, 4);
    if (!pUnit)
        return nullptr;
    pUnit->nMode |= 0x600000;
    return sub_0000000140067E60(pUnit, g_00000001418E5188, nClassId, 0, 0, 4, nMode, false);
}
inline bool Decode(Unit* pItem, const unsigned char* pData, unsigned long long nSize)
{
    int nError;
    sub_0000000140232AF0(pItem, pData, nSize, 0, 0x69, &nError);
    return nError == 0;
}
// 0x00000001400A6CF0's body.
__forceinline Unit* CreateItemFromPacket(unsigned char nVersion, const ItemPacket_1400A8F50* pPacket, const ItemPlace_1402E24B0* pPlace)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    Unit* pItem = CreateItem(nVersion, pPacket->nUnitId, pPlace);
    if (!Decode(pItem, pPacket->aData, nSize))
    {
        sub_0000000140067700(pPacket->nUnitId, 4);
        return nullptr;
    }
    return pItem;
}
__forceinline void GetPlace(unsigned char v, const void* p, unsigned long long n, ItemPlace_1402E24B0* q) { sub_00000001402328B0(v, p, n, 0, q, 0x69); }
__forceinline void GetPlace2(unsigned char v, const ItemPacket_1400A8F50* p, unsigned long long n, ItemPlace_1402E24B0* q) { sub_00000001402328B0(v, p->aData, n - 13, 0, q, 0x69); }
__forceinline void GetPlace3(unsigned char v, const ItemPacket_1400A8F50* p, ItemPlace_1402E24B0* q) { const unsigned long long n = p->nPacketSize; sub_00000001402328B0(v, p->aData, n - 13, 0, q, 0x69); }
inline ItemLink_1400A8F50* ItemLink(Unit* pItem)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return nullptr;
    return &pItem->pItemData->tLink;
}
inline Inventory* ITEMS_GetInventory(Unit* pItem)
{
    ItemLink_1400A8F50* pLink = ItemLink(pItem);
    return pLink ? pLink->pInventory : nullptr;
}
inline Unit* INVENTORY_GetNextItem(Unit* pItem)
{
    ItemLink_1400A8F50* pLink = ItemLink(pItem);
    return pLink ? pLink->pNext : nullptr;
}
inline unsigned int ITEMS_CheckItemFlag(Unit* pItem, unsigned int nFlag)
{
    if (pItem->nType != 4 || !pItem->pItemData)
        return 0;
    return pItem->pItemData->dwItemFlags & nFlag;
}
inline ItemData_1400A8F50* ITEMS_GetData(Unit* pItem) { if (pItem->nType != 4) return nullptr; return pItem->pItemData; }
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
    if (pItem->nType != 4) return; ItemData_1400A8F50* pData = pItem->pItemData; if (!pData) return; if (bSet) pData->dwItemFlags |= dwFlags; else pData->dwItemFlags &= ~dwFlags;
}
static __forceinline Context_1401203D0* GetContext()
{
    if (g_0000000141E51BB0)
    {
        Context_1401203D0* (*pfnContextInit)(void* pContextData) = g_0000000141E51BB0->pfnContextInit;
        return pfnContextInit(g_000000014189CDE8);
    }
    return &g_000000014189CDF8;
}
inline Unit* INVENTORY_GetFirstItem(Inventory* pInventory)
{
    if (pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pFirstItem;
}
inline bool ITEMS_IsStoredType7(Unit* pItem)
{
    Record_140214DE0* pRecord = sub_0000000140214DE0(pItem->nItemsTxtVersion, pItem->nClassId);
    return pRecord && pRecord->wType == 7;
}
__forceinline void ACHIEVEMENTS_CountRunes(int nPlayer, Unit* pItem)
{
    if (!GetContext()->pInterface || !(*(bool*)&g_0000000141DD23AA) || !g_0000000141DD23A9)
        return;
    if (!pItem || sub_0000000140227820(pItem) != 7)
        return;
    Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(sub_000000014006B290(nPlayer)));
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
    sub_000000014007F3F0(nullptr, 0x20, nCount);
}

// Handles the packet that describes an item a player has: makes the item, or changes the one that is there.
// 0x00000001400A8F50
void sub_00000001400A8F50(const ItemPacket_1400A8F50* pPacket)
{
    const unsigned long long nSize = pPacket->nPacketSize;
    const unsigned char nVersion = GetPlayerVersion();
    ItemPlace_1402E24B0 tPlace;
    sub_00000001402328B0(nVersion, pPacket->aData, nSize - 13, 0, &tPlace, 0x69);
    if (pPacket->nOwnerType != 0)
        return;
    Unit* pOwner = sub_0000000140067470(pPacket->nOwnerId, 0);
    if (!pOwner)
        return;
    Unit* pItem = sub_0000000140067470(pPacket->nUnitId, 4);
    const unsigned char nPage = tPlace.nPage;
    if (pItem)
    {
        const unsigned int dwFlags = tPlace.dwFlags;
        if (dwFlags & 1)
        {
            Inventory* pInventory = static_cast<Inventory*>(sub_0000000140236970(pOwner));
            if (pInventory && ITEMS_GetInventory(pItem) == pInventory)
            {
                sub_000000014023DD50(pItem);
                if (pOwner->nType == 0)
                    sub_000000014023FBB0(static_cast<Inventory*>(sub_0000000140236970(pOwner)));
                if (!ITEMS_CheckItemFlag(pItem, 0x100) && pItem->pStatList)
                    sub_000000014020D2B0(pItem->nItemsTxtVersion, pItem->pStatList);
            }
            sub_0000000140067700(pPacket->nUnitId, 4);
            pItem = CreateItemFromPacket(nVersion, pPacket, &tPlace);
            if (!pItem)
                return;
        }
        else
        {
            sub_00000001400A7B50(pItem, nullptr, tPlace.nX, tPlace.nY, tPlace.nMode, 0);
            ITEMS_SetPage(pItem, nPage);
            ITEMS_SetItemFlag(pItem, 0xFFFFFFFF, 0);
            ITEMS_SetItemFlag(pItem, dwFlags, 1);
        }
    }
    else
        pItem = CreateItemFromPacket(nVersion, pPacket, &tPlace);
    if (nPage == 0xFF)
        return;
    sub_00000001400A8C80(tPlace.nX, tPlace.nY, nPage, pOwner, pItem);
    if (sub_000000014022ED30(pItem, pOwner))
        sub_00000001400A7280(pOwner);
    sub_00000001400AE410(pItem);
    unsigned int dwItemId = -1;
    if (pItem)
        dwItemId = pItem->nId;
    if (g_0000000141DEBD7C && g_0000000141DEBD6E == 0 && dwItemId == g_0000000141DEBD73)
        sub_000000014014BC90();
    ACHIEVEMENTS_CountRunes(g_PlayerIndex, pItem);
}
