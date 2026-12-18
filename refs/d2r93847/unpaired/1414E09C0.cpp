// D2R-only (widget UI): runs 0x140870710 on the widget, then 0x1414E09F0 when it has the focus. Written from the
// disassembly.

struct D2UIWidgetStrc;

void sub_0000000140870710(void* pObject);   // 0x0000000140870710
bool sub_0000000140876160(D2UIWidgetStrc* pWidget);   // 0x0000000140876160
void sub_00000001414E09F0(D2UIWidgetStrc* pWidget);   // 0x00000001414E09F0

// 0x00000001414E09C0
void sub_00000001414E09C0(D2UIWidgetStrc* pWidget)
{
    sub_0000000140870710(pWidget);
    if (sub_0000000140876160(pWidget))
    {
        sub_00000001414E09F0(pWidget);
    }
}
