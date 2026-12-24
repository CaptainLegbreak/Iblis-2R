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
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct Panel_140607800
{
    void sub_0000000140607800();   // 0x0000000140607800
};

// Finds a descendant by name and returns it only if it is of the text type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_1404A0D80(Widget* pRoot, const char* szName)
{
    Widget* pChild = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(pRoot)), szName)));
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

static inline void ClearText_1404A0D80(Widget* pText)
{
    ((String_1400357E0*)((char*)pText + 0x88))->assign("", 0);
    ((Panel_140607800*)pText)->sub_0000000140607800();
}

// Empties the panel's two description texts.
// 0x1404A0D80
void sub_00000001404A0D80(Widget* pThis)
{
    if (Widget* pText = FindTyped_1404A0D80<sub_00000001406063D0>(pThis, "ShortDescription"))
        ClearText_1404A0D80(pText);
    if (Widget* pText = FindTyped_1404A0D80<sub_00000001406063D0>(pThis, "LongDescription"))
        ClearText_1404A0D80(pText);
}
