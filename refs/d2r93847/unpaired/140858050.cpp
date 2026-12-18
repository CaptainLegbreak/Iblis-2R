struct D2UIManagerStrc;
struct D2UIWidgetStrc;

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020
void sub_00000001408682B0(D2UIManagerStrc* pManager, D2UIWidgetStrc* pWidget);   // 0x00000001408682B0

// 0x0000000140858050
void sub_0000000140858050(D2UIWidgetStrc* pWidget)
{
    D2UIManagerStrc* pManager = sub_0000000140846020();
    sub_00000001408682B0(pManager, pWidget);
}
