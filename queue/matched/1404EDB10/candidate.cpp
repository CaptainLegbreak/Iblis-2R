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
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90(); // 0x140675C90
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct Panel_1406770C0
{
    void sub_00000001406770C0();   // 0x00000001406770C0
};

// Finds a descendant by name and returns it only if it is of the text type.
template <WidgetType* (*pfnType)()>
static inline Widget* FindTyped_1404EDB10(Widget* pRoot, const char* szName)
{
    Widget* pChild = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(pRoot)), szName)));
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

static inline void ClearText_1404EDB10(Widget* pText)
{
    ((String_140035890*)((char*)pText + 0x88))->assign("", 0);
    ((Panel_1406770C0*)pText)->sub_00000001406770C0();
}

// Empties the panel's two description texts.
// 0x1404EDB10
void sub_00000001404EDB10(Widget* pThis)
{
    if (Widget* pText = FindTyped_1404EDB10<sub_0000000140675C90>(pThis, "ShortDescription"))
        ClearText_1404EDB10(pText);
    if (Widget* pText = FindTyped_1404EDB10<sub_0000000140675C90>(pThis, "LongDescription"))
        ClearText_1404EDB10(pText);
}
