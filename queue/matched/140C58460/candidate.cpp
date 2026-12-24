struct Unit;
Unit* sub_000000014006B290(int);   // 0x000000014006B290
extern int g_PlayerIndex;   // 0x0000000141DD2314
extern char g_0000000141DCF25F;   // 0x0000000141DCF25F

struct Panel_140C58460;
void sub_0000000140C58DB0(Panel_140C58460* pPanel, Unit* pPlayer);   // 0x0000000140C58DB0
void sub_0000000140C59C80(Panel_140C58460* pPanel, Unit* pPlayer);   // 0x0000000140C59C80
void sub_0000000140C5A9A0(Panel_140C58460* pPanel, Unit* pPlayer);   // 0x0000000140C5A9A0
void sub_0000000140C5B060(Panel_140C58460* pPanel, Unit* pPlayer, bool bFirst);   // 0x0000000140C5B060
void sub_0000000140C59110(Panel_140C58460* pPanel, Unit* pPlayer);   // 0x0000000140C59110
void sub_0000000140C59750(Panel_140C58460* pPanel, Unit* pPlayer);   // 0x0000000140C59750
void sub_0000000140C58970(Panel_140C58460* pPanel);   // 0x0000000140C58970

struct Widget_140C58460
{
    virtual void slot0();
    virtual void slot1();
    virtual void Update();
    unsigned char _unk0x08[0x48];
    bool bVisible;                          // 0x50
    unsigned char _unk0x51[0x07];
    Widget_140C58460** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};

struct Panel_140C58460 : Widget_140C58460
{
    void sub_0000000140C58460();
};

// Refreshes the panel's sections from the local player (when there is one), the HD-only part, then the visible
// children.
// 0x0000000140C58460
void Panel_140C58460::sub_0000000140C58460()
{
    Unit* pPlayer = sub_000000014006B290(g_PlayerIndex);
    if (pPlayer)
    {
        sub_0000000140C58DB0(this, pPlayer);
        sub_0000000140C59C80(this, pPlayer);
        sub_0000000140C5A9A0(this, pPlayer);
        sub_0000000140C5B060(this, pPlayer, true);
        sub_0000000140C5B060(this, pPlayer, false);
        sub_0000000140C59110(this, pPlayer);
        sub_0000000140C59750(this, pPlayer);
    }
    if (g_0000000141DCF25F)
        sub_0000000140C58970(this);
    if (bVisible)
    {
        Widget_140C58460** ppEnd = ppChildren + nChildren;
        for (Widget_140C58460** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Update();
        }
    }
}
