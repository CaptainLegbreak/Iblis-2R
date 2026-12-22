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
Widget_14066E520* sub_0000000140667600(Screen_14066E520* pScreen, const char* pName);   // 0x0000000140667600
WidgetType_14066E520* sub_0000000140672D80();   // 0x0000000140672D80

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

// The first named widget of the screen that is of the wanted type, enabled, whose node chain allows it, and that
// accepts its own value; null when none does.
// 0x000000014066E520
Widget_14066E520* sub_000000014066E520(Screen_14066E520* pThis)
{
    int i = 0;
    if (pThis->nSlots <= 0)
        return nullptr;
    Slot_14066E520* pSlot = pThis->aSlots;
    do
    {
        Widget_14066E520* pWidget = sub_0000000140667600(pThis, pSlot->pName);
        if (!pWidget)
            goto next;
        WidgetType_14066E520* pWanted = sub_0000000140672D80();
        WidgetType_14066E520* pType = pWidget->Type();
        for (; pType; pType = pType->pParent)
        {
            if (pType == pWanted)
                break;
        }
        if (!pType)
            goto next;
        if (!pWidget->bEnabled)
            goto next;
        if (pWidget->pNode && !sub_000000014065BDA0(pWidget->pNode))
            goto next;
        if (pWidget->Accepts(pWidget->nValue))
            return pWidget;
    next:;
    } while (++pSlot, ++i < pThis->nSlots);
    return nullptr;
}
