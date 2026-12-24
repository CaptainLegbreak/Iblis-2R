class Item_1404998F0
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void Update();
    char pad_0008[0x48];            // 0x08
    bool bEnabled;                  // 0x50
};

struct Owner_1404998F0
{
    char pad_0000[0x50];            // 0x00
    bool bEnabled;                  // 0x50
    char pad_0051[0x7];             // 0x51
    Item_1404998F0** ppItems;            // 0x58
    unsigned long long nCount;      // 0x60
    char pad_0068[0x270];           // 0x68
    char aChild[0x8];               // 0x2D8
};

void sub_000000014049B5E0(Owner_1404998F0* pOwner);   // 0x000000014049B5E0

// 0x00000001404998F0
void sub_00000001404998F0(Owner_1404998F0* pOwner)
{
    sub_000000014049B5E0(pOwner);
    if (pOwner->bEnabled)
    {
        Item_1404998F0** ppEnd = pOwner->ppItems + pOwner->nCount;
        for (Item_1404998F0** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
        {
            Item_1404998F0* pItem = *ppItem;
            if (pItem->bEnabled)
            {
                pItem->Update();
            }
        }
    }
}
