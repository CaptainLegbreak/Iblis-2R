struct Unit;
Unit* sub_0000000140073B10(int);   // 0x0000000140073B10
extern int g_PlayerIndex;   // 0x0000000141EBE5EC
extern char g_0000000141EBE4B7;   // 0x0000000141EBE4B7

struct Panel_140CD6940;
void sub_0000000140CD7440(Panel_140CD6940* pPanel, Unit* pPlayer);   // 0x0000000140CD7440
void sub_0000000140CD8310(Panel_140CD6940* pPanel, Unit* pPlayer);   // 0x0000000140CD8310
void sub_0000000140CD9030(Panel_140CD6940* pPanel, Unit* pPlayer);   // 0x0000000140CD9030
void sub_0000000140CD96D0(Panel_140CD6940* pPanel, Unit* pPlayer, bool bFirst);   // 0x0000000140CD96D0
void sub_0000000140CD77A0(Panel_140CD6940* pPanel, Unit* pPlayer);   // 0x0000000140CD77A0
void sub_0000000140CD7DE0(Panel_140CD6940* pPanel, Unit* pPlayer);   // 0x0000000140CD7DE0
void sub_0000000140CD7000(Panel_140CD6940* pPanel);   // 0x0000000140CD7000

struct Widget_140CD6940
{
    virtual void slot0();
    virtual void slot1();
    virtual void Update();
    unsigned char _unk0x08[0x48];
    bool bVisible;                          // 0x50
    unsigned char _unk0x51[0x07];
    Widget_140CD6940** ppChildren;          // 0x58
    unsigned long long nChildren;           // 0x60
};

struct Panel_140CD6940 : Widget_140CD6940
{
    void sub_0000000140CD6940();
};

// Refreshes the panel's sections from the local player (when there is one), the HD-only part, then the visible
// children.
// 0x0000000140CD6940
void Panel_140CD6940::sub_0000000140CD6940()
{
    Unit* pPlayer = sub_0000000140073B10(g_PlayerIndex);
    if (pPlayer)
    {
        sub_0000000140CD7440(this, pPlayer);
        sub_0000000140CD8310(this, pPlayer);
        sub_0000000140CD9030(this, pPlayer);
        sub_0000000140CD96D0(this, pPlayer, true);
        sub_0000000140CD96D0(this, pPlayer, false);
        sub_0000000140CD77A0(this, pPlayer);
        sub_0000000140CD7DE0(this, pPlayer);
    }
    if (g_0000000141EBE4B7)
        sub_0000000140CD7000(this);
    if (bVisible)
    {
        Widget_140CD6940** ppEnd = ppChildren + nChildren;
        for (Widget_140CD6940** ppChild = ppChildren; ppChild != ppEnd; ++ppChild)
        {
            if ((*ppChild)->bVisible)
                (*ppChild)->Update();
        }
    }
}
