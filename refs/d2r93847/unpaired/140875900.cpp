struct D2UIManagerStrc;
struct D2UIWidgetStrc;

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020
void sub_0000000140866480(D2UIManagerStrc* pManager, D2UIWidgetStrc* pWidget);   // 0x0000000140866480

// 0x0000000140875900
void sub_0000000140875900(D2UIWidgetStrc* pWidget)
{
    D2UIManagerStrc* pManager = sub_0000000140846020();
    sub_0000000140866480(pManager, pWidget);
}
