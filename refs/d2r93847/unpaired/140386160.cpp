struct D2InventoryStrc;
struct D2ItemCountPredicateStrc;
struct D2ItemCountContextStrc;
int sub_0000000140385F10(D2InventoryStrc*, unsigned char, D2ItemCountPredicateStrc*, D2ItemCountContextStrc*, int); // 0x0000000140385F10
// 0x0000000140386160
int INVENTORY_CountMatchingItemsWithCube(D2InventoryStrc* pInventory, D2ItemCountPredicateStrc* pPredicate, D2ItemCountContextStrc* pContext)
{
    const int nInventory = sub_0000000140385F10(pInventory, 0, pPredicate, pContext, 0);
    return sub_0000000140385F10(pInventory, 3, pPredicate, pContext, nInventory);
}
