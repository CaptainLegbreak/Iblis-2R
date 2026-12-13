class Item_140D4CE10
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

struct Owner_140D4CE10
{
    char pad_0000[0x58];            // 0x000
    Item_140D4CE10** ppItems;       // 0x058
    unsigned long long nCount;      // 0x060
    char pad_0068[0x4F0];           // 0x068
    char aRoot[0x8];                // 0x558
};

void sub_0000000140D4CE70(Owner_140D4CE10* pOwner, int nFlags);   // 0x0000000140D4CE70

// 0x0000000140D4CE10
void sub_0000000140D4CE10(Owner_140D4CE10* pOwner)
{
    sub_0000000140D4CE70(pOwner, 0);
    reinterpret_cast<Item_140D4CE10*>(pOwner->aRoot)->Update();
    Item_140D4CE10** ppEnd = pOwner->ppItems + pOwner->nCount;
    for (Item_140D4CE10** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_140D4CE10* pItem = *ppItem;
        if (pItem->bEnabled)
        {
            pItem->Update();
        }
    }
}
