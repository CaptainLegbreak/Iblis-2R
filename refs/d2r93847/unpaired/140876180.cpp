// True when the widget is the UI manager's widget at +0x178.

struct D2UIWidgetStrc;

struct D2UIManagerStrc
{
    char _unk0x00[0x178];
    D2UIWidgetStrc* pWidget0x178;                     // +0x178
};

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020

// 0x0000000140876180
bool sub_0000000140876180(D2UIWidgetStrc* pWidget)
{
    return sub_0000000140846020()->pWidget0x178 == pWidget;
}
