// Partial draft (head only): finds the "background" widget and checks that its type derives from 0x14066BE80's
// type. The rest of the body (past +0x62, up to 0x1401EAB4A) is not written yet: functions.json lists 98 bytes.
struct D2Object140D33A80Strc;
struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget_1401EA900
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
    virtual WidgetType* GetType();              // 0x58
};

void* sub_0000000140667550(D2Object140D33A80Strc* pObject, const char* szName);   // 0x0000000140667550
WidgetType* sub_000000014066BE80();   // 0x000000014066BE80

// 0x00000001401EA900
void sub_00000001401EA900(D2Object140D33A80Strc* pObject)
{
    Widget_1401EA900* pWidget = static_cast<Widget_1401EA900*>(sub_0000000140667550(pObject, "background"));
    if (!pWidget)
        return;
    WidgetType* pWanted = sub_000000014066BE80();
    for (WidgetType* pType = pWidget->GetType(); pType; pType = pType->parent)
        if (pType == pWanted)
            return;
}
