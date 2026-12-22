extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(strlen)
struct StringView_1401EB9D0
{
    const char* pData;
    unsigned long long nSize;
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)

struct EnumType_000000014014D5A0
{
    void* pVtbl;                                // 0x00
    void* p08;                                  // 0x08
    EnumType_000000014014D5A0* pBase;           // 0x10
};
EnumType_000000014014D5A0* sub_0000000140666BF0();   // 0x0000000140666BF0
EnumType_000000014014D5A0* sub_0000000140675C90();   // 0x0000000140675C90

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
    virtual EnumType_000000014014D5A0* GetType();
};
struct Panel_1406770C0 : Widget
{
    char pad08[0x88 - 0x08];
    char tText[0x20];                           // 0x88
    void sub_00000001406770C0();                // 0x00000001406770C0
};
struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* UI_FindDescendantByName(Widget* root, const char* name);   // 0x0000000140667600

__forceinline bool IsA_1404D4500(Widget* pWidget, EnumType_000000014014D5A0* pWanted)
{
    for (EnumType_000000014014D5A0* pType = pWidget->GetType(); pType; pType = pType->pBase)
    {
        if (pType == pWanted)
            return true;
    }
    return false;
}

struct MainMenu_1404D4500
{
    void SetMotdTitle(const StringView_1401EB9D0& tTitle);
};

// Sets the message-of-the-day header on the main menu ribbon to the given title, or to the localized default title
// when it is empty.
// 0x00000001404D4500
void MainMenu_1404D4500::SetMotdTitle(const StringView_1401EB9D0& tTitle)
{
    if (!g_0000000141EF6910)
        return;
    Widget* pRibbon = sub_000000014068FC60(g_0000000141EF6910, "MainMenuButtonRibbon");
    if (!pRibbon)
        return;
    Widget* pSection = UI_FindDescendantByName(pRibbon, "MotDSection");
    if (!pSection || !IsA_1404D4500(pSection, sub_0000000140666BF0()))
        return;
    Widget* pHeader = UI_FindDescendantByName(pSection, "MotDHeaderText");
    if (!pHeader || !IsA_1404D4500(pHeader, sub_0000000140675C90()))
        return;
    Panel_1406770C0* pText = (Panel_1406770C0*)pHeader;
    if (tTitle.nSize > 0)
    {
        sub_0000000140069E00(pText->tText, tTitle.pData, *tTitle.pData ? strlen(tTitle.pData) : 0);
    }
    else
    {
        StringView_1401EB9D0 tName;
        tName.pData = "MessageOfTheDayTitle";
        tName.nSize = 0x14;
        const char* pDefault = static_cast<const char*>(sub_00000001404C3C50(&tName));
        sub_0000000140069E00(pText->tText, pDefault, *pDefault ? strlen(pDefault) : 0);
    }
    pText->sub_00000001406770C0();
}
