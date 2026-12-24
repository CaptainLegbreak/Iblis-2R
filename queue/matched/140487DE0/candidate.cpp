extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct StringView_1401A9400
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
void sub_00000001400648B0(void* pString, const char* pText, unsigned long long nLength);   // 0x00000001400648B0
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct EnumType_0000000140122310
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_0000000140122310* pBase;           // 0x10
};
EnumType_0000000140122310* sub_00000001405F72B0();   // 0x00000001405F72B0
EnumType_0000000140122310* sub_00000001406063D0();   // 0x00000001406063D0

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
    virtual void Slot9();
    virtual void Slot10();
    virtual EnumType_0000000140122310* GetType();
};
struct Panel_140607800 : Widget
{
    char pad08[0x88 - 0x08];
    char tText[0x20];                           // 0x88
    void sub_0000000140607800();                // 0x0000000140607800
};
struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x00000001405F7CC0

__forceinline bool IsA_140487DE0(Widget* pWidget, EnumType_0000000140122310* pWanted)
{
    for (EnumType_0000000140122310* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct MainMenu_140487DE0
{
    void SetMotdTitle(const StringView_1401A9400& tTitle);
};

// Sets the message-of-the-day header on the main menu ribbon to the given title, or to the localized default title
// when it is empty.
// 0x0000000140487DE0
void MainMenu_140487DE0::SetMotdTitle(const StringView_1401A9400& tTitle)
{
    if (!g_0000000141E076A8)
        return;
    Widget* pRibbon = sub_0000000140620140(g_0000000141E076A8, "MainMenuButtonRibbon");
    if (!pRibbon)
        return;
    Widget* pSection = UI_FindDescendantByName(pRibbon, "MotDSection");
    if (!pSection || !IsA_140487DE0(pSection, sub_00000001405F72B0()))
        return;
    Widget* pHeader = UI_FindDescendantByName(pSection, "MotDHeaderText");
    if (!pHeader || !IsA_140487DE0(pHeader, sub_00000001406063D0()))
        return;
    Panel_140607800* pText = (Panel_140607800*)pHeader;
    if (tTitle.nSize > 0)
    {
        sub_00000001400648B0(pText->tText, tTitle.pData, *tTitle.pData ? strlen(tTitle.pData) : 0);
    }
    else
    {
        StringView_1401A9400 tName;
        tName.pData = "MessageOfTheDayTitle";
        tName.nSize = 0x14;
        const char* pDefault = static_cast<const char*>(sub_0000000140477D70(&tName));
        sub_00000001400648B0(pText->tText, pDefault, *pDefault ? strlen(pDefault) : 0);
    }
    pText->sub_0000000140607800();
}
