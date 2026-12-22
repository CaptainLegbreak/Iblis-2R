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
extern bool g_0000000141DEB849;    // 0x0000000141DEB849
extern float g_0000000141EDE590; // 0x0000000141EDE590

struct LoadScreen_140CB6790
{
    unsigned char aUnknown000[0x51];
    bool bShown;                           // 0x51
};
struct Widget;
Widget* sub_000000014068FC60(UI*, const char*);   // 0x000000014068FC60
void sub_0000000140CB6850();   // 0x0000000140CB6850

// Runs a one-time setup once the UI is off and the load screen is gone, then shows every active child while the panel itself is active.
// 0x0000000140CB6790
void sub_0000000140CB6790(Panel_0000000140D09AC0* pPanel)
{
    LoadScreen_140CB6790* pLoadScreen = g_0000000141EF6910
        ? reinterpret_cast<LoadScreen_140CB6790*>(sub_000000014068FC60(g_0000000141EF6910, "LoadScreenPanel")) : nullptr;
    if (!g_0000000141DEB849)
    {
        bool enabled = g_0000000141EF6910 ? g_0000000141EF6910->bEnabled : g_0000000141EDE590 > 0.0f;
        if (!enabled && (!pLoadScreen || !pLoadScreen->bShown))
        {
            sub_0000000140CB6850();
            g_0000000141DEB849 = true;
        }
    }
    if (pPanel->bActive)
    {
        for (Child_0000000140D09AC0* pChild : pPanel->tChildren)
        {
            if (pChild->bActive)
                pChild->Show();
        }
    }
}
