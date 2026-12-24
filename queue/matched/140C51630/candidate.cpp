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

struct Color_140C51630
{
    float a[4];
};
struct Text_140C51630
{
    char unk0x00[0xBC];
    Color_140C51630 tColor;                 // 0xBC
};

struct Panel_140C51630 : Widget
{
    char unk0x008[0x8D8 - 0x8];
    Color_140C51630 tTemplateColor;         // 0x8D8
    Color_140C51630 tCounterColor;          // 0x8E8
    Widget* pButtonTemplate;                // 0x8F8
};

struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it
WidgetType* sub_0000000140186C90();   // 0x0000000140186C90
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C51630(Panel_140C51630* pPanel, const char* szName)
{
    Widget* pChild = static_cast<Widget*>(((void*)UI_FindDescendantByName((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(pPanel)), szName)));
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
// 0x0000000140C51630
void sub_0000000140C51630(Panel_140C51630* pPanel)
{
    if (Widget* pCounter = FindTyped_140C51630<sub_00000001406063D0>(pPanel, "SkillCounter"))
        pPanel->tCounterColor = reinterpret_cast<Text_140C51630*>(pCounter)->tColor;
    if (Widget* pTemplate = FindTyped_140C51630<sub_00000001406063D0>(pPanel, "CounterTemplate"))
        pPanel->tTemplateColor = reinterpret_cast<Text_140C51630*>(pTemplate)->tColor;
    pPanel->pButtonTemplate = FindTyped_140C51630<sub_0000000140186C90>(pPanel, "ButtonTemplate");
    if (pPanel->pButtonTemplate)
    {
        pPanel->pButtonTemplate->SetVisible(false);
        pPanel->pButtonTemplate->SetEnabled(false);
    }
}
