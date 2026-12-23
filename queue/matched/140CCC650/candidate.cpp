struct WidgetType
{
    char unk0x00[0x10];
    WidgetType* parent;                     // 0x10
};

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
    virtual void SetVisible(bool bValue);   // +0x48
    virtual void SetEnabled(bool bValue);   // +0x50
    virtual WidgetType* GetType();          // +0x58
};

struct Color_140CCC650
{
    float a[4];
};
struct Text_140CCC650
{
    char unk0x00[0xBC];
    Color_140CCC650 tColor;                 // 0xBC
};

struct Panel_140CCC650 : Widget
{
    char unk0x008[0x8D8 - 0x8];
    Color_140CCC650 tTemplateColor;         // 0x8D8
    Color_140CCC650 tCounterColor;          // 0x8E8
    Widget* pButtonTemplate;                // 0x8F8
};

struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_00000001401C90B0();   // 0x00000001401C90B0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140CCC650(Panel_140CCC650* pPanel, const char* szName)
{
    Widget* pChild = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(pPanel)), szName)));
    if (pChild)
    {
        WidgetType* pWanted = pfnType();
        for (WidgetType* pType = pChild->GetType(); pType; pType = pType->parent)
        {
            if (pType == pWanted)
                return pChild;
        }
    }
    return nullptr;
}

// Copies the counter's and its template's colours and looks up the button template, which starts switched off.
// 0x0000000140CCC650
void sub_0000000140CCC650(Panel_140CCC650* pPanel)
{
    if (Widget* pCounter = FindTyped_140CCC650<sub_0000000140675C90>(pPanel, "SkillCounter"))
        pPanel->tCounterColor = reinterpret_cast<Text_140CCC650*>(pCounter)->tColor;
    if (Widget* pTemplate = FindTyped_140CCC650<sub_0000000140675C90>(pPanel, "CounterTemplate"))
        pPanel->tTemplateColor = reinterpret_cast<Text_140CCC650*>(pTemplate)->tColor;
    pPanel->pButtonTemplate = FindTyped_140CCC650<sub_00000001401C90B0>(pPanel, "ButtonTemplate");
    if (pPanel->pButtonTemplate)
    {
        pPanel->pButtonTemplate->SetVisible(false);
        pPanel->pButtonTemplate->SetEnabled(false);
    }
}
