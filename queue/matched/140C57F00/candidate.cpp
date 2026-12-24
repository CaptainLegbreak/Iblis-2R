struct WidgetClass140C887D0
{
    char pUnused00[0x10];
    WidgetClass140C887D0* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140C887D0* GetClass();
};
struct D2Object140CB0CD0Strc;
// Two functions carry this name in the tree; the one that looks among a panel's own children stands in a namespace here.
namespace Panel {
void* UI_FindDescendantByName(D2Object140CB0CD0Strc*, const char*); // 0x1405F7C10
}
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetClass140C887D0* sub_00000001406034D0();   // 0x00000001406034D0
// iblis: differs returns the class descriptor this cast checks against
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// A text widget: its text at +0x88.
struct TextWidget_140C57F00 : Widget
{
    char pad08[0x88 - 0x08];
    const char* pText;                      // 0x88
    unsigned long long nLength;             // 0x90
};

struct String_140C57F00
{
    char aData[0x28];
};

struct Panel_140C57F00
{
    char pad000[0x1E8];
    String_140C57F00 tLeftTooltip;          // 0x1E8
    String_140C57F00 tRightTooltip;         // 0x210
};

// Returns the widget only when its class is (or derives from) the text widget class.
static __forceinline TextWidget_140C57F00* AsText_140C57F00(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140C887D0* pWanted = sub_00000001406034D0();
        for (WidgetClass140C887D0* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return (TextWidget_140C57F00*)pWidget;
        }
    }
    return 0;
}

static __forceinline void CopyTooltip_140C57F00(Panel_140C57F00* pPanel, const char* szName, String_140C57F00* pString)
{
    Widget* pStats = (Widget*)Panel::UI_FindDescendantByName((D2Object140CB0CD0Strc*)pPanel, szName);
    if (pStats)
    {
        TextWidget_140C57F00* pTooltip = AsText_140C57F00(UI_FindDescendantByName(pStats, "Tooltip"));
        if (pTooltip)
            ((String_1400357E0*)pString)->assign(pTooltip->pText, pTooltip->nLength);
    }
}

// Copies the text of the "Tooltip" child of the left and the right skill stats into the panel's two strings.
// 0x0000000140C57F00
void sub_0000000140C57F00(Panel_140C57F00* pPanel)
{
    CopyTooltip_140C57F00(pPanel, "LeftSkillStats", &pPanel->tLeftTooltip);
    CopyTooltip_140C57F00(pPanel, "RightSkillStats", &pPanel->tRightTooltip);
}
