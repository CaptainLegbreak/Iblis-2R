// 0x0000000140D4F390  copies two 16-byte layout boxes from the character options panel, each picking
// the panel's alternate box when the matching source's flag is set.

struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
WidgetType* sub_0000000140D4DD00();   // 0x0000000140D4DD00
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it

extern const char g_000000014179E810[];   // 0x000000014179E810

struct Box_140D4F390
{
    int aValues[4];
};

struct OptionsPanel_140D4F390 : Widget
{
    char pad0x08[0x160];
    Box_140D4F390 tNormal;          // 0x168
    Box_140D4F390 tAlternate;       // 0x178
};

struct Source_140D4F390
{
    char pad0x00[0xA88];
    bool bAlternate;                // 0xA88
};

struct Target_140D4F390
{
    char pad0x00[0xBC];
    Box_140D4F390 tBox;             // 0xBC
};

struct Owner_140D4F390
{
    char pad0x00[0x08];
    Source_140D4F390* pFirstSource;     // 0x08
    Source_140D4F390* pSecondSource;    // 0x10
    char pad0x18[0x08];
    Target_140D4F390* pFirstTarget;     // 0x20
    Target_140D4F390* pSecondTarget;    // 0x28
};

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140D4F390(const char* szName)
{
    Widget* pChild = sub_000000014068FC60(g_0000000141EF6910, szName);
    if (pChild)
    {
        WidgetType* pExpected = pfnType();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140D4F390
void sub_0000000140D4F390(Owner_140D4F390* pOwner)
{
    if (!g_0000000141EF6910)
        return;
    OptionsPanel_140D4F390* pPanel = static_cast<OptionsPanel_140D4F390*>(FindTyped_140D4F390<sub_0000000140D4DD00>(g_000000014179E810));
    if (!pPanel)
        return;
    pOwner->pFirstTarget->tBox = pOwner->pFirstSource->bAlternate ? pPanel->tAlternate : pPanel->tNormal;
    pOwner->pSecondTarget->tBox = pOwner->pSecondSource->bAlternate ? pPanel->tAlternate : pPanel->tNormal;
}
