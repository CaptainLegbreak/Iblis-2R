// 0x000000014058A5D0  Source/D2Game/ITEMS/ItemsMagic.cpp
// Based on Iblis-Codex ITEMS_ApplyLowQualityForFormat (1.14d 0x005C2FB0, Source/D2Game/ITEMS/ItemsMagic.cpp): the
// low-quality roll of the item's format (format 1 and later, else the legacy one).
struct D2UnitStrc;
struct D2ItemDropStrc;

unsigned short ITEMS_GetItemFormat(D2UnitStrc* pItem);   // 0x00000001403730D0
int ITEMS_ApplyLowQuality(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058A610
int ITEMS_ApplyLegacyLowQuality(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop);   // 0x000000014058A960

// 0x000000014058A5D0
int ITEMS_ApplyLowQualityForFormat(D2UnitStrc* pItem, D2ItemDropStrc* pItemDrop)
{
    if (ITEMS_GetItemFormat(pItem) >= 1u)
    {
        return ITEMS_ApplyLowQuality(pItem, pItemDrop);
    }

    return ITEMS_ApplyLegacyLowQuality(pItem, pItemDrop);
}
