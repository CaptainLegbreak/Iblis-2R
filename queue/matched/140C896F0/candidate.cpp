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
    virtual void Slot9();
    virtual void Slot10();
    virtual WidgetType* GetType();          // +0x58
};

struct Panel_140C896F0 : Widget
{
    char unk0x008[0x5B0 - 0x8];
    Widget* pBindingName;                   // 0x5B0
    Widget* pPrimaryKeyName;                // 0x5B8
    Widget* pSecondaryKeyName;              // 0x5C0
};

Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0
// iblis: differs this caller compares the returned type pointer with each ancestor type; other callers ignore it

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140C896F0(Panel_140C896F0* pPanel, const char* szName)
{
    Widget* pChild = UI_FindDescendantByName(pPanel, szName);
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

// Looks up the three text widgets of a key-binding row.
// 0x0000000140C896F0
void sub_0000000140C896F0(Panel_140C896F0* pPanel)
{
    pPanel->pBindingName = FindTyped_140C896F0<sub_00000001406063D0>(pPanel, "BindingName");
    pPanel->pPrimaryKeyName = FindTyped_140C896F0<sub_00000001406063D0>(pPanel, "PrimaryKeyName");
    pPanel->pSecondaryKeyName = FindTyped_140C896F0<sub_00000001406063D0>(pPanel, "SecondaryKeyName");
}
