struct WidgetType
{
    void* p00;
    void* p08;
    WidgetType* parent;                      // 0x10
};
WidgetType* sub_000000014066C0A0();   // 0x000000014066C0A0
// iblis: differs the same object under the type this unit uses
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80

struct Point_1404CE380
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    Point_1404CE380() = default;
    Point_1404CE380(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct Rect_1404CE380
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C

    Point_1404CE380 GetPosition() const { return Point_1404CE380(nX, nY); }
};

struct Widget
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void SetEnabled(bool bEnabled);   // 0x48
    virtual void SetVisible(bool bVisible);   // 0x50
    virtual WidgetType* GetType();            // 0x58
    char aUnk08[0x52 - 8];
    bool bFitToParent;                      // 0x52
    char aUnk53[0x1D];
    Rect_1404CE380 tRect;                   // 0x70

    __forceinline Rect_1404CE380 GetRect() const
    {
        Rect_1404CE380 tResult;
        if (bFitToParent)
        {
            tResult.nX = 0;
            tResult.nY = 0;
        }
        else
            tResult = tRect;
        return tResult;
    }
    __forceinline Point_1404CE380 GetPosition() const
    {
        return GetRect().GetPosition();
    }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
Widget* sub_0000000140667550(Widget* pRoot, const char* szName);   // 0x0000000140667550
// iblis: differs the same object under the type this unit uses

template <WidgetType* (*pfnType)()>
__forceinline Widget* Cast(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pWidget;
        }
    }
    return nullptr;
}

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCounter);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38;   // 0x0000000141D1CA38

inline unsigned long long GetTime()
{
    long long nCounter;
    QueryPerformanceCounter(&nCounter);
    unsigned long long nTicks = nCounter;
    unsigned long long nFrequency = g_0000000141D1CA38();
    return (nTicks / nFrequency) * 1000000000 + (nTicks % nFrequency) * 1000000000 / nFrequency;
}

struct Manager_C84210
{
    char unk0x00[0x18];
    unsigned long long nLoadStart;          // 0x18
};
Manager_C84210* sub_0000000140C84210();   // 0x0000000140C84210
extern bool g_0000000141EDB11F;   // 0x0000000141EDB11F
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141D67E24;   // 0x0000000141D67E24
bool sub_00000001407CCEB0(const char* szName, unsigned int nValue);   // 0x00000001407CCEB0
void sub_00000001407CC450(int nValue);   // 0x00000001407CC450
// iblis: differs the same object under the type this unit uses

inline bool IsLegendVisible()
{
    if (g_0000000141EBE4B7)
        return true;
    return false;
}

struct WidgetVtbl
{
    void* aSlots[10];
    void (*pfnSetVisible)(Widget* pThis, bool bVisible);   // 0x50
};

struct Panel_1404CE380 : Widget
{
    char unk0x80[0x170 - 0x80];
    Widget* pPlayerInfo;                    // 0x170
    Widget* pPlayButton;                    // 0x178
    Widget* pSecondaryButton;               // 0x180
    char unk0x188[0x2AC - 0x188];
    Point_1404CE380 tLadderIcon;            // 0x2AC
    Point_1404CE380 tClassicIcon;           // 0x2B4
    Point_1404CE380 tHardcoreIcon;          // 0x2BC
};

// Looks up the main menu's parts, shows the online settings button and remembers where the character's icons are.
// 0x00000001404CE380
void sub_00000001404CE380(Panel_1404CE380* pPanel)
{
    g_0000000141EDB11F = false;
    pPanel->pPlayButton = Cast<sub_000000014066C0A0>(sub_0000000140667550(pPanel, "QuickPlayButton"));
    pPanel->pSecondaryButton = Cast<sub_000000014066C0A0>(sub_0000000140667550(pPanel, "SecondaryContextButton"));
    if (Widget* pBackground = UI_FindDescendantByName(pPanel, "LegendBackground"))
    {
        void (*pfnSetVisible)(Widget*, bool) = (*reinterpret_cast<const WidgetVtbl* const*>(pBackground))->pfnSetVisible;
        pfnSetVisible(pBackground, IsLegendVisible());
    }
    if (Widget* pSettings = UI_FindDescendantByName(pPanel, "OnlinePlaySettingsButton"))
    {
        pSettings->SetEnabled(true);
        pSettings->SetVisible(true);
    }
    pPanel->pPlayerInfo = sub_0000000140667550(pPanel, "PlayerInfoContainer");
    if (pPanel->pPlayerInfo)
    {
        if (Widget* pIcon = Cast<sub_000000014066BE80>(UI_FindDescendantByName(pPanel->pPlayerInfo, "ClassicIcon")))
            pPanel->tClassicIcon = pIcon->GetPosition();
        if (Widget* pIcon = Cast<sub_000000014066BE80>(UI_FindDescendantByName(pPanel->pPlayerInfo, "LadderIcon")))
            pPanel->tLadderIcon = pIcon->GetPosition();
        if (Widget* pIcon = Cast<sub_000000014066BE80>(UI_FindDescendantByName(pPanel->pPlayerInfo, "HardcoreIcon")))
            pPanel->tHardcoreIcon = pIcon->GetPosition();
    }
    const unsigned long long nNow = GetTime();
    sub_0000000140C84210()->nLoadStart = nNow;
    if (g_0000000141D67E24)
    {
        sub_00000001407CCEB0("Tutorial", 0);
        sub_00000001407CC450(0);
    }
}
