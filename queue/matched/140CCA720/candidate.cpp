struct WidgetType;
WidgetType* sub_0000000140CC3930();   // 0x0000000140CC3930
// iblis: differs its definition returns the type descriptor; the other declaring unit ignores the result

struct TypeNode_140CCA720
{
    char aUnk00[0x10];
    WidgetType* pParent;   // 0x10
};

struct Object;
void sub_000000014067BB50(Object* pObject, unsigned char nMode);   // 0x000000014067BB50

struct Widget_140CCA720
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

struct Event_140CCA720
{
    char aUnk00[8];
    unsigned char* pMode;            // 0x08
};

// When the widget is of the expected type (or derives from it), passes the event's mode to the widget's target.
// 0x0000000140CCA720
void sub_0000000140CCA720(Event_140CCA720* pThis, Widget_140CCA720** ppWidget)
{
    Widget_140CCA720* pWidget = *ppWidget;
    if (!pWidget)
        return;
    WidgetType* pExpected = sub_0000000140CC3930();
    for (WidgetType* pType = pWidget->GetType(); pType; pType = reinterpret_cast<TypeNode_140CCA720*>(pType)->pParent)
    {
        if (pType == pExpected)
        {
            if (pWidget->pTarget)
                sub_000000014067BB50(pWidget->pTarget, *pThis->pMode);
            return;
        }
    }
}
