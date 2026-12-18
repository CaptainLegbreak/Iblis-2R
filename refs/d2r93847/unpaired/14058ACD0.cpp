// 0x000000014058ACD0  Source/D2Game/Items/ItemsMagic.cpp
// Based on Iblis-Codex ITEMS_RollSetItem (Source/D2Game/ITEMS/ItemsMagic.cpp): the set roll of the item's format
// (format 1 and later, else the legacy one). In D2R both rolls take the game, the item and the drop.
struct D2GameStrc;
struct D2UnitStrc;
struct D2ItemDropStrc;

unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
int ITEMS_RollSetItemRecord(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058C2F0
int ITEMS_RollLegacySetItem(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058C5D0

// 0x000000014058ACD0
int ITEMS_RollSetItem(D2GameStrc* pGame, D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    if (ITEMS_GetItemFormat(pItem) >= 1u)
    {
        return ITEMS_RollSetItemRecord(pGame, pItem, pItemDrop);
    }

    return ITEMS_RollLegacySetItem(pGame, pItem, pItemDrop);
}
