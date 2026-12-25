// iblis: std:c++17
typedef unsigned char uint8_t;

struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};
struct Widget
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
    virtual void SetVisible(bool bVisible); // +0x48
    virtual void SetEnabled(bool bEnabled); // +0x50
    virtual WidgetType* type();             // +0x58

    char pad08[0x94 - 0x08];
    float fAlpha;                           // 0x94
};
// A row of tabs, each with a label and a badge.
struct TabBar_1405FB840 : Widget
{
    char pad98[0xDC4 - 0x98];
    int nSelected;                          // 0xDC4
    Widget* apTabs[8];                      // 0xDC8
    Widget* apLabels[8];                    // 0xE08
    Widget* apBadges[8];                    // 0xE48
    bool abTabVisible[8];                   // 0xE88
    bool abBadgeVisible[8];                 // 0xE90

    __forceinline void SetBadgeVisible(int nTab, bool bVisible)
    {
        abBadgeVisible[nTab] = bVisible;
        if (Widget* pBadge = apBadges[nTab])
        {
            const bool bShow = abTabVisible[nTab] && abBadgeVisible[nTab];
            pBadge->fAlpha = 1.0f;
            pBadge->SetVisible(bShow);
            pBadge->SetEnabled(bShow);
        }
    }
};
struct BankPanel : Widget
{
    char pad98[0x240 - 0x98];
    float fFlashTime;                       // 0x240
    int nFlashes;                           // 0x244
    char pad248[0x08];
    unsigned long long nFlashStart;         // 0x250
    unsigned long long nFlashEnd;           // 0x258
    uint8_t nFlashTab;                      // 0x260
    char pad261[0x07];
    unsigned long long n268;                // 0x268
    bool bFlashing;                         // 0x270
};

extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(long long* pCount);
typedef long long (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860;   // 0x0000000141C2D860

Widget* sub_00000001401A98F0();   // 0x00000001401A98F0
uint8_t sub_00000001401A79E0(Widget* pRoot);   // 0x00000001401A79E0
// iblis: differs the result is the number of a tab, compared with other tabs here
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405F8B00();   // 0x00000001405F8B00

__forceinline unsigned long long TIME_GetNanoseconds()
{
    long long nCounter;
    QueryPerformanceCounter(&nCounter);
    const unsigned long long nTicks = nCounter;
    const unsigned long long nFrequency = g_0000000141C2D860();
    const struct { unsigned long long v; } nWhole = { nTicks / nFrequency };
    const unsigned long long nPart = nTicks % nFrequency;
    return nWhole.v * 1000000000 + nPart * 1000000000 / nFrequency;
}

__forceinline unsigned long long BankPanel_GetFlashTime(const BankPanel* pPanel)
{
    return static_cast<unsigned long long>(pPanel->fFlashTime * 1000000000.0) * 2 * pPanel->nFlashes;
}
// Lets the badge of a stash tab flash, unless the tab is the one that shows or flashes already.
// 0x00000001401A7A50
void sub_00000001401A7A50(uint8_t nPage)
{
    BankPanel* pPanel = static_cast<BankPanel*>(sub_00000001401A98F0());
    if (!pPanel)
        return;
    uint8_t nTab;
    switch (nPage)
    {
    case 1:
        nTab = 2;
        break;
    case 2:
        nTab = 3;
        break;
    case 3:
        nTab = 4;
        break;
    default:
        return;
    }
    if (nTab == sub_00000001401A79E0(pPanel) || nTab == pPanel->nFlashTab)
        return;
    pPanel->nFlashTab = nTab;
    pPanel->nFlashStart = TIME_GetNanoseconds();
    pPanel->nFlashEnd = pPanel->nFlashStart + BankPanel_GetFlashTime(pPanel);
    pPanel->bFlashing = true;
    pPanel->n268 = 0;
    Widget* pChild = UI_FindDescendantByName(pPanel, "BankTabs");
    if (!pChild)
        return;
    WidgetType* pWanted = sub_00000001405F8B00();
    for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
    {
        if (pType == pWanted)
        {
            TabBar_1405FB840* pTabs = static_cast<TabBar_1405FB840*>(pChild);
            for (uint8_t i = 0; i < 5; ++i)
                pTabs->SetBadgeVisible(i, i == pPanel->nFlashTab);
            return;
        }
    }
}
