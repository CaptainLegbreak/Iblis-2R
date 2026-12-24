struct Item_14078AEF0;

struct List_14078AEF0
{
    unsigned int nCount;                    // 0x00
    char pad04[0x4];
    Item_14078AEF0** ppItems;               // 0x08
    unsigned int n10;                       // 0x10
    unsigned int n14;                       // 0x14
};

void sub_000000014078AF50(Item_14078AEF0* pItem); // 0x000000014078AF50
void sub_00000001405AD780(Item_14078AEF0** ppSlot, Item_14078AEF0* pValue); // 0x00000001405AD780

// 0x000000014078AEF0
void sub_000000014078AEF0(List_14078AEF0* pList)
{
    pList->n14 = 0;
    pList->n10 = pList->nCount;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        if (pList->ppItems[i])
            sub_000000014078AF50(pList->ppItems[i]);
        sub_00000001405AD780(&pList->ppItems[i], nullptr);
    }
}
