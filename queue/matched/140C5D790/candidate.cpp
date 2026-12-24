struct Child_0000000140C5D790
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Update();              // slot 6 (+0x30)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140C5D790
{
    Child_0000000140C5D790** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140C5D790** begin() const { return ppData; }
    Child_0000000140C5D790** end() const { return ppData + nSize; }
};

struct Panel_0000000140C5D790
{
    unsigned char aUnknown000[0x58];
    Children_0000000140C5D790 tChildren;   // 0x58
    unsigned char aUnknown068[0x580 - 0x68];
    Child_0000000140C5D790 tFirst;         // 0x580
    unsigned char aUnknown5D8[0x718 - 0x580 - sizeof(Child_0000000140C5D790)];
    Child_0000000140C5D790 tSecond;        // 0x718
};

int sub_0000000140C5D810(Panel_0000000140C5D790* pPanel);   // 0x0000000140C5D810
void sub_0000000140C5E840(Panel_0000000140C5D790* pPanel);   // 0x0000000140C5E840

// Runs the panel's follow-up step when its check passes, updates its two embedded widgets, then every active child.
// 0x0000000140C5D790
void sub_0000000140C5D790(Panel_0000000140C5D790* pPanel)
{
    if (sub_0000000140C5D810(pPanel))
        sub_0000000140C5E840(pPanel);
    pPanel->tFirst.Update();
    pPanel->tSecond.Update();
    for (Child_0000000140C5D790* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Update();
    }
}
