struct WidgetType
{
    void* p00;
    void* p08;
    WidgetType* parent;                      // 0x10
};
WidgetType* sub_00000001405FC760();   // 0x00000001405FC760
// iblis: differs the same object under the type this unit uses
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540

struct Point_140481FD0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04

    Point_140481FD0() = default;
    Point_140481FD0(int nNewX, int nNewY) : nX(nNewX), nY(nNewY) {}
};
struct Rect_140481FD0
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C

    Point_140481FD0 GetPosition() const { return Point_140481FD0(nX, nY); }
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
    Rect_140481FD0 tRect;                   // 0x70

    __forceinline Rect_140481FD0 GetRect() const
    {
        Rect_140481FD0 tResult;
        if (bFitToParent)
        {
            tResult.nX = 0;
            tResult.nY = 0;
        }
        else
            tResult = tRect;
        return tResult;
    }
    __forceinline Point_140481FD0 GetPosition() const
    {
        return GetRect().GetPosition();
    }
};
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
Widget* sub_00000001405F7C10(Widget* pRoot, const char* szName);   // 0x00000001405F7C10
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
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

inline unsigned long long GetTime()
{
    long long nCounter;
    QueryPerformanceCounter(&nCounter);
    unsigned long long nTicks = nCounter;
    unsigned long long nFrequency = g_0000000141C2D860();
    return (nTicks / nFrequency) * 1000000000 + (nTicks % nFrequency) * 1000000000 / nFrequency;
}

struct Manager_C84210
{
    char unk0x00[0x18];
    unsigned long long nLoadStart;          // 0x18
};
Manager_C84210* sub_0000000140C088E0();   // 0x0000000140C088E0
extern bool g_0000000141DEBF77;   // 0x0000000141DEBF77
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141C78C13;   // 0x0000000141C78C13
bool sub_000000014075BF80(const char* szName, unsigned int nValue);   // 0x000000014075BF80
void sub_000000014075B530(int nValue);   // 0x000000014075B530
// iblis: differs the same object under the type this unit uses

inline bool IsLegendVisible()
{
    if (g_0000000141DCF25F)
        return true;
    return false;
}

struct WidgetVtbl
{
    void* aSlots[10];
    void (*pfnSetVisible)(Widget* pThis, bool bVisible);   // 0x50
};

struct Panel_140481FD0 : Widget
{
    char unk0x80[0x170 - 0x80];
    Widget* pPlayerInfo;                    // 0x170
    Widget* pPlayButton;                    // 0x178
    Widget* pSecondaryButton;               // 0x180
    char unk0x188[0x2AC - 0x188];
    Point_140481FD0 tLadderIcon;            // 0x2AC
    Point_140481FD0 tClassicIcon;           // 0x2B4
    Point_140481FD0 tHardcoreIcon;          // 0x2BC
};

// Looks up the main menu's parts, shows the online settings button and remembers where the character's icons are.
// 0x0000000140481FD0
void sub_0000000140481FD0(Panel_140481FD0* pPanel)
{
    g_0000000141DEBF77 = false;
    pPanel->pPlayButton = Cast<sub_00000001405FC760>(sub_00000001405F7C10(pPanel, "QuickPlayButton"));
    pPanel->pSecondaryButton = Cast<sub_00000001405FC760>(sub_00000001405F7C10(pPanel, "SecondaryContextButton"));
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
    pPanel->pPlayerInfo = sub_00000001405F7C10(pPanel, "PlayerInfoContainer");
    if (pPanel->pPlayerInfo)
    {
        if (Widget* pIcon = Cast<sub_00000001405FC540>(UI_FindDescendantByName(pPanel->pPlayerInfo, "ClassicIcon")))
            pPanel->tClassicIcon = pIcon->GetPosition();
        if (Widget* pIcon = Cast<sub_00000001405FC540>(UI_FindDescendantByName(pPanel->pPlayerInfo, "LadderIcon")))
            pPanel->tLadderIcon = pIcon->GetPosition();
        if (Widget* pIcon = Cast<sub_00000001405FC540>(UI_FindDescendantByName(pPanel->pPlayerInfo, "HardcoreIcon")))
            pPanel->tHardcoreIcon = pIcon->GetPosition();
    }
    const unsigned long long nNow = GetTime();
    sub_0000000140C088E0()->nLoadStart = nNow;
    if (g_0000000141C78C13)
    {
        sub_000000014075BF80("Tutorial", 0);
        sub_000000014075B530(0);
    }
}
