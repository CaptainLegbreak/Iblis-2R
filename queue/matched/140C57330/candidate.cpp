struct Position
{
    int x;
    int y;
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
    virtual void SetEnabled(bool bEnabled);   // 0x48
    virtual void SetVisible(bool bVisible);   // 0x50

    const char* name;                     // 0x08
    char aUnk10[0x58 - 0x10];
    Widget** begin;                    // 0x58
    unsigned long long count;           // 0x60
    char aUnk68[8];
    Position tPosition;                     // 0x70
};

struct PausePanel : Widget
{
    char aUnk78[0x1A0 - 0x78];
    Position tLogoPosition;                 // 0x1A0
    Widget* p1A8;                           // 0x1A8
    Widget* p1B0;                           // 0x1B0

    void sub_0000000140C57330(bool bVisible);
};

struct Kind_140476A80 { char aData[0xA8]; };
extern Kind_140476A80 g_0000000141D3AA98[];   // 0x0000000141D3AA98
extern int g_0000000141CF2414;   // 0x0000000141CF2414
extern int g_0000000141C7909C;   // 0x0000000141C7909C
unsigned int sub_0000000140476A80(Kind_140476A80* pKind);   // 0x0000000140476A80

inline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}

__forceinline bool FindChild(const Widget* pWidget, const char* name, Widget** ppFound)
{
    Widget** ppEnd = pWidget->begin + pWidget->count;
    for (Widget** ppChild = pWidget->begin; ppChild != ppEnd; ++ppChild)
    {
        Widget* pChild = *ppChild;
        if (IsSameName(pChild->name, name))
        {
            *ppFound = pChild;
            return true;
        }
    }
    return false;
}

__forceinline Widget* GetChild(const Widget* pWidget, const char* name)
{
    Widget* pFound;
    if (FindChild(pWidget, name, &pFound))
        return pFound;
    return nullptr;
}

inline void SetPosition(Widget* pWidget, Position tPosition)
{
    pWidget->tPosition.x = tPosition.x;
    pWidget->tPosition.y = tPosition.y;
}

// Shows or hides the pause panel's children. When the flag at 0x141C7909C is set, the caption is hidden and the logo moved,
// and the two last buttons show only for the language kind 4.
// 0x0000000140C57330
void PausePanel::sub_0000000140C57330(bool bVisible)
{
    Widget** ppEnd = begin + count;
    for (Widget** ppChild = begin; ppChild != ppEnd; ++ppChild)
        (*ppChild)->SetVisible(bVisible);
    if (g_0000000141C7909C)
    {
        if (Widget* pText = GetChild(this, "PauseText"))
        {
            pText->SetEnabled(false);
            pText->SetVisible(false);
        }
        if (Widget* pLogo = GetChild(this, "LogoWidget"))
            SetPosition(pLogo, tLogoPosition);
    }
    Widget* pFirst = p1A8;
    if (pFirst && p1B0)
    {
        const bool bShow = sub_0000000140476A80(&g_0000000141D3AA98[(unsigned int)g_0000000141CF2414]) == 4;
        pFirst->SetEnabled(bShow);
        p1A8->SetVisible(bShow);
        p1B0->SetEnabled(bShow);
        p1B0->SetVisible(bShow);
    }
}
