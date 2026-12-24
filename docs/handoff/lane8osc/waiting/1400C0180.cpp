// Iblis-Codex: ITEM_PlaceItemAt (Source/D2Client/UNIT/Item.cpp).
#include "D2Assert.h"
#include <stdint.h>

struct D2UnitStrc;
struct Unit;
struct Path
{
    unsigned short nOffsetX;                // 0x00
    unsigned short x;                       // 0x02
    unsigned short nOffsetY;                // 0x04
    unsigned short y;                       // 0x06
    char aPad08[8];
    int staticX;                           // 0x10
    int staticY;                           // 0x14
};
struct ItemData;
struct Unit_1400C0180
{
    int nType;                              // 0x000
    int nClassId;                           // 0x004
    char aPad008[8];
    ItemData* pItemData;                    // 0x010
    char aPad018[0x20];
    Path* pPath;                            // 0x038
    char aPad040[0x17D];
    unsigned char nVersion;                 // 0x1BD
};
struct D2InventoryStrc
{
    unsigned int dwSignature;                   // 0x00
    char aPad04[0x3C];
    Unit_1400C0180* pCursorItem;                      // 0x40
};
struct ItemData
{
    char aPad00[0xA0];
    int tExtra;                             // 0xA0
};
struct Settings_077F30
{
    char aPad00[0x5C];
    char nExpansion;                        // 0x5C
};
struct Record_14025BCE0
{
    char aPad00[0x80];
    unsigned int nValueA;                   // 0x80
};
struct QuestFlags
{
    char aPad00[0x15];
    unsigned char nFlags15;                 // 0x15
    char aPad16[0xF];
    unsigned char nFlags25;                 // 0x25
};
struct D2QuestRecordStrc
{
    QuestFlags* pFlags;                     // 0x00
};
struct Message
{
    unsigned long long pVtbl;               // 0x00
    unsigned long long action;              // 0x08
    void* data;                             // 0x10
    bool flag;                              // 0x18
};
struct UI
{
    void** table;                           // 0x00
};
struct Unit_14027D6D0;
struct sub_0000000140226610_Target;
struct IAllocator_00000001415B6610;
extern Settings_077F30* g_0000000141E11688;   // 0x0000000141E11688
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

void sub_000000014027E470(D2UnitStrc* pUnit, int nX);   // 0x000000014027E470
void sub_000000014027E4E0(D2UnitStrc* pUnit, int nY);   // 0x000000014027E4E0
void* sub_000000014027D6D0(Unit_14027D6D0* pUnit);   // 0x000000014027D6D0
int INVENTORY_PlaceItemInSocket(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nUnused);   // 0x0000000140285CC0
int sub_000000014027F560(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x000000014027F560
int sub_00000001402852F0(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nPage, int nRecord, int nUnused);   // 0x00000001402852F0
Unit* sub_0000000140073B10(int nId);   // 0x0000000140073B10
int sub_00000001400C34C0(sub_0000000140226610_Target* pTarget);   // 0x00000001400C34C0
void sub_000000014010F530(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x000000014010F530
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x0000000140284D40
void sub_000000014015F290(void* pNew);   // 0x000000014015F290
Record_14025BCE0* sub_000000014025BCE0(uint8_t nVersion, uint32_t nIndex);   // 0x000000014025BCE0
void* sub_0000000140180070();   // 0x0000000140180070
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0

template<class T> inline T* As(Unit_1400C0180* pUnit) { return reinterpret_cast<T*>(pUnit); }
inline D2UnitStrc* Cast(Unit_1400C0180* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }
inline int GAME_IsExpansion() 
{
    if (g_0000000141E11688)
        return g_0000000141E11688->nExpansion != 1;
    return 1;
}
inline unsigned char UNITS_GetVersion(Unit_1400C0180* pUnit) 
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int ITEMPKT_GetUnitX(Unit_1400C0180* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticX;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->x;
        return 0;
    }
}
inline int ITEMPKT_GetUnitY(Unit_1400C0180* pUnit)
{
    switch (pUnit->nType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->staticY;
    default:
        if (pUnit->pPath)
            return pUnit->pPath->y;
        return 0;
    }
}
inline Unit_1400C0180* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline void* ITEMS_GetExtraData(Unit_1400C0180* pItem)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}
inline void INVENTORY_ClearCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    Unit_1400C0180* const pItem = pInventory->pCursorItem;
    if (ITEMS_GetExtraData(pItem))
        INVENTORY_RemoveItem(Cast(pItem));
}
inline void INV_QuestCodeUpdate(Record_14025BCE0* pRecord)
{
    D2QuestRecordStrc* const pQuests = static_cast<D2QuestRecordStrc*>(sub_0000000140180070());
    if (pRecord->nValueA == 0x20747368)
    {
        if (!pQuests || (pQuests->pFlags->nFlags15 & 8))
            return;
        pQuests->pFlags->nFlags15 |= 8;
    }
    else if (pRecord->nValueA == 0x20326671)
    {
        if (!pQuests || (pQuests->pFlags->nFlags25 & 8))
            return;
        pQuests->pFlags->nFlags25 |= 8;
    }
    auto target = sub_00000001400649B0("oradricCubePanelMessage", 0xaf64054c86023237ull);
    auto action = sub_00000001400649B0("layFlourish", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.pVtbl = target;
    m.action = action;
    UI* const pUI = g_0000000141EF6910;
    if (pUI)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            void*** const ppAllocator = reinterpret_cast<void***>(&reinterpret_cast<char&>(g_0000000141A87F18));
            reinterpret_cast<Free>((*ppAllocator)[4])(ppAllocator, m.data);
        }
    }
}

// Puts an item at a place on one of the unit's inventory pages, with the sound, the cursor and the cube's flourish.
// 0x00000001400C0180
void sub_00000001400C0180(unsigned short nX, unsigned short nY, unsigned char nPage, Unit_1400C0180* pUnit, Unit_1400C0180* pItem)
{
    sub_000000014027E470(Cast(pItem), nX);
    sub_000000014027E4E0(Cast(pItem), nY);

    D2InventoryStrc* const pInventory = static_cast<D2InventoryStrc*>(sub_000000014027D6D0(As<Unit_14027D6D0>(pUnit)));
    D2_ASSERT(pInventory);
    if (!INVENTORY_PlaceItemInSocket(pInventory, Cast(pItem), 0))
        return;

    const int nRecord = sub_000000014027F560(Cast(pUnit), nPage, GAME_IsExpansion());
    if (!sub_00000001402852F0(pInventory, Cast(pItem), ITEMPKT_GetUnitX(pItem), ITEMPKT_GetUnitY(pItem), nPage + 2, nRecord, 0))
        return;

    if (reinterpret_cast<Unit*>(pUnit) == sub_0000000140073B10(g_PlayerIndex))
    {
        if (nPage == 1)
        {
            sub_000000014010F530(sub_00000001400C34C0(As<sub_0000000140226610_Target>(pItem)), nullptr, nullptr, nullptr, false);
        }
        else
        {
            INVENTORY_ClearCursorItem(pInventory);
            sub_000000014015F290(INVENTORY_GetCursorItem(pInventory));
        }
    }

    if (reinterpret_cast<Unit*>(pUnit) == sub_0000000140073B10(g_PlayerIndex) && nPage == 3)
    {
        Record_14025BCE0* const pRecord = sub_000000014025BCE0(UNITS_GetVersion(pUnit), pItem->nClassId);
        if (pRecord->nValueA == 0x20747368 || pRecord->nValueA == 0x20326671)
            INV_QuestCodeUpdate(pRecord);
    }
}
