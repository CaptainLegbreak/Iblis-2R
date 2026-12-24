struct WidgetClass140C8FB10
{
    char pUnused00[0x10];
    WidgetClass140C8FB10* pParent;
};
struct Widget
{
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03(); virtual void V04(); virtual void V05();
    virtual void V06(); virtual void V07(); virtual void V08(); virtual void V09(); virtual void V10();
    virtual WidgetClass140C8FB10* GetClass();
};
Widget* UI_FindDescendantByName(Widget*, const char*);   // 0x00000001405F7CC0
WidgetClass140C8FB10* sub_000000014064B460();   // 0x000000014064B460
// iblis: differs returns the class descriptor this cast checks against

// Finds the child named "OptionsTable" and returns it only when its class is (or derives from) the OptionsTable class.
// 0x0000000140C8FB10
Widget* sub_0000000140C8FB10(Widget* pRoot)
{
    Widget* pWidget = UI_FindDescendantByName(pRoot, "OptionsTable");
    if (pWidget)
    {
        WidgetClass140C8FB10* pWanted = sub_000000014064B460();
        for (WidgetClass140C8FB10* pClass = pWidget->GetClass(); pClass; pClass = pClass->pParent)
        {
            if (pClass == pWanted)
            {
                return pWidget;
            }
        }
    }
    return 0;
}
