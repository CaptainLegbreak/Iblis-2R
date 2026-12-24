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
WidgetClass140C887D0* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs returns the class descriptor this cast checks against
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline unsigned long long Length_140C337C0(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

struct StringView_1401A9400
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08

    StringView_1401A9400() {}
    StringView_1401A9400(const char* p, unsigned long long n) : pData(p), nSize(n) {}
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70

// A text widget: its text at +0x88.
struct TextWidget_140C337C0 : Widget
{
    char pad08[0x88 - 0x08];
    char tText[0x1F7 - 0x88];               // 0x88
    bool bTooltip;                          // 0x1F7

    void sub_0000000140607800();   // 0x0000000140607800
};

// The game that is waiting to be created, when there is one.
struct Pending_140486D80
{
    char aValue[0x58];                      // 0x000  starts with the game name
    const char* pPassword;                  // 0x058
    unsigned long long nPassword;           // 0x060
    char aRest[0x120 - 0x68];
    bool bEngaged;                          // 0x120
};

struct Registry_140B8B7B0
{
    char pad000000[0x5162F0];
    Pending_140486D80 tPending;             // 0x5162F0
};
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

template <WidgetClass140C887D0* (*GetWanted)()>
static __forceinline TextWidget_140C337C0* As(Widget* pWidget)
{
    if (pWidget)
    {
        WidgetClass140C887D0* pWanted = GetWanted();
        for (WidgetClass140C887D0* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
                return (TextWidget_140C337C0*)pWidget;
        }
    }
    return nullptr;
}

struct PasswordPanel_140C337C0
{
    char pad000[0x2A8];
    bool bShowPassword;                     // 0x2A8

    void sub_0000000140C337C0(bool bShow);
};

// Shows the pending game's password in the panel (and its tooltip), or the censored text, and remembers which.
// 0x0000000140C337C0
void PasswordPanel_140C337C0::sub_0000000140C337C0(bool bShow)
{
    Registry_140B8B7B0* pRegistry = sub_0000000140B8B7B0();
    if (!pRegistry->tPending.bEngaged)
        return;
    Pending_140486D80* pPending = &pRegistry->tPending;
    TextWidget_140C337C0* pText = As<sub_00000001406063D0>((Widget*)Panel::UI_FindDescendantByName((D2Object140CB0CD0Strc*)this, "PasswordText"));
    if (pText)
    {
        if (bShow)
        {
            sub_00000001400648B0(pText->tText, pPending->pPassword, pPending->nPassword);
            pText->sub_0000000140607800();
            TextWidget_140C337C0* pTooltip = As<sub_00000001406034D0>(UI_FindDescendantByName((Widget*)this, "GamePasswordTooltip"));
            if (pText->bTooltip && pTooltip)
                sub_00000001400648B0(pTooltip->tText, pPending->pPassword, pPending->nPassword);
        }
        else
        {
            StringView_1401A9400 tKey("CensorGameNameAndPassword", 0x19);
            const char* szText = (const char*)sub_0000000140477D70(&tKey);
            sub_00000001400648B0(pText->tText, szText, Length_140C337C0(szText));
            pText->sub_0000000140607800();
        }
    }
    bShowPassword = bShow;
}
