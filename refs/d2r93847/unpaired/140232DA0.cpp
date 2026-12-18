// The item's level-like value: the 16-bit field at +0x46 of the record 0x140372260 finds for it, or, without one,
// 0x14036CE70's value (after reading the item quality).

struct D2UnitStrc;

struct sub_0000000140232DA0_Record
{
    char _unk0x00[0x46];
    unsigned short n46;                              // +0x46
};

sub_0000000140232DA0_Record* sub_0000000140372260(D2UnitStrc* pItem);   // 0x0000000140372260
int ITEMS_GetItemQuality(D2UnitStrc* pItem);   // 0x000000014036CF60
int sub_000000014036CE70(D2UnitStrc* pItem);   // 0x000000014036CE70

// 0x0000000140232DA0
int sub_0000000140232DA0(D2UnitStrc* pItem)
{
    if (!sub_0000000140372260(pItem))
    {
        ITEMS_GetItemQuality(pItem);
        return sub_000000014036CE70(pItem);
    }

    return sub_0000000140372260(pItem)->n46;
}
