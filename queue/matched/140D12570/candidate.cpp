struct WidgetClass140D12570
{
    char pUnused00[0x10];
    WidgetClass140D12570* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140D12570* GetClass();
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x0000000140667600
WidgetClass140D12570* sub_00000001406BAC10();   // 0x00000001406BAC10
// iblis: differs returns the class descriptor this cast checks against

// Finds the child named "OptionsTable" and returns it only when its class is (or derives from) the OptionsTable class.
// 0x0000000140D12570
Widget* sub_0000000140D12570(Widget* pRoot)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, "OptionsTable");
    if (pWidget)
    {
        WidgetClass140D12570* pWanted = sub_00000001406BAC10();
        for (WidgetClass140D12570* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
            {
                return pWidget;
            }
        }
    }
    return 0;
}
