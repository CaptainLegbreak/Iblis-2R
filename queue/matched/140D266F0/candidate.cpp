struct Record_0000000140D266F0
{
    char aPad0[0xFC];
    unsigned short nOrder;      // 0xFC
    char aPad1[0xE];
    unsigned char nGroup;       // 0x10C
};

struct Item_0000000140D266F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual Record_0000000140D266F0* GetRecord();
};

struct Less_0000000140D266F0
{
    bool operator()(Item_0000000140D266F0* pLeft, Item_0000000140D266F0* pRight) const;
};

// 0x0000000140D266F0
bool Less_0000000140D266F0::operator()(Item_0000000140D266F0* pLeft, Item_0000000140D266F0* pRight) const
{
    Record_0000000140D266F0* pA = pLeft->GetRecord();
    Record_0000000140D266F0* pB = pRight->GetRecord();
    if (pA->nGroup != pB->nGroup)
        return pA->nGroup < pB->nGroup;
    return pA->nOrder < pB->nOrder;
}
