struct WidgetClass140D0AD30
{
    char pUnused00[0x10];
    WidgetClass140D0AD30* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140D0AD30* GetClass();
};
struct D2Object140D33A80Strc;
// Two functions carry this name in the tree; the one that looks among a panel's own children stands in a namespace here.
namespace Panel {
void* UI_FindDescendantByName(D2Object140D33A80Strc*, const char*); // 0x140667550
}
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetClass140D0AD30* sub_0000000140672D80();   // 0x0000000140672D80
// iblis: differs returns the class descriptor this cast checks against
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// A text widget: its text at +0x88.
struct TextWidget_140CD63E0 : Widget
{
    char pad08[0x88 - 0x08];
    const char* pText;                      // 0x88
    unsigned long long nLength;             // 0x90
};

struct String_140CD63E0
{
    char aData[0x28];
};

struct Panel_140CD63E0
{
    char pad000[0x1E8];
    String_140CD63E0 tLeftTooltip;          // 0x1E8
    String_140CD63E0 tRightTooltip;         // 0x210
};

// Returns the widget only when its class is (or derives from) the text widget class.
static __forceinline TextWidget_140CD63E0* AsText_140CD63E0(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140D0AD30* pWanted = sub_0000000140672D80();
        for (WidgetClass140D0AD30* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return (TextWidget_140CD63E0*)pWidget;
        }
    }
    return 0;
}

static __forceinline void CopyTooltip_140CD63E0(Panel_140CD63E0* pPanel, const char* szName, String_140CD63E0* pString)
{
    Widget* pStats = (Widget*)Panel::UI_FindDescendantByName((D2Object140D33A80Strc*)pPanel, szName);
    if (pStats)
    {
        TextWidget_140CD63E0* pTooltip = AsText_140CD63E0(UI_FindDescendantByName(pStats, "Tooltip"));
        if (pTooltip)
            ((String_140035890*)pString)->assign(pTooltip->pText, pTooltip->nLength);
    }
}

// Copies the text of the "Tooltip" child of the left and the right skill stats into the panel's two strings.
// 0x0000000140CD63E0
void sub_0000000140CD63E0(Panel_140CD63E0* pPanel)
{
    CopyTooltip_140CD63E0(pPanel, "LeftSkillStats", &pPanel->tLeftTooltip);
    CopyTooltip_140CD63E0(pPanel, "RightSkillStats", &pPanel->tRightTooltip);
}
