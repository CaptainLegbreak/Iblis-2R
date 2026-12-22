struct UI
{
    char pad0x00[0xB9];
    bool bEnabled;                          // 0xB9
};
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern float g_0000000141EDE590;   // 0x0000000141EDE590

struct Widget_140CF3200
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

struct Panel_140CF3200
{
    char pad000[0x51];
    bool bPending;                          // 0x51
    char pad052[0x168 - 0x52];
    Widget_140CF3200* pButtonA;             // 0x168
    Widget_140CF3200* pButtonB;             // 0x170
    char pad178[0x180 - 0x178];
    Widget_140CF3200* pOverlay;             // 0x180
};

struct Object_140CC84C0;
void sub_000000014066E600(Object_140CC84C0* pPanel);   // 0x000000014066E600

// The UI's enabled flag when there is a UI, otherwise whether the fade value is above zero.
static inline bool IsEnabled_140CF3200()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// 0x0000000140CF3200
void sub_0000000140CF3200(Panel_140CF3200* pPanel, bool bForce)
{
    bool bShow = bForce || IsEnabled_140CF3200();
    if (pPanel->pOverlay)
    {
        pPanel->pOverlay->SetVisible(bShow);
        pPanel->pOverlay->SetEnabled(bShow);
    }
    if (!IsEnabled_140CF3200())
    {
        pPanel->pButtonA->SetVisible(bShow);
        pPanel->pButtonB->SetVisible(bShow);
    }
    if (bForce && pPanel->bPending)
        sub_000000014066E600((Object_140CC84C0*)pPanel);
}
