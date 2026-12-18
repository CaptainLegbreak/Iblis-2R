struct D2UIManagerStrc;
struct D2UIWidgetStrc;

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020
void sub_0000000140866500(D2UIManagerStrc* pManager, D2UIWidgetStrc* pWidget);   // 0x0000000140866500

// 0x0000000140857C00
void sub_0000000140857C00(D2UIWidgetStrc* pWidget)
{
    D2UIManagerStrc* pManager = sub_0000000140846020();
    sub_0000000140866500(pManager, pWidget);
}
