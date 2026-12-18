// 0x000000014058A5A0  Source/D2Game/ITEMS/ItemsMagic.cpp
// Based on Iblis-Codex ITEMS_RollSuperiorItem (1.14d 0x005C2AD0, Source/D2Game/ITEMS/ItemsMagic.cpp): reads the item's
// format and rolls the superior record for either format (both branches call the same roll, as ITEMS_ApplyLowQualityForFormat
// dispatches; the compiler folds them into one call).
struct D2UnitStrc;
struct D2ItemDropStrc;

unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
int ITEMS_RollSuperiorItemRecord(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058B9E0

// 0x000000014058A5A0
int ITEMS_RollSuperiorItem(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    if (ITEMS_GetItemFormat(pItem) >= 1u)
    {
        return ITEMS_RollSuperiorItemRecord(pItem, pItemDrop);
    }

    return ITEMS_RollSuperiorItemRecord(pItem, pItemDrop);
}
