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

struct Panel_1401C97A0 : Widget
{
    char unk0x008[0x6C0 - 0x8];
    char tLabel[0x28];                      // 0x6C0
    char unk0x6E8[0xAF0 - 0x6E8];
    Widget* pQuantityText;                  // 0xAF0
    Widget* pHotkeyText;                    // 0xAF8
    Widget* pSelectionBorder;               // 0xB00
    char unk0xB08[0xC60 - 0xB08];
    const char* pLabelText;                 // 0xC60
    unsigned long long nLabelLength;        // 0xC68
};

struct Object;
void sub_000000014066CD70(Object* pObject);   // 0x000000014066CD70
struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* UI_FindDescendantByName(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80
WidgetType* sub_0000000140675C90();   // 0x0000000140675C90

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_1401C97A0(Panel_1401C97A0* pPanel, const char* szName)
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

// Sets the label from the panel's own text and looks up its border and its two text widgets, then runs the base class's step.
// 0x00000001401C97A0
void sub_00000001401C97A0(Panel_1401C97A0* pPanel)
{
    ((String_140035890*)(pPanel->tLabel))->assign(pPanel->pLabelText, pPanel->nLabelLength);
    pPanel->pSelectionBorder = FindTyped_1401C97A0<sub_000000014066BE80>(pPanel, "SelectionBorder");
    pPanel->pQuantityText = FindTyped_1401C97A0<sub_0000000140675C90>(pPanel, "QuantityText");
    pPanel->pHotkeyText = FindTyped_1401C97A0<sub_0000000140675C90>(pPanel, "HotkeyText");
    sub_000000014066CD70(reinterpret_cast<Object*>(pPanel));
}
