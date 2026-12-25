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
struct Unit_1400A8C80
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
    Unit_1400A8C80* pCursorItem;                      // 0x40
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
struct Record_140214DE0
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
struct Unit_140236970;
struct sub_0000000140226610_Target;
struct IAllocator_0000000141527E90;
extern Settings_077F30* g_0000000141D22448;   // 0x0000000141D22448
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

void sub_0000000140237520(D2UnitStrc* pUnit, int nX);   // 0x0000000140237520
void sub_0000000140237590(D2UnitStrc* pUnit, int nY);   // 0x0000000140237590
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970
int INVENTORY_PlaceItemInSocket(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nUnused);   // 0x000000014023ED00
int sub_00000001402385C0(D2UnitStrc* pUnit, unsigned char nForm, int bFlag);   // 0x00000001402385C0
int sub_000000014023E300(D2InventoryStrc* pInventory, D2UnitStrc* pItem, int nX, int nY, int nPage, int nRecord, int nUnused);   // 0x000000014023E300
Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
int sub_00000001400AC000(sub_0000000140226610_Target* pTarget);   // 0x00000001400AC000
void SOUNDINST_PlaySound(int nSoundId, void* p2, void* p3, void* p4, bool b5);   // 0x00000001400F0180
int INVENTORY_RemoveItem(D2UnitStrc* pItem);   // 0x000000014023DD50
void sub_0000000140133D30(void* pNew);   // 0x0000000140133D30
Record_140214DE0* sub_0000000140214DE0(uint8_t nVersion, uint32_t nIndex);   // 0x0000000140214DE0
extern D2QuestRecordStrc* g_0000000141DEBD08;   // 0x0000000141DEBD08
// iblis: differs the same record under the type whose quest flags this unit reads
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0

template<class T> inline T* As(Unit_1400A8C80* pUnit) { return reinterpret_cast<T*>(pUnit); }
inline D2UnitStrc* Cast(Unit_1400A8C80* pUnit) { return reinterpret_cast<D2UnitStrc*>(pUnit); }
inline int GAME_IsExpansion() 
{
    if (g_0000000141D22448)
        return g_0000000141D22448->nExpansion != 1;
    return 1;
}
inline unsigned char UNITS_GetVersion(Unit_1400A8C80* pUnit) 
{
    if (!pUnit)
        return 0;
    return pUnit->nVersion;
}
inline int ITEMPKT_GetUnitX(Unit_1400A8C80* pUnit)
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
inline int ITEMPKT_GetUnitY(Unit_1400A8C80* pUnit)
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
inline Unit_1400A8C80* INVENTORY_GetCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return nullptr;
    return pInventory->pCursorItem;
}
inline void* ITEMS_GetExtraData(Unit_1400A8C80* pItem)
{
    if (pItem && pItem->nType == 4 && pItem->pItemData)
        return &pItem->pItemData->tExtra;
    return nullptr;
}
inline void INVENTORY_ClearCursorItem(D2InventoryStrc* pInventory)
{
    if (!pInventory || pInventory->dwSignature != 0x1020304)
        return;
    Unit_1400A8C80* const pItem = pInventory->pCursorItem;
    if (ITEMS_GetExtraData(pItem))
        INVENTORY_RemoveItem(Cast(pItem));
}
inline void INV_QuestCodeUpdate(Record_140214DE0* pRecord)
{
    if (pRecord->nValueA == 0x20747368)
    {
        D2QuestRecordStrc* const pQuests = g_0000000141DEBD08;
        if (!pQuests || (pQuests->pFlags->nFlags15 & 8))
            return;
        pQuests->pFlags->nFlags15 |= 8;
    }
    else if (pRecord->nValueA == 0x20326671)
    {
        D2QuestRecordStrc* const pQuests = g_0000000141DEBD08;
        if (!pQuests || (pQuests->pFlags->nFlags25 & 8))
            return;
        pQuests->pFlags->nFlags25 |= 8;
    }
    auto target = sub_000000014005FAB0("oradricCubePanelMessage", 0xaf64054c86023237ull);
    auto action = sub_000000014005FAB0("layFlourish", 0xaf640d4c86023fcfull);
    Message m;
    m.data = nullptr;
    m.flag = true;
    m.pVtbl = target;
    m.action = action;
    UI* const pUI = g_0000000141E076A8;
    if (pUI)
    {
        using Dispatch = void (*)(UI*, Message*);
        reinterpret_cast<Dispatch>(pUI->table[4])(pUI, &m);
        if (m.data)
        {
            using Free = void (*)(void*, void*);
            void*** const ppAllocator = reinterpret_cast<void***>(&reinterpret_cast<char&>(g_0000000141998D18));
            reinterpret_cast<Free>((*ppAllocator)[4])(ppAllocator, m.data);
        }
    }
}

// Puts an item at a place on one of the unit's inventory pages, with the sound, the cursor and the cube's flourish.
// 0x00000001400A8C80
void sub_00000001400A8C80(unsigned short nX, unsigned short nY, unsigned char nPage, Unit_1400A8C80* pUnit, Unit_1400A8C80* pItem)
{
    sub_0000000140237520(Cast(pItem), nX);
    sub_0000000140237590(Cast(pItem), nY);

    D2InventoryStrc* const pInventory = static_cast<D2InventoryStrc*>(sub_0000000140236970(As<Unit_140236970>(pUnit)));
    D2_ASSERT(pInventory);
    if (!INVENTORY_PlaceItemInSocket(pInventory, Cast(pItem), 0))
        return;

    const int nRecord = sub_00000001402385C0(Cast(pUnit), nPage, GAME_IsExpansion());
    if (!sub_000000014023E300(pInventory, Cast(pItem), ITEMPKT_GetUnitX(pItem), ITEMPKT_GetUnitY(pItem), nPage + 2, nRecord, 0))
        return;

    if (reinterpret_cast<Unit*>(pUnit) == sub_000000014006B290(g_PlayerIndex))
    {
        if (nPage == 1)
        {
            SOUNDINST_PlaySound(sub_00000001400AC000(As<sub_0000000140226610_Target>(pItem)), nullptr, nullptr, nullptr, false);
        }
        else
        {
            INVENTORY_ClearCursorItem(pInventory);
            sub_0000000140133D30(INVENTORY_GetCursorItem(pInventory));
        }
    }

    if (reinterpret_cast<Unit*>(pUnit) == sub_000000014006B290(g_PlayerIndex) && nPage == 3)
    {
        Record_140214DE0* const pRecord = sub_0000000140214DE0(UNITS_GetVersion(pUnit), pItem->nClassId);
        if (pRecord->nValueA == 0x20747368 || pRecord->nValueA == 0x20326671)
            INV_QuestCodeUpdate(pRecord);
    }
}
