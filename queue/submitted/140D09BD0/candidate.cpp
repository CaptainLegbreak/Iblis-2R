struct Child_0000000140D09AC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Show();                // slot 2 (+0x10)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140D09AC0
{
    Child_0000000140D09AC0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140D09AC0** begin() const { return ppData; }
    Child_0000000140D09AC0** end() const { return ppData + nSize; }
};

struct Panel_0000000140D09AC0
{
    unsigned char aUnknown000[0x50];
    bool bActive;                          // 0x50
    unsigned char aUnknown051[0x58 - 0x51];
    Children_0000000140D09AC0 tChildren;   // 0x58
};

struct UI
{
    unsigned char aUnknown000[0xB9];
    bool bEnabled;                         // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

void sub_0000000140D09C60(Panel_0000000140D09AC0* pPanel);   // 0x0000000140D09C60
void sub_0000000140D09E70(Panel_0000000140D09AC0* pPanel);   // 0x0000000140D09E70

// Runs the disabled-mode setup when the UI is not enabled, updates the panel, then shows every active child while the panel itself is active.
// 0x0000000140D09BD0
void sub_0000000140D09BD0(Panel_0000000140D09AC0* pPanel)
{
    bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
    if (!enabled)
        sub_0000000140D09C60(pPanel);
    sub_0000000140D09E70(pPanel);
    if (pPanel->bActive)
    {
        for (Child_0000000140D09AC0* pChild : pPanel->tChildren)
        {
            if (pChild->bActive)
                pChild->Show();
        }
    }
}
