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

struct Panel_140187380 : Widget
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
void sub_00000001405FD430(Object* pObject);   // 0x00000001405FD430
struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* UI_FindDescendantByName(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001405FC540();   // 0x00000001405FC540
WidgetType* sub_00000001406063D0();   // 0x00000001406063D0

// Finds the named descendant when its type is, or derives from, the wanted one.
template <WidgetType* (*pfnType)()>
inline Widget* FindTyped_140187380(Panel_140187380* pPanel, const char* szName)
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

// Sets the label from the panel's own text and looks up its border and its two text widgets, then runs the base class's step.
// 0x0000000140187380
void sub_0000000140187380(Panel_140187380* pPanel)
{
    ((String_1400357E0*)(pPanel->tLabel))->assign(pPanel->pLabelText, pPanel->nLabelLength);
    pPanel->pSelectionBorder = FindTyped_140187380<sub_00000001405FC540>(pPanel, "SelectionBorder");
    pPanel->pQuantityText = FindTyped_140187380<sub_00000001406063D0>(pPanel, "QuantityText");
    pPanel->pHotkeyText = FindTyped_140187380<sub_00000001406063D0>(pPanel, "HotkeyText");
    sub_00000001405FD430(reinterpret_cast<Object*>(pPanel));
}
