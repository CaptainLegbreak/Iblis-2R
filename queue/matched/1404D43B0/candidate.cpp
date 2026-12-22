struct UI;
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
    virtual void SetEnabled(bool bValue) = 0;   // 0x48
    virtual void SetVisible(bool bValue) = 0;   // 0x50
    virtual WidgetType* type() = 0;             // 0x58
};

struct Target_0000000140CB3B10
{
    char aUnk00[0x88];
    char tName[1];   // 0x88
};

struct Text_1404D43B0
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
Widget* sub_000000014068FC60(UI* pUI, const char* szName);   // 0x000000014068FC60
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140666BF0();   // 0x0000000140666BF0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
void sub_0000000140069E00(void* pString, const char* pText, unsigned long long nLength);   // 0x0000000140069E00
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
void sub_00000001406770C0(Target_0000000140CB3B10* pTarget);   // 0x00000001406770C0
// iblis: differs its definition is a member function (Panel_1406770C0); the object is passed as this, in rcx

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline bool IsA_1404D43B0(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

__forceinline unsigned long long Length_1404D43B0(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

// Puts the message-of-the-day text into the main menu's MotD body and shows or hides the section by whether it had
// any text.
// 0x00000001404D43B0
void sub_00000001404D43B0(void* pUnused, const Text_1404D43B0* pText)
{
    if (!g_0000000141EF6910)
        return;
    Widget* pRibbon = sub_000000014068FC60(g_0000000141EF6910, "MainMenuButtonRibbon");
    if (!pRibbon)
        return;
    Widget* pSection = UI_FindDescendantByName(pRibbon, "MotDSection");
    if (!pSection || !IsA_1404D43B0(pSection, sub_0000000140666BF0()))
        return;
    bool bShow = false;
    Widget* pBody = UI_FindDescendantByName(pSection, "MotDBodyText");
    if (pBody && IsA_1404D43B0(pBody, sub_0000000140675C90()) && pText->nLength > 0)
    {
        Target_0000000140CB3B10* pTarget = (Target_0000000140CB3B10*)pBody;
        sub_0000000140069E00(pTarget->tName, pText->pText, Length_1404D43B0(pText->pText));
        sub_00000001406770C0(pTarget);
        bShow = true;
    }
    pSection->SetEnabled(bShow);
    pSection->SetVisible(bShow);
}
