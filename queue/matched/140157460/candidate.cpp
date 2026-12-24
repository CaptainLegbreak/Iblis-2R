// Per-frame refresh of the loading screen: while loading (states 5 to 8) and not suppressed, shows the progress
// bar's fraction and refreshes its two widgets; records whether input is free; then updates each visible child.
struct FillPanel_1406056C0;
struct FillPanel_1406056C0
{
    void SetFill(float fNewFill);   // 0x00000001406056C0
};
static int g_0000000141C7909C;   // 0x0000000141C7909C
static bool g_0000000141DEBDE3;   // 0x0000000141DEBDE3
static int g_0000000141DEAC90;   // 0x0000000141DEAC90
static bool g_0000000141DEF18F;   // 0x0000000141DEF18F
static int g_0000000141E0CEE8;   // 0x0000000141E0CEE8
struct Widget_140157460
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
    virtual void SetVisible(bool bVisible);     // 0x48
    virtual void SetEnabled(bool bEnabled);     // 0x50
};
struct Child_140157460
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();                      // 0x10
    char aUnk08[0x48];
    bool bVisible;                              // 0x50
};
struct Screen_140157460
{
    char aUnk000[0x50];
    bool bVisible;                              // 0x050
    char aUnk051[0x7];
    Child_140157460** ppChildren;               // 0x058
    unsigned long long nChildren;               // 0x060
    char aUnk068[0x108];
    Widget_140157460* pBar;                     // 0x170
    Widget_140157460* pLabel;                   // 0x178
};
// 0x0000000140157460
void sub_0000000140157460(Screen_140157460* pThis)
{
    if (static_cast<unsigned int>(g_0000000141C7909C - 5) <= 3 && !g_0000000141DEBDE3 && pThis->pBar)
    {
        (reinterpret_cast<FillPanel_1406056C0*>(pThis->pBar))->SetFill(static_cast<float>(g_0000000141DEAC90) / 255.0f);
        pThis->pBar->SetVisible(true);
        pThis->pBar->SetEnabled(true);
        if (pThis->pLabel)
        {
            pThis->pLabel->SetVisible(true);
            pThis->pLabel->SetEnabled(true);
        }
    }
    g_0000000141E0CEE8 = g_0000000141DEF18F == 0;
    if (pThis->bVisible)
    {
        for (Child_140157460** pp = pThis->ppChildren, **ppEnd = pThis->ppChildren + pThis->nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Update();
        }
    }
}
