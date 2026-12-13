extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Item_1406BDF70
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09(bool bValue);
    virtual void Slot10(bool bValue);
};

struct Owner_1406BDF70
{
    char aUnk000[0x58];
    Item_1406BDF70** ppItems;       // 0x58
    unsigned long long nItems;      // 0x60
    char aUnk068[0x5A0 - 0x68];
    bool bFlag;                     // 0x5A0
};

// Clears the owner's flag and passes it to slots 9 and 10 of every item.
// 0x00000001406BDF70
void sub_00000001406BDF70(Owner_1406BDF70* pOwner)
{
    pOwner->bFlag = false;
    _ReadWriteBarrier();
    Item_1406BDF70** ppEnd = pOwner->ppItems + pOwner->nItems;
    for (Item_1406BDF70** ppIt = pOwner->ppItems; ppIt != ppEnd; ++ppIt)
    {
        (*ppIt)->Slot09(pOwner->bFlag);
        (*ppIt)->Slot10(pOwner->bFlag);
    }
}
