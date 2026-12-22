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
WidgetClass140D0AD30* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs returns the class descriptor this cast checks against
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline unsigned long long Length_140CAFE60(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

struct StringView_1401EB9D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401EB9D0() {}
    StringView_1401EB9D0(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50

// A text widget: its text at +0x88.
struct TextWidget_140CAFE60 : Widget
{
    char pad08[0x88 - 0x08];
    char tText[0x1F7 - 0x88];               // 0x88
    bool bTooltip;                          // 0x1F7

    void sub_00000001406770C0();   // 0x00000001406770C0
};

// The game that is waiting to be created, when there is one.
struct Pending_1404D3480
{
    char aValue[0x58];                      // 0x000  starts with the game name
    const char* pPassword;                  // 0x058
    unsigned long long nPassword;           // 0x060
    char aRest[0x120 - 0x68];
    bool bEngaged;                          // 0x120
};

struct Registry_140C062C0
{
    char pad000000[0x5162F0];
    Pending_1404D3480 tPending;             // 0x5162F0
};
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

template <WidgetClass140D0AD30* (*GetWanted)()>
static __forceinline TextWidget_140CAFE60* As(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140D0AD30* pWanted = GetWanted();
        for (WidgetClass140D0AD30* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return (TextWidget_140CAFE60*)pWidget;
        }
    }
    return nullptr;
}

struct PasswordPanel_140CAFE60
{
    char pad000[0x2A8];
    bool bShowPassword;                     // 0x2A8

    void sub_0000000140CAFE60(bool bShow);
};

// Shows the pending game's password in the panel (and its tooltip), or the censored text, and remembers which.
// 0x0000000140CAFE60
void PasswordPanel_140CAFE60::sub_0000000140CAFE60(bool bShow)
{
    Registry_140C062C0* pRegistry = sub_0000000140C062C0();
    if (!pRegistry->tPending.bEngaged)
        return;
    Pending_1404D3480* pPending = &pRegistry->tPending;
    TextWidget_140CAFE60* pText = As<sub_0000000140675C90>((Widget*)Panel::UI_FindDescendantByName((D2Object140D33A80Strc*)this, "PasswordText"));
    if (pText)
    {
        if (bShow)
        {
            sub_0000000140069E00(pText->tText, pPending->pPassword, pPending->nPassword);
            pText->sub_00000001406770C0();
            TextWidget_140CAFE60* pTooltip = As<sub_0000000140672D80>(UI_FindDescendantByName((Widget*)this, "GamePasswordTooltip"));
            if (pText->bTooltip && pTooltip)
                sub_0000000140069E00(pTooltip->tText, pPending->pPassword, pPending->nPassword);
        }
        else
        {
            StringView_1401EB9D0 tKey("CensorGameNameAndPassword", 0x19);
            const char* szText = (const char*)sub_00000001404C3C50(&tKey);
            sub_0000000140069E00(pText->tText, szText, Length_140CAFE60(szText));
            pText->sub_00000001406770C0();
        }
    }
    bShowPassword = bShow;
}
