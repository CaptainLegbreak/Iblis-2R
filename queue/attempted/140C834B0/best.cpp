struct Child_0000000140C834B0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Draw();                // slot 3 (+0x18)

    unsigned char aUnknown08[0x51 - 0x08];
    bool bVisible;                      // 0x51
};

struct Children_0000000140C834B0
{
    Child_0000000140C834B0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140C834B0** begin() const { return ppData; }
    Child_0000000140C834B0** end() const { return ppData + nSize; }
};

struct Panel_0000000140C834B0
{
    unsigned char aUnknown00[0x51];
    volatile bool bVisible;                // 0x51
    unsigned char aUnknown52[0x58 - 0x52];
    Children_0000000140C834B0 tChildren;   // 0x58
};

void sub_0000000140C83270(Panel_0000000140C834B0* pPanel, int nIndex);   // 0x0000000140C83270

// When the panel is visible, draws its seven slots, then (if still visible) every visible child.
// 0x0000000140C834B0
void sub_0000000140C834B0(Panel_0000000140C834B0* pPanel)
{
    if (!pPanel->bVisible)
        return;
    for (int i = 0; i < 7; ++i)
        sub_0000000140C83270(pPanel, i);
    if (!pPanel->bVisible)
        return;
    for (Child_0000000140C834B0* pChild : pPanel->tChildren)
    {
        if (pChild->bVisible)
            pChild->Draw();
    }
}
