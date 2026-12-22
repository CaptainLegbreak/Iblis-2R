#include <algorithm>

struct View_14068AA30
{
    const char* text;                       // 0x00
    unsigned long long size;                // 0x08

    template <unsigned long long N>
    View_14068AA30(const char (&szText)[N]) : text(szText), size(N - 1) {}
};
struct Widget_14068AA30
{
    char unk0x00[0x7D8];
    unsigned char bVisible[0x10];           // 0x7D8
    int count;                              // 0x7E8
    int nSelected;                          // 0x7EC
};
struct Character_140C02A10
{
    char unk0x00[0x122];
    unsigned short nType;                   // 0x122
    unsigned char nLevel;                   // 0x124
};
struct Object_1404DE8B0
{
    char unk0x00[0x188];
    Widget_14068AA30* pTabs;                // 0x188
};
Character_140C02A10* sub_00000001404C9460();   // 0x00000001404C9460
bool sub_0000000140C034C0(unsigned short nType, unsigned char nLevel);   // 0x0000000140C034C0
void sub_000000014068A980(Widget_14068AA30* pTabs);   // 0x000000014068A980
void sub_000000014068A5E0(Widget_14068AA30* pTabs, int nIndex);   // 0x000000014068A5E0
long long sub_000000014068AA30(Widget_14068AA30* pTabs, const View_14068AA30* pName);   // 0x000000014068AA30
void sub_000000014068A790(Widget_14068AA30* pTabs, const View_14068AA30* pName);   // 0x000000014068A790
void sub_00000001404DE670(Object_1404DE8B0* pThis);   // 0x00000001404DE670

struct OptionalInt_141E15C10
{
    int nValue;                             // 0x00
    bool bHasValue;                         // 0x04
};
extern OptionalInt_141E15C10 g_0000000141E15C10;   // 0x0000000141E15C10

inline int CountVisibleTabs(const Widget_14068AA30* pTabs)
{
    return static_cast<int>(std::count(pTabs->bVisible, pTabs->bVisible + pTabs->count, 1));
}

inline void SelectTab(Widget_14068AA30* pTabs, const View_14068AA30& tName)
{
    sub_000000014068A5E0(pTabs, static_cast<int>(sub_000000014068AA30(pTabs, &tName)));
}

inline void HideTab(Widget_14068AA30* pTabs, const View_14068AA30& tName)
{
    sub_000000014068A790(pTabs, &tName);
}

inline bool SetOptional(OptionalInt_141E15C10& tOptional, int nValue)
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
// 0x00000001404DE8B0
void sub_00000001404DE8B0(Object_1404DE8B0* pThis, int nFilter, bool bRefresh)
{
    if (!pThis->pTabs)
        return;
    Character_140C02A10* pCharacter = sub_00000001404C9460();
    if (sub_0000000140C034C0(pCharacter->nType, pCharacter->nLevel))
    {
        if (CountVisibleTabs(pThis->pTabs) <= 1)
            sub_000000014068A980(pThis->pTabs);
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
            sub_000000014068A5E0(pThis->pTabs, nTab);
        if (SetOptional(g_0000000141E15C10, nFilter) && bRefresh)
            sub_00000001404DE670(pThis);
    }
    else
    {
        Widget_14068AA30* pTabs = pThis->pTabs;
        if (CountVisibleTabs(pTabs) > 1)
        {
            SelectTab(pTabs, "GameListDesecratedFilterNone");
            HideTab(pThis->pTabs, "GameListDesecratedFilterAll");
            HideTab(pThis->pTabs, "GameListDesecratedFilterOnly");
        }
    }
}
