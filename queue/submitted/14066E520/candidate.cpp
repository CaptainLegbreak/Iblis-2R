struct WidgetType_14066E520
{
    unsigned char reserved[0x10];
    WidgetType_14066E520* pParent;          // 0x10
};

struct Node_14065BDA0;
bool sub_000000014065BDA0(Node_14065BDA0* pNode);   // 0x000000014065BDA0

#pragma pack(push, 4)
struct Widget_14066E520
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
    virtual WidgetType_14066E520* Type();                   // 0x58
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual bool Accepts(unsigned long long nValue);        // 0x88

    char pad08[0x30 - 0x8];
    Node_14065BDA0* pNode;                  // 0x30
    char pad38[0x51 - 0x38];
    bool bEnabled;                          // 0x51
    char pad52[0x544 - 0x52];
    unsigned long long nValue;              // 0x544
};
#pragma pack(pop)

struct Screen_14066E520;
struct Widget;
Widget* UI_FindDescendantByName(Widget* pRoot, const char* szName);   // 0x0000000140667600
WidgetType_14066E520* sub_0000000140672D80();   // 0x0000000140672D80
// iblis: differs the verified file declares it void, but the caller compares the type it returns

struct Slot_14066E520
{
    const char* pName;                      // 0x00
    char pad08[0x28 - 0x8];
};

struct Screen_14066E520
{
    char pad000[0x90];
    Slot_14066E520 aSlots[1];               // 0x90 (nSlots of them)
    char pad0B8[0x158 - 0xB8];
    int nSlots;                             // 0x158
};

// The widget as the wanted type, or null when it is of another type.
inline Widget_14066E520* Cast_14066E520(Widget_14066E520* pWidget)
{
    if (!pWidget)
        return nullptr;
    WidgetType_14066E520* const pWanted = sub_0000000140672D80();
    for (WidgetType_14066E520* pType = pWidget->Type(); pType; pType = pType->pParent)
    {
        if (pType == pWanted)
            return pWidget;
    }
    return nullptr;
}

inline bool CanTake_14066E520(Widget_14066E520* pWidget)
{
    if (!pWidget->bEnabled)
        return false;
    if (pWidget->pNode && !sub_000000014065BDA0(pWidget->pNode))
        return false;
    return pWidget->Accepts(pWidget->nValue);
}

// Whether slot i of the screen names such a widget; pFound is set when it does.
inline bool At_14066E520(Screen_14066E520* pThis, int i, Widget_14066E520*& pFound)
{
    Widget_14066E520* const pWidget =
        Cast_14066E520(reinterpret_cast<Widget_14066E520*>(UI_FindDescendantByName(reinterpret_cast<Widget*>(pThis), pThis->aSlots[i].pName)));
    if (!pWidget || !CanTake_14066E520(pWidget))
        return false;
    pFound = pWidget;
    return true;
}

// The first named widget of the screen that is of the wanted type, enabled, whose node chain allows it, and that
// accepts its own value; null when none does.
// 0x000000014066E520
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis)
{
    Widget_14066E520* pFound = nullptr;
    for (int i = 0; i < pThis->nSlots; ++i)
    {
        if (At_14066E520(pThis, i, pFound))
            break;
    }
    return pFound;
}
