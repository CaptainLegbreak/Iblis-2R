// 0x0000000140876160  widget focus test
// D2R-only (widget UI): whether the widget is the UI manager's focused widget (0x140846020's +0x190).

struct D2UIWidgetStrc;

struct D2UIManagerStrc
{
    char _unk0x000[0x190];
    D2UIWidgetStrc* pFocusedWidget;                    // +0x190
};

D2UIManagerStrc* sub_0000000140846020();   // 0x0000000140846020

// 0x0000000140876160
bool sub_0000000140876160(D2UIWidgetStrc* pWidget)
{
    return sub_0000000140846020()->pFocusedWidget == pWidget;
}
