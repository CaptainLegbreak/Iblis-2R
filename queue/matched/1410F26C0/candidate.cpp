struct Item_1410F26C0
{
    unsigned char pad00[0x10];
    unsigned char nFlags;           // 0x10
    unsigned char pad11[0x17];
    int nCount;                     // 0x28
};

struct List_1410F26C0
{
    unsigned char pad00[0x20];
    Item_1410F26C0** ppItems;       // 0x20
    int nItems;                     // 0x28
};

class Visitor_1410F26C0
{
public:
    void sub_00000001410F2720(Item_1410F26C0* pItem);   // 0x00000001410F2720
    void sub_00000001410F26C0(List_1410F26C0* pList);
};

// Visits every item that is enabled and holds something.
// 0x00000001410F26C0
void Visitor_1410F26C0::sub_00000001410F26C0(List_1410F26C0* pList)
{
    Item_1410F26C0** ppEnd = pList->ppItems + pList->nItems;
    for (Item_1410F26C0** ppItem = pList->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_1410F26C0* pItem = *ppItem;
        if ((pItem->nFlags & 1) && pItem->nCount != 0)
            sub_00000001410F2720(pItem);
    }
}
