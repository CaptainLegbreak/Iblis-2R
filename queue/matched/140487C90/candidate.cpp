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

struct Text_140487C90
{
    const char* pText;              // 0x00
    unsigned long long nLength;     // 0x08
};

extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
Widget* sub_0000000140620140(UI* pUI, const char* szName);   // 0x0000000140620140
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001405F72B0();   // 0x00000001405F72B0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
// iblis: differs it assigns a text of a given length to a string (rdx is the text, r8 its length)
void sub_0000000140607800(Target_0000000140CB3B10* pTarget);   // 0x0000000140607800
// iblis: differs its definition is a member function (Panel_140607800); the object is passed as this, in rcx

extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)

__forceinline bool IsA_140487C90(Widget* pWidget, WidgetType* pExpected)
{
    for (WidgetType* pType = pWidget->type(); pType; pType = pType->parent)
    {
        if (pType == pExpected)
            return true;
    }
    return false;
}

__forceinline unsigned long long Length_140487C90(const char* sz)
{
    return *sz != 0 ? strlen(sz) : 0;
}

// Puts the message-of-the-day text into the main menu's MotD body and shows or hides the section by whether it had
// any text.
// 0x0000000140487C90
void sub_0000000140487C90(void* pUnused, const Text_140487C90* pText)
{
    if (!g_0000000141E076A8)
        return;
    Widget* pRibbon = sub_0000000140620140(g_0000000141E076A8, "MainMenuButtonRibbon");
    if (!pRibbon)
        return;
    Widget* pSection = UI_FindDescendantByName(pRibbon, "MotDSection");
    if (!pSection || !IsA_140487C90(pSection, sub_00000001405F72B0()))
        return;
    bool bShow = false;
    Widget* pBody = UI_FindDescendantByName(pSection, "MotDBodyText");
    if (pBody && IsA_140487C90(pBody, sub_00000001406063D0()) && pText->nLength > 0)
    {
        Target_0000000140CB3B10* pTarget = (Target_0000000140CB3B10*)pBody;
        reinterpret_cast<String_1400357E0*>(pTarget->tName)->assign(pText->pText, Length_140487C90(pText->pText));
        sub_0000000140607800(pTarget);
        bShow = true;
    }
    pSection->SetEnabled(bShow);
    pSection->SetVisible(bShow);
}
