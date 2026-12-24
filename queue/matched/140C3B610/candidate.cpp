struct Child_0000000140C87630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Show();                // slot 2 (+0x10)

    unsigned char aUnknown08[0x50 - 0x08];
    bool bActive;                       // 0x50
};

struct Children_0000000140C87630
{
    Child_0000000140C87630** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_0000000140C87630** begin() const { return ppData; }
    Child_0000000140C87630** end() const { return ppData + nSize; }
};

struct Panel_0000000140C87630
{
    unsigned char aUnknown000[0x50];
    bool bActive;                          // 0x50
    unsigned char aUnknown051[0x58 - 0x51];
    Children_0000000140C87630 tChildren;   // 0x58
};

struct UI
{
    unsigned char aUnknown000[0xB9];
    bool bEnabled;                         // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern bool g_0000000141CFC61D;    // 0x0000000141CFC61D
extern float g_0000000141DEF328; // 0x0000000141DEF328

struct LoadScreen_140C3B610
{
    unsigned char aUnknown000[0x51];
    bool bShown;                           // 0x51
};
struct Widget;
Widget* sub_0000000140620140(UI*, const char*);   // 0x0000000140620140
void sub_0000000140C3B6D0();   // 0x0000000140C3B6D0

// Runs a one-time setup once the UI is off and the load screen is gone, then shows every active child while the panel itself is active.
// 0x0000000140C3B610
void sub_0000000140C3B610(Panel_0000000140C87630* pPanel)
{
    LoadScreen_140C3B610* pLoadScreen = g_0000000141E076A8
        ? reinterpret_cast<LoadScreen_140C3B610*>(sub_0000000140620140(g_0000000141E076A8, "LoadScreenPanel")) : nullptr;
    if (!g_0000000141CFC61D)
    {
        bool enabled = g_0000000141E076A8 ? g_0000000141E076A8->bEnabled : g_0000000141DEF328 > 0.0f;
        if (!enabled && (!pLoadScreen || !pLoadScreen->bShown))
        {
            sub_0000000140C3B6D0();
            g_0000000141CFC61D = true;
        }
    }
    if (pPanel->bActive)
    {
        for (Child_0000000140C87630* pChild : pPanel->tChildren)
        {
            if (pChild->bActive)
                pChild->Show();
        }
    }
}
