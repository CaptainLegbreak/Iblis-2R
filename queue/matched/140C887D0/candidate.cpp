struct WidgetClass140C887D0
{
    char pUnused00[0x10];
    WidgetClass140C887D0* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140C887D0* GetClass();
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
WidgetClass140C887D0* sub_00000001405E8C40();   // 0x00000001405E8C40
// iblis: differs returns the class descriptor this cast checks against

// Finds the child named "ListContainer" and returns it only when its class is (or derives from) the ListContainer class.
// 0x0000000140C887D0
Widget* sub_0000000140C887D0(Widget* pRoot)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, "ListContainer");
    if (pWidget)
    {
        WidgetClass140C887D0* pWanted = sub_00000001405E8C40();
        for (WidgetClass140C887D0* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
            {
                return pWidget;
            }
        }
    }
    return 0;
}
