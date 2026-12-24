struct UI
{
    char pad0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern float g_0000000141DEF328;   // 0x0000000141DEF328

struct Widget_140C72830
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void SetEnabled(bool bEnabled);  // 0x48
    virtual void SetVisible(bool bVisible);  // 0x50
};

struct Panel_140C72830
{
    char pad000[0x51];
    bool bPending;                          // 0x51
    char pad052[0x168 - 0x52];
    Widget_140C72830* pButtonA;             // 0x168
    Widget_140C72830* pButtonB;             // 0x170
    char pad178[0x180 - 0x178];
    Widget_140C72830* pOverlay;             // 0x180
};

struct Object_140C4D2B0;
void sub_00000001405FECC0(Object_140C4D2B0* pPanel);   // 0x00000001405FECC0

// The UI's enabled flag when there is a UI, otherwise whether the fade value is above zero.
static inline bool IsEnabled_140C72830()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// 0x0000000140C72830
void sub_0000000140C72830(Panel_140C72830* pPanel, bool bForce)
{
    bool bShow = bForce || IsEnabled_140C72830();
    if (pPanel->pOverlay)
    {
        pPanel->pOverlay->SetVisible(bShow);
        pPanel->pOverlay->SetEnabled(bShow);
    }
    if (!IsEnabled_140C72830())
    {
        pPanel->pButtonA->SetVisible(bShow);
        pPanel->pButtonB->SetVisible(bShow);
    }
    if (bForce && pPanel->bPending)
        sub_00000001405FECC0((Object_140C4D2B0*)pPanel);
}
