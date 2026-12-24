struct WidgetType;
WidgetType* sub_0000000140C48840();   // 0x0000000140C48840
// iblis: differs its definition returns the type descriptor; the other declaring unit ignores the result

struct TypeNode_140C4F830
{
    char aUnk00[0x10];
    WidgetType* pParent;   // 0x10
};

struct Object;
void sub_000000014060C1B0(Object* pObject, unsigned char nMode);   // 0x000000014060C1B0

struct Widget_140C4F830
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual WidgetType* GetType();   // 0x58
    char aUnk008[0x828];
    Object* pTarget;       // 0x830
};

struct Event_140C4F830
{
    char aUnk00[8];
    unsigned char* pMode;            // 0x08
};

// When the widget is of the expected type (or derives from it), passes the event's mode to the widget's target.
// 0x0000000140C4F830
void sub_0000000140C4F830(Event_140C4F830* pThis, Widget_140C4F830** ppWidget)
{
    Widget_140C4F830* pWidget = *ppWidget;
    if (!pWidget)
        return;
    WidgetType* pExpected = sub_0000000140C48840();
    for (WidgetType* pType = pWidget->GetType(); pType; pType = reinterpret_cast<TypeNode_140C4F830*>(pType)->pParent)
    {
        if (pType == pExpected)
        {
            if (pWidget->pTarget)
                sub_000000014060C1B0(pWidget->pTarget, *pThis->pMode);
            return;
        }
    }
}
