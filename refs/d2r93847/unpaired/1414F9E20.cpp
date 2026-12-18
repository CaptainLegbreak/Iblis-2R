// D2R-only: whether a visible widget has an "ActiveElements" child. Written from the disassembly.

struct D2WidgetStrc
{
    char _unk0x00[0x51];
    bool bVisible;                                     // +0x51
};

D2WidgetStrc* sub_0000000140856220(D2WidgetStrc* pWidget, const char* szName);   // 0x0000000140856220

// 0x00000001414F9E20
bool sub_00000001414F9E20(D2WidgetStrc* pWidget)
{
    return pWidget->bVisible && sub_0000000140856220(pWidget, "ActiveElements");
}
