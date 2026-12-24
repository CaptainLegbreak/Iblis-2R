struct Settings_140C3D8E0
{
    char pad00[0x5C];
    unsigned char n5C;                      // 0x5C
};
extern Settings_140C3D8E0* g_0000000141D22448;   // 0x0000000141D22448
bool sub_000000014007D670();   // 0x000000014007D670

struct Rect_140C3D8E0
{
    Rect_140C3D8E0() : nX(0), nY(0) {}
    int nX;                                 // 0x00
    int nY;                                 // 0x04
    int nWidth;                             // 0x08
    int nHeight;                            // 0x0C
};

struct Widget_140C3D8E0
{
    char pad00[0x48];
    float f48;                              // 0x48
    float f4C;                              // 0x4C
    char pad50[0x52 - 0x50];
    bool b52;                               // 0x52
    char pad53[0x70 - 0x53];
    Rect_140C3D8E0 tRect;                   // 0x70

    Rect_140C3D8E0 GetRect() const
    {
        if (b52)
            return Rect_140C3D8E0();
        return tRect;
    }
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget_140C3D8E0* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140

struct Panel_140C3D8E0
{
    char pad000[0x1A0];
    int nOffsetX;                           // 0x1A0
    int nOffsetY;                           // 0x1A4
    Widget_140C3D8E0* pWidget;              // 0x1A8
    void* p1B0;                             // 0x1B0
};

void sub_0000000140605FC0(Panel_140C3D8E0* pPanel);   // 0x0000000140605FC0
void sub_0000000140C76980(void* pObject, int nValue);   // 0x0000000140C76980

extern bool g_0000000141DCF25F;   // 0x0000000141DCF25F
extern bool g_0000000141DEBB2C;   // 0x0000000141DEBB2C
extern bool g_0000000141DEBB2D;   // 0x0000000141DEBB2D
extern bool g_0000000141DBBC24;   // 0x0000000141DBBC24
extern int g_0000000141DBBC20;    // 0x0000000141DBBC20

inline Settings_140C3D8E0* GetSettings()
{
    if (!g_0000000141D22448)
        sub_000000014007D670();
    return g_0000000141D22448;
}

inline bool IsClassic()
{
    Settings_140C3D8E0* pSettings = GetSettings();
    if (!pSettings)
        return false;
    return pSettings->n5C == 1;
}

// Lines the panel's widget up with the quest log panel (the classic or the expansion one), offset by the panel's
// offsets and with its scale, then refreshes the panel.
// 0x0000000140C3D8E0
void sub_0000000140C3D8E0(Panel_140C3D8E0* pPanel)
{
    if (g_0000000141DCF25F)
    {
        g_0000000141DEBB2D = false;
        g_0000000141DEBB2C = false;
    }
    const char* szName = IsClassic() ? "QuestLogPanelOriginal" : "QuestLogPanelExpansion";
    Widget_140C3D8E0* pQuestLog = g_0000000141E076A8 ? sub_0000000140620140(g_0000000141E076A8, szName) : 0;
    if (pQuestLog && pPanel->pWidget)
    {
        Rect_140C3D8E0 tRect = pQuestLog->GetRect();
        Widget_140C3D8E0* pWidget = pPanel->pWidget;
        int nX = tRect.nX + pPanel->nOffsetX;
        pWidget->tRect.nY = tRect.nY + pPanel->nOffsetY;
        pWidget->tRect.nX = nX;
        pPanel->pWidget->f48 = pQuestLog->f48;
        pPanel->pWidget->f4C = pQuestLog->f4C;
    }
    sub_0000000140605FC0(pPanel);
    if (g_0000000141DBBC24 && pPanel->p1B0)
        sub_0000000140C76980(pPanel->p1B0, g_0000000141DBBC20);
}
