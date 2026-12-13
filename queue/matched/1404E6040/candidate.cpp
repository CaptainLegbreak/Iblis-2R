class Item_1404E6040
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void Update();
    char pad_0008[0x48];            // 0x08
    bool bEnabled;                  // 0x50
};

struct Owner_1404E6040
{
    char pad_0000[0x50];            // 0x00
    bool bEnabled;                  // 0x50
    char pad_0051[0x7];             // 0x51
    Item_1404E6040** ppItems;            // 0x58
    unsigned long long nCount;      // 0x60
    char pad_0068[0x270];           // 0x68
    char aChild[0x8];               // 0x2D8
};

void sub_00000001404E7E30(Owner_1404E6040* pOwner);   // 0x00000001404E7E30

// 0x00000001404E6040
void sub_00000001404E6040(Owner_1404E6040* pOwner)
{
    sub_00000001404E7E30(pOwner);
    if (pOwner->bEnabled)
    {
        Item_1404E6040** ppEnd = pOwner->ppItems + pOwner->nCount;
        for (Item_1404E6040** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
        {
            Item_1404E6040* pItem = *ppItem;
            if (pItem->bEnabled)
            {
                pItem->Update();
            }
        }
    }
}
