#include <algorithm>

struct View_14061B040
{
    const char* text;                       // 0x00
    unsigned long long size;                // 0x08

    template <unsigned long long N>
    View_14061B040(const char (&szText)[N]) : text(szText), size(N - 1) {}
};
struct Widget_14061B040
{
    char unk0x00[0x7D8];
    unsigned char bVisible[0x10];           // 0x7D8
    int count;                              // 0x7E8
    int nSelected;                          // 0x7EC
};
struct Character_140B87E20
{
    char unk0x00[0x122];
    unsigned short nType;                   // 0x122
    unsigned char nLevel;                   // 0x124
};
struct Object_1404920D0
{
    char unk0x00[0x188];
    Widget_14061B040* pTabs;                // 0x188
};
Character_140B87E20* sub_000000014047D030();   // 0x000000014047D030
bool sub_0000000140B888E0(unsigned short nType, unsigned char nLevel);   // 0x0000000140B888E0
void sub_000000014061AF90(Widget_14061B040* pTabs);   // 0x000000014061AF90
void sub_000000014061ABF0(Widget_14061B040* pTabs, int nIndex);   // 0x000000014061ABF0
long long sub_000000014061B040(Widget_14061B040* pTabs, const View_14061B040* pName);   // 0x000000014061B040
void sub_000000014061ADA0(Widget_14061B040* pTabs, const View_14061B040* pName);   // 0x000000014061ADA0
void sub_0000000140491E90(Object_1404920D0* pThis);   // 0x0000000140491E90

struct OptionalInt_141D26990
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};
extern OptionalInt_141D26990 g_0000000141D26990;   // 0x0000000141D26990

inline int CountVisibleTabs(const Widget_14061B040* pTabs)
{
    return static_cast<int>(std::count(pTabs->bVisible, pTabs->bVisible + pTabs->count, 1));
}

inline void SelectTab(Widget_14061B040* pTabs, const View_14061B040& tName)
{
    sub_000000014061ABF0(pTabs, static_cast<int>(sub_000000014061B040(pTabs, &tName)));
}

inline void HideTab(Widget_14061B040* pTabs, const View_14061B040& tName)
{
    sub_000000014061ADA0(pTabs, &tName);
}

inline bool SetOptional(OptionalInt_141D26990& tOptional, int nValue)
{
    if (tOptional.bHasValue)
    {
        if (tOptional.nValue == nValue)
            return false;
    }
    else
    {
        tOptional.bHasValue = true;
    }
    tOptional.nValue = nValue;
    return true;
}

// Shows the tabs that filter the game list by terror zones, or only the first of them for a character that can't join those.
// 0x00000001404920D0
void sub_00000001404920D0(Object_1404920D0* pThis, int nFilter, bool bRefresh)
{
    if (!pThis->pTabs)
        return;
    Character_140B87E20* pCharacter = sub_000000014047D030();
    if (sub_0000000140B888E0(pCharacter->nType, pCharacter->nLevel))
    {
        if (CountVisibleTabs(pThis->pTabs) <= 1)
            sub_000000014061AF90(pThis->pTabs);
        int nTab = 0;
        switch (nFilter)
        {
        case 0:
            break;
        case 1:
            nTab = 2;
            break;
        default:
            nTab = 1;
            break;
        }
        if (nTab != pThis->pTabs->nSelected)
            sub_000000014061ABF0(pThis->pTabs, nTab);
        if (SetOptional(g_0000000141D26990, nFilter) && bRefresh)
            sub_0000000140491E90(pThis);
    }
    else
    {
        Widget_14061B040* pTabs = pThis->pTabs;
        if (CountVisibleTabs(pTabs) > 1)
        {
            SelectTab(pTabs, "GameListDesecratedFilterNone");
            HideTab(pThis->pTabs, "GameListDesecratedFilterAll");
            HideTab(pThis->pTabs, "GameListDesecratedFilterOnly");
        }
    }
}
