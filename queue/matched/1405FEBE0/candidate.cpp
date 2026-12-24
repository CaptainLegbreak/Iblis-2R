struct WidgetType_1405FEBE0
{
    unsigned char reserved[0x10];
    WidgetType_1405FEBE0* pParent;          // 0x10
};

struct Node_1405EC450;
bool sub_00000001405EC450(Node_1405EC450* pNode);   // 0x00000001405EC450

#pragma pack(push, 4)
struct Widget_1405FEBE0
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
    virtual WidgetType_1405FEBE0* Type();                   // 0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool Accepts(unsigned long long nValue);        // 0x88

    char pad08[0x30 - 0x8];
    Node_1405EC450* pNode;                  // 0x30
    char pad38[0x51 - 0x38];
    bool bEnabled;                          // 0x51
    char pad52[0x544 - 0x52];
    unsigned long long nValue;              // 0x544
};
#pragma pack(pop)

struct Screen_1405FEBE0;
struct Widget;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x00000001405F7CC0
WidgetType_1405FEBE0* sub_00000001406034D0();   // 0x00000001406034D0
// iblis: differs the verified file declares it void, but the caller compares the type it returns

struct Slot_1405FEBE0
{
    const char* pName;                      // 0x00
    char pad08[0x28 - 0x8];
};

struct Screen_1405FEBE0
{
    char pad000[0x90];
    Slot_1405FEBE0 aSlots[1];               // 0x90 (nSlots of them)
    char pad0B8[0x158 - 0xB8];
    int nSlots;                             // 0x158
};

// The widget as the wanted type, or null when it is of another type.
inline Widget_1405FEBE0* Cast_1405FEBE0(Widget_1405FEBE0* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType_1405FEBE0* const pWanted = sub_00000001406034D0();
    for (WidgetType_1405FEBE0* pType = pWidget->Type(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline bool CanTake_1405FEBE0(Widget_1405FEBE0* pWidget)
{
    if (!pWidget->bEnabled)
        return false;
    if (pWidget->pNode && !sub_00000001405EC450(pWidget->pNode))
        return false;
    return pWidget->Accepts(pWidget->nValue);
}

// Whether slot i of the screen names such a widget; pFound is set when it does.
inline bool At_1405FEBE0(Screen_1405FEBE0* pThis, int i, Widget_1405FEBE0*& pFound)
{
    Widget_1405FEBE0* const pWidget =
        Cast_1405FEBE0(reinterpret_cast<Widget_1405FEBE0*>(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), pThis->aSlots[i].pName)));
    if (!pWidget || !CanTake_1405FEBE0(pWidget))
        return false;
    pFound = pWidget;
    return true;
}

// The first named widget of the screen that is of the wanted type, enabled, whose node chain allows it, and that
// accepts its own value; null when none does.
// 0x00000001405FEBE0
Widget_1405FEBE0* sub_00000001405FEBE0(Screen_1405FEBE0* pThis)
{
    Widget_1405FEBE0* pFound = nullptr;
    for (int i = 0; i < pThis->nSlots; ++i)
    {
        if (At_1405FEBE0(pThis, i, pFound))
            break;
    }
    return pFound;
}
