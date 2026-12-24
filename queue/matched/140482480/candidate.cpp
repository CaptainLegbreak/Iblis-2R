class Item_140482480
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

struct Owner_140482480
{
    char pad_0000[0x50];            // 0x00
    bool bEnabled;                  // 0x50
    char pad_0051[0x7];             // 0x51
    Item_140482480** ppItems;            // 0x58
    unsigned long long nCount;      // 0x60
    char pad_0068[0x270];           // 0x68
    char aChild[0x8];               // 0x2D8
};

struct SharedPtr_1404881F0;
void sub_00000001404881F0(SharedPtr_1404881F0* pThis);   // 0x00000001404881F0

// 0x0000000140482480
void sub_0000000140482480(Owner_140482480* pOwner)
{
    sub_00000001404881F0((SharedPtr_1404881F0*)pOwner->aChild);
    Item_140482480** ppEnd = pOwner->ppItems + pOwner->nCount;
    for (Item_140482480** ppItem = pOwner->ppItems; ppItem != ppEnd; ++ppItem)
    {
        Item_140482480* pItem = *ppItem;
        if (pItem->bEnabled)
        {
            pItem->Update();
        }
    }
}
