class Item_140CC9090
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

struct Owner_140CC9090
{
    char pad_0000[0x58];            // 0x000
    Item_140CC9090** ppItems;       // 0x058
    unsigned long long nCount;      // 0x060
    char pad_0068[0x4F0];           // 0x068
    char aRoot[0x8];                // 0x558
};

void sub_0000000140CC90F0(Owner_140CC9090* pOwner, int nFlags);   // 0x0000000140CC90F0

// 0x0000000140CC9090
void sub_0000000140CC9090(Owner_140CC9090* pOwner)
{
    sub_0000000140CC90F0(pOwner, 0);
    reinterpret_cast<Item_140CC9090*>(pOwner->aRoot)->Update();
    Item_140CC9090** ppEnd = pOwner->ppItems + pOwner->nCount;
    for (Item_140CC9090** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_140CC9090* pItem = *ppItem;
        if (pItem->bEnabled)
        {
            pItem->Update();
        }
    }
}
