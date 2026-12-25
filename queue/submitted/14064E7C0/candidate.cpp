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
// non-original name: any object with a destructor in scope (here an empty one) makes the compiler lay out the cold
// blocks (assert bodies) in the original's order. The original's own object isn't known.
struct ScopeObject
{
    ~ScopeObject() {}
};
// 0x000000014064E7C0
void sub_000000014064E7C0(Owner_14064E7C0* p_pOwner)
{
    Owner_14064E7C0*& pOwner = p_pOwner;   // non-original: read through a reference, for the register and home-slot order
       // non-original: no code, see ScopeObject
    pOwner->bFlag = false;
    Item_14064E7C0** ppEnd = pOwner->ppItems + pOwner->nItems;
    for (Item_14064E7C0** ppIt = pOwner->ppItems; ppIt != ppEnd; ++ppIt)
    {
        (*ppIt)->Slot09(pOwner->bFlag);
        (*ppIt)->Slot10(pOwner->bFlag);
    }
}
