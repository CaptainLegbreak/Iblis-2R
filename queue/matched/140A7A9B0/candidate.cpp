struct Item_140A7A9B0;

struct List_140A7A9B0
{
    char pad0[0x40];
    Item_140A7A9B0* pItems;   // 0x40
};

struct Item_140A7A9B0
{
    char pad0[0x10];
    List_140A7A9B0* pList;    // 0x10
    char pad18[0x28 - 0x18];
};

struct Layout_140A7A9B0
{
    char pad0[0x2C];
    int nCountOffset;         // 0x2C
};

// 0x0000000140A7A9B0
bool sub_0000000140A7A9B0(Layout_140A7A9B0* pLayout, char* pBase, Item_140A7A9B0* pItem)
{
    unsigned int* pCounts = (unsigned int*)(pBase + pLayout->nCountOffset);
    int nIndex = (int)(pItem - pItem->pList->pItems);
    return pCounts[nIndex] > 0;
}
