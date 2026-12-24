struct Item_1405EBE00
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Refresh();
    char pad08[0x48];
    bool bActive;                           // 0x50
};

struct Text_1405EBE00
{
    char* szText;
    unsigned long long nLength;
    void Clear() { szText[0] = 0; nLength = 0; }
};

struct Owner_1405EBE00
{
    char pad000[0x58];
    Item_1405EBE00** ppItems;               // 0x58
    unsigned long long nItems;              // 0x60
    char pad068[0x100];
    Text_1405EBE00 tText;                   // 0x168
};

// 0x00000001405EBE00
void sub_00000001405EBE00(Owner_1405EBE00* pOwner)
{
    pOwner->tText.Clear();
    for (Item_1405EBE00** pp = pOwner->ppItems, **ppEnd = pOwner->ppItems + pOwner->nItems; pp != ppEnd; ++pp)
    {
        if ((*pp)->bActive)
            (*pp)->Refresh();
    }
}
