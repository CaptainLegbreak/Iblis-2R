// True when the widget is the UI manager's widget at +0x170.

struct D2UIWidgetStrc;

struct D2UIManagerStrc
{
    char _unk0x00[0x170];
    D2UIWidgetStrc* pWidget0x170;                     // +0x170
};

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020

// 0x0000000140858030
bool sub_0000000140858030(D2UIWidgetStrc* pWidget)
{
    return sub_0000000140846020()->pWidget0x170 == pWidget;
}
