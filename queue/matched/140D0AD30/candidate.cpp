struct WidgetClass140D0AD30
{
    char pUnused00[0x10];
    WidgetClass140D0AD30* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140D0AD30* GetClass();
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
WidgetClass140D0AD30* sub_0000000140658580();   // 0x0000000140658580
// iblis: differs returns the class descriptor this cast checks against

// Finds the child named "ListContainer" and returns it only when its class is (or derives from) the ListContainer class.
// 0x0000000140D0AD30
Widget* sub_0000000140D0AD30(Widget* pRoot)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, "ListContainer");
    if (pWidget)
    {
        WidgetClass140D0AD30* pWanted = sub_0000000140658580();
        for (WidgetClass140D0AD30* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
            {
                return pWidget;
            }
        }
    }
    return 0;
}
