extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct Item_14064E7C0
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

struct Owner_14064E7C0
{
    char aUnk000[0x58];
    Item_14064E7C0** ppItems;       // 0x58
    unsigned long long nItems;      // 0x60
    char aUnk068[0x5A0 - 0x68];
    bool bFlag;                     // 0x5A0
};

// Clears the owner's flag and passes it to slots 9 and 10 of every item.
// 0x000000014064E7C0
void sub_000000014064E7C0(Owner_14064E7C0* pOwner)
{
    pOwner->bFlag = false;
    _ReadWriteBarrier();
    Item_14064E7C0** ppEnd = pOwner->ppItems + pOwner->nItems;
    for (Item_14064E7C0** ppIt = pOwner->ppItems; ppIt != ppEnd; ++ppIt)
    {
        (*ppIt)->Slot09(pOwner->bFlag);
        (*ppIt)->Slot10(pOwner->bFlag);
    }
}
