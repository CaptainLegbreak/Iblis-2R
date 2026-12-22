struct Settings_140CB8B10
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_140CB8B10* g_0000000141E11688;   // 0x0000000141E11688
bool sub_000000014008C7B0();   // 0x000000014008C7B0

struct Rect_140CB8B10
{
    Rect_140CB8B10() : nX(0), nY(0) {}
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Widget_140CB8B10
{
    char pad00[0x48];
    float f48;                              // 0x48
    float f4C;                              // 0x4C
    char pad50[0x52 - 0x50];
    bool b52;                               // 0x52
    char pad53[0x70 - 0x53];
    Rect_140CB8B10 tRect;                   // 0x70

    Rect_140CB8B10 GetRect() const
    {
        if (b52)
            return Rect_140CB8B10();
        return tRect;
    }
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget_140CB8B10* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60

struct Panel_140CB8B10
{
    char pad000[0x1A0];
    int nOffsetX;                           // 0x1A0
    int nOffsetY;                           // 0x1A4
    Widget_140CB8B10* pWidget;              // 0x1A8
    void* p1B0;                             // 0x1B0
};

void sub_0000000140675870(Panel_140CB8B10* pPanel);   // 0x0000000140675870
void sub_0000000140CF9730(void* pObject, int nValue);   // 0x0000000140CF9730

extern bool g_0000000141EBE4B7;   // 0x0000000141EBE4B7
extern bool g_0000000141EDADCC;   // 0x0000000141EDADCC
extern bool g_0000000141EDADCD;   // 0x0000000141EDADCD
extern bool g_0000000141EAAFFC;   // 0x0000000141EAAFFC
extern int g_0000000141EAAFF8;    // 0x0000000141EAAFF8

inline Settings_140CB8B10* GetSettings()
{
    if (!g_0000000141E11688)
        sub_000000014008C7B0();
    return g_0000000141E11688;
}

inline bool IsClassic()
{
    Settings_140CB8B10* pSettings = GetSettings();
    if (!pSettings)
        return false;
    return pSettings->n5C == 1;
}

// Lines the panel's widget up with the quest log panel (the classic or the expansion one), offset by the panel's
// offsets and with its scale, then refreshes the panel.
// 0x0000000140CB8B10
void sub_0000000140CB8B10(Panel_140CB8B10* pPanel)
{
    if (g_0000000141EBE4B7)
    {
        g_0000000141EDADCD = false;
        g_0000000141EDADCC = false;
    }
    const char* szName = IsClassic() ? "QuestLogPanelOriginal" : "QuestLogPanelExpansion";
    Widget_140CB8B10* pQuestLog = g_0000000141EF6910 ? sub_000000014068FC60(g_0000000141EF6910, szName) : 0;
    if (pQuestLog && pPanel->pWidget)
    {
        Rect_140CB8B10 tRect = pQuestLog->GetRect();
        Widget_140CB8B10* pWidget = pPanel->pWidget;
        int nX = tRect.nX + pPanel->nOffsetX;
        pWidget->tRect.nY = tRect.nY + pPanel->nOffsetY;
        pWidget->tRect.nX = nX;
        pPanel->pWidget->f48 = pQuestLog->f48;
        pPanel->pWidget->f4C = pQuestLog->f4C;
    }
    sub_0000000140675870(pPanel);
    if (g_0000000141EAAFFC && pPanel->p1B0)
        sub_0000000140CF9730(pPanel->p1B0, g_0000000141EAAFF8);
}
