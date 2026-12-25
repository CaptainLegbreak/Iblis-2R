struct Child_140157660
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Close();                   // 0x38

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_140157660
{
    Child_140157660** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_140157660** begin() const { return ppData; }
    Child_140157660** end() const { return ppData + nSize; }
};

extern bool g_0000000141DEF18F;   // 0x0000000141DEF18F
extern int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
struct Instance_14152C930;
Instance_14152C930* sub_00000001407EA880();   // 0x00000001407EA880

struct Panel_140157660
{
    char aUnknown00[0x58];
    Children_140157660 tChildren;           // 0x58
};

// Closes every active child and gives the renderer its usual settings back.
// 0x0000000140157660
void sub_0000000140157660(Panel_140157660* pPanel)
{
    for (Child_140157660* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Close();
    }
    if (!g_0000000141DEF18F)
    {
        *reinterpret_cast<unsigned short*>(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x672E) = 0xFFFF;
        *(reinterpret_cast<char*>(sub_00000001407EA880()) + 0x1267F8) = 1;
    }
    g_0000000141E0CEE8 = 0;
}
