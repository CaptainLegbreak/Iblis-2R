struct UI
{
    char prefix[0xB9];
    bool bEnabled;                       // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328
extern bool g_0000000141E69BDD;   // 0x0000000141E69BDD
inline bool TextEnabled()
{
    auto ui = g_0000000141E076A8;
    if (ui)
        return ui->bEnabled;
    return g_0000000141DEF328 > 0.f;
}
struct Widget;
Widget* sub_0000000140C553D0();   // 0x0000000140C553D0
void sub_0000000140C75530(void* pPanel);   // 0x0000000140C75530

struct Child_140C520B0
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

struct Children_140C520B0
{
    Child_140C520B0** ppData;    // 0x00
    unsigned long long nSize;           // 0x08

    Child_140C520B0** begin() const { return ppData; }
    Child_140C520B0** end() const { return ppData + nSize; }
};

extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
struct Handler_1406016E0;
void sub_00000001406016E0(Handler_1406016E0* pHandler, int nState);   // 0x00000001406016E0
struct Panel
{
    char aUnknown00[0x440];
    Handler_1406016E0* widget;              // 0x440
};
Panel* sub_0000000140156960();   // 0x0000000140156960

struct Panel_140C520B0
{
    char aUnknown00[0x58];
    Children_140C520B0 tChildren;           // 0x58
};

// Puts the on-screen keyboard away when the UI has one open, then closes every active child.
// 0x0000000140C520B0
void sub_0000000140C520B0(Panel_140C520B0* pPanel)
{
    if (TextEnabled())
    {
        if (Widget* pKeyboard = sub_0000000140C553D0())
        {
            sub_0000000140C75530(pKeyboard);
            g_0000000141E69BDD = false;
        }
    }
    if (g_0000000141DCF25F)
    {
        Panel* pPanels = sub_0000000140156960();
        if (pPanels && pPanels->widget)
        {
            Handler_1406016E0* pHandler = pPanels->widget;
            sub_00000001406016E0(pHandler, 0);
            sub_00000001406016E0(pHandler, 1);
        }
    }
    for (Child_140C520B0* pChild : pPanel->tChildren)
    {
        if (pChild->bActive)
            pChild->Close();
    }
}
