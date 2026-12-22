struct WidgetType
{
    unsigned char reserved[16];
    WidgetType* parent;   // 0x10
};

struct Rect_140CF9660
{
    int x;
    int y;
    int w;
    int h;
    Rect_140CF9660() : x(0), y(0), w(0), h(0) {}
};

struct Widget
{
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
    virtual WidgetType* type() = 0;   // 0x58
};

struct Text_140CF9660 : Widget
{
    char pad08[0x52 - 0x08];
    bool bHidden;                   // 0x52
    char pad53[0x70 - 0x53];
    Rect_140CF9660 tRect;           // 0x70

    Rect_140CF9660 GetRect() const
    {
        if (bHidden)
            return Rect_140CF9660();
        return tRect;
    }
};

struct Panel_140CF9660 : Widget
{
    char pad08[0xF8 - 0x08];
    int nTextY;                     // 0xF8
    char padFC[0x110 - 0xFC];
    Text_140CF9660* pScrollingText; // 0x110
};

void sub_00000001406B2010(Panel_140CF9660* pPanel);   // 0x00000001406B2010
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each widget ancestor; the void wrappers ignore it

inline Widget* FindTyped_140CF9660(Panel_140CF9660* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
    if (pChild)
    {
        WidgetType* pExpected = sub_0000000140675C90();
        for (WidgetType* pType = pChild->type(); pType; pType = pType->parent)
        {
            if (pType == pExpected)
                return pChild;
        }
    }
    return nullptr;
}

// 0x0000000140CF9660
void sub_0000000140CF9660(Panel_140CF9660* pPanel)
{
    sub_00000001406B2010(pPanel);
    pPanel->pScrollingText = static_cast<Text_140CF9660*>(FindTyped_140CF9660(pPanel, "ScrollingText"));
    if (pPanel->pScrollingText)
        pPanel->nTextY = pPanel->pScrollingText->GetRect().y;
}
