// True when the widget is the UI manager's widget at +0x188.

struct D2UIWidgetStrc;

struct D2UIManagerStrc
{
    char _unk0x00[0x188];
    D2UIWidgetStrc* pWidget0x188;                     // +0x188
};

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020

// 0x0000000140858010
bool sub_0000000140858010(D2UIWidgetStrc* pWidget)
{
    return sub_0000000140846020()->pWidget0x188 == pWidget;
}
