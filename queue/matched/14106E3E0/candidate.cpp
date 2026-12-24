struct Item_14106E3E0
{
    unsigned char pad00[0x10];
    unsigned char nFlags;           // 0x10
    unsigned char pad11[0x17];
    int nCount;                     // 0x28
};

struct List_14106E3E0
{
    unsigned char pad00[0x20];
    Item_14106E3E0** ppItems;       // 0x20
    int nItems;                     // 0x28
};

class Visitor_14106E3E0
{
public:
    void sub_000000014106E440(Item_14106E3E0* pItem);   // 0x000000014106E440
    void sub_000000014106E3E0(List_14106E3E0* pList);
};

// Visits every item that is enabled and holds something.
// 0x000000014106E3E0
void Visitor_14106E3E0::sub_000000014106E3E0(List_14106E3E0* pList)
{
    Item_14106E3E0** ppEnd = pList->ppItems + pList->nItems;
    for (Item_14106E3E0** ppItem = pList->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_14106E3E0* pItem = *ppItem;
        if ((pItem->nFlags & 1) && pItem->nCount != 0)
            sub_000000014106E440(pItem);
    }
}
