struct Item_1407FC010;

struct List_1407FC010
{
    unsigned int nCount;                    // 0x00
    char pad04[0x4];
    Item_1407FC010** ppItems;               // 0x08
    unsigned int n10;                       // 0x10
    unsigned int n14;                       // 0x14
};

void sub_00000001407FC070(Item_1407FC010* pItem); // 0x00000001407FC070
void sub_000000014061D0E0(Item_1407FC010** ppSlot, Item_1407FC010* pValue); // 0x000000014061D0E0

// 0x00000001407FC010
void sub_00000001407FC010(List_1407FC010* pList)
{
    pList->n14 = 0;
    pList->n10 = pList->nCount;
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        if (pList->ppItems[i])
            sub_00000001407FC070(pList->ppItems[i]);
        sub_000000014061D0E0(&pList->ppItems[i], nullptr);
    }
}
