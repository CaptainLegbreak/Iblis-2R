#include <bitset>
struct Unit;
struct Item;
struct Info;
struct Grid
{
    char pad00[0x18];
    Item** items;                           // 0x18
};
struct Inventory
{
    unsigned int signature;                 // 0x00
    char pad04[0x3C];
    void* pCursorItem;                      // 0x40
};
struct GridInfo { char a[0x20]; };
extern GridInfo g_BeltGridInfo;   // 0x00000001418A6938
Grid* INVENTORY_GetGrid(Inventory* inventory, size_t index, const Info* info);   // 0x000000014023E110
void* GetPlayerData(Unit*);   // 0x0000000140236970
extern int g_PlayerIndex;   // 0x0000000141DD2314
Unit* sub_000000014006B290(unsigned int nId);   // 0x000000014006B290
void* sub_0000000140133DC0();   // 0x0000000140133DC0
extern int g_0000000141DEBBA8;   // 0x0000000141DEBBA8
extern bool g_0000000141DDF016;   // 0x0000000141DDF016
typedef std::bitset<16> Slots_14019C680;
struct Panel_14019C680
{
    char pad000[0x6A4];
    int nSlots;                             // 0x6A4
};
void* sub_000000014019C270(Panel_14019C680* pPanel, int nColumn, void* pUnused);   // 0x000000014019C270

inline void* GetCursorItem_14019C680(Inventory* p) { return p && p->signature == 0x1020304 ? p->pCursorItem : nullptr; }
inline Item* GetBeltItem_14019C680(Inventory* p, int nSlot)
{
    if (!p || p->signature != 0x1020304)
        return nullptr;
    Grid* pGrid = INVENTORY_GetGrid(p, 1, reinterpret_cast<const Info*>(&g_BeltGridInfo));
    if (!pGrid || static_cast<unsigned int>(nSlot) > 15)
        return nullptr;
    return pGrid->items[nSlot];
}
inline Slots_14019C680 GetEmptySlots_14019C680(Panel_14019C680* pPanel, int nColumn)
{
    Slots_14019C680 tSlots;
    if (static_cast<unsigned int>(nColumn) <= 3)
    {
        for (int i = nColumn; i < pPanel->nSlots; i += 4)
        {
            if (!GetBeltItem_14019C680(static_cast<Inventory*>(GetPlayerData(sub_000000014006B290(g_PlayerIndex))), i))
                tSlots[i].flip();
        }
    }
    return tSlots;
}
inline bool HasCursorItem_14019C680()
{
    void* pHeld = sub_0000000140133DC0();
    if (g_0000000141DEBBA8 == 5)
        return true;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer && GetCursorItem_14019C680(static_cast<Inventory*>(GetPlayerData(pPlayer))))
        return true;
    return pHeld != nullptr;
}

inline bool IsHolding()
{
    if (g_0000000141DEBBA8 == 5) return true;
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (!pPlayer) return false;
    return GetCursorItem_14019C680(static_cast<Inventory*>(GetPlayerData(pPlayer))) != nullptr;
}
inline void Mark_14019C680(Slots_14019C680& t, size_t n) { t[n] = true; }
inline bool HasHand_14019C680(Unit* p)
{
    if (p)
    {
        Inventory* pInventory = static_cast<Inventory*>(GetPlayerData(p));
        if (pInventory && pInventory->signature == 0x1020304 && pInventory->pCursorItem)
            return true;
    }
    return false;
}
inline bool HasHand2_14019C680(Unit* p) { return p && GetCursorItem_14019C680(static_cast<Inventory*>(GetPlayerData(p))) != nullptr; }
// Fills the first belt column that has an empty place from the bags; does nothing while an item is on the cursor.
// 0x000000014019C680
bool sub_000000014019C680(Panel_14019C680* pThis)
{
    void* pHeld = sub_0000000140133DC0();
    if (g_0000000141DEBBA8 == 5 || HasHand_14019C680(sub_000000014006B290(g_PlayerIndex))) return false;
    if (pHeld || g_0000000141DDF016) return false;
    for (int i = 0; i < 4; ++i)
    {
        if (GetEmptySlots_14019C680(pThis, i).to_ulong() && sub_000000014019C270(pThis, i, nullptr))
            return true;
    }
    return false;
}
