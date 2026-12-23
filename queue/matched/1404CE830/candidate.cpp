class Item_1404CE830
{
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2();
    virtual void vfunc3();
    virtual void vfunc4();
    virtual void vfunc5();
    virtual void vfunc6();
    virtual void Update();
    char pad_0008[0x48];            // 0x08
    bool bEnabled;                  // 0x50
};

struct Owner_1404CE830
{
    char pad_0000[0x50];            // 0x00
    bool bEnabled;                  // 0x50
    char pad_0051[0x7];             // 0x51
    Item_1404CE830** ppItems;            // 0x58
    unsigned long long nCount;      // 0x60
    char pad_0068[0x270];           // 0x68
    char aChild[0x8];               // 0x2D8
};

struct SharedPtr_1404D4910;
void sub_00000001404D4910(SharedPtr_1404D4910* pThis);   // 0x00000001404D4910

// 0x00000001404CE830
void sub_00000001404CE830(Owner_1404CE830* pOwner)
{
    sub_00000001404D4910((SharedPtr_1404D4910*)pOwner->aChild);
    Item_1404CE830** ppEnd = pOwner->ppItems + pOwner->nCount;
    for (Item_1404CE830** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_1404CE830* pItem = *ppItem;
        if (pItem->bEnabled)
        {
            pItem->Update();
        }
    }
}
