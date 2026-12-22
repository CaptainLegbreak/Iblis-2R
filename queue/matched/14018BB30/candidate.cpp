// Per-frame refresh of the loading screen: while loading (states 5 to 8) and not suppressed, shows the progress
// bar's fraction and refreshes its two widgets; records whether input is free; then updates each visible child.
struct ProgressBar_1401F23D0;
void sub_0000000140674F70(ProgressBar_1401F23D0* pBar, float fFraction);   // 0x0000000140674F70
static int g_0000000141D68240;   // 0x0000000141D68240
static bool g_0000000141EDB053;   // 0x0000000141EDB053
static int g_0000000141ED9F30;   // 0x0000000141ED9F30
static bool g_0000000141EDE58A;   // 0x0000000141EDE58A
static int g_0000000141EFC158;   // 0x0000000141EFC158
struct Widget_14018BB30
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
struct Child_14018BB30
{
    virtual void Slot00();
    virtual void Slot08();
    virtual void Update();                      // 0x10
    char aUnk08[0x48];
    bool bVisible;                              // 0x50
};
struct Screen_14018BB30
{
    char aUnk000[0x50];
    bool bVisible;                              // 0x050
    char aUnk051[0x7];
    Child_14018BB30** ppChildren;               // 0x058
    unsigned long long nChildren;               // 0x060
    char aUnk068[0x108];
    Widget_14018BB30* pBar;                     // 0x170
    Widget_14018BB30* pLabel;                   // 0x178
};
// 0x000000014018BB30
void sub_000000014018BB30(Screen_14018BB30* pThis)
{
    if (static_cast<unsigned int>(g_0000000141D68240 - 5) <= 3 && !g_0000000141EDB053 && pThis->pBar)
    {
        sub_0000000140674F70(reinterpret_cast<ProgressBar_1401F23D0*>(pThis->pBar), static_cast<float>(g_0000000141ED9F30) / 255.0f);
        pThis->pBar->SetVisible(true);
        pThis->pBar->SetEnabled(true);
        if (pThis->pLabel)
        {
            pThis->pLabel->SetVisible(true);
            pThis->pLabel->SetEnabled(true);
        }
    }
    g_0000000141EFC158 = g_0000000141EDE58A == 0;
    if (pThis->bVisible)
    {
        for (Child_14018BB30** pp = pThis->ppChildren, **ppEnd = pThis->ppChildren + pThis->nChildren; pp != ppEnd; ++pp)
        {
            if ((*pp)->bVisible)
                (*pp)->Update();
        }
    }
}
