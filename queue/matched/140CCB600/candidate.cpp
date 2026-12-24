// 0x0000000140CCB600  copies two 16-byte layout boxes from the character options panel, each picking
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
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
WidgetType* sub_0000000140CC9F80();   // 0x0000000140CC9F80
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrapper ignores it

struct Box_140CCB600
{
    int aValues[4];
};

struct OptionsPanel_140CCB600 : Widget
{
    char pad0x08[0x160];
    Box_140CCB600 tNormal;          // 0x168
    Box_140CCB600 tAlternate;       // 0x178
};

struct Source_140CCB600
{
    char pad0x00[0xA88];
    bool bAlternate;                // 0xA88
};

struct Target_140CCB600
{
    char pad0x00[0xBC];
    Box_140CCB600 tBox;             // 0xBC
};

struct Owner_140CCB600
{
    char pad0x00[0x08];
    Source_140CCB600* pFirstSource;     // 0x08
    Source_140CCB600* pSecondSource;    // 0x10
    char pad0x18[0x08];
    Target_140CCB600* pFirstTarget;     // 0x20
    Target_140CCB600* pSecondTarget;    // 0x28
};

template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CCB600(const char* szName)
{
    Widget* pChild = sub_0000000140620140(g_0000000141E076A8, szName);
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

// 0x0000000140CCB600
void sub_0000000140CCB600(Owner_140CCB600* pOwner)
{
    if (!g_0000000141E076A8)
        return;
    OptionsPanel_140CCB600* pPanel = static_cast<OptionsPanel_140CCB600*>(FindTyped_140CCB600<sub_0000000140CC9F80>("CharacterOptionsPanel"));
    if (!pPanel)
        return;
    pOwner->pFirstTarget->tBox = pOwner->pFirstSource->bAlternate ? pPanel->tAlternate : pPanel->tNormal;
    pOwner->pSecondTarget->tBox = pOwner->pSecondSource->bAlternate ? pPanel->tAlternate : pPanel->tNormal;
}
