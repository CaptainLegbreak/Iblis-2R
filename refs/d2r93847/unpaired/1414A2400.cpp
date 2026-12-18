// D2R-only (widget UI): runs four widget steps in a row on the same widget (0x140856C70, 0x1414A6E80, 0x1414A70B0,
// then 0x140858050). Written from the disassembly.

struct D2UIWidgetStrc;
struct D2RLoadingStrc;

void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70
void sub_00000001414A6E80(D2UIWidgetStrc* pWidget);   // 0x00000001414A6E80
void sub_00000001414A70B0(D2UIWidgetStrc* pWidget);   // 0x00000001414A70B0
void sub_0000000140858050(D2UIWidgetStrc* pWidget);   // 0x0000000140858050

// 0x00000001414A2400
void sub_00000001414A2400(D2UIWidgetStrc* pWidget)
{
    // non-original cast: 0x140856C70's verified prototype names its parameter D2RLoadingStrc (a widget there too)
    sub_0000000140856C70(reinterpret_cast<D2RLoadingStrc*>(pWidget));
    sub_00000001414A6E80(pWidget);
    sub_00000001414A70B0(pWidget);
    sub_0000000140858050(pWidget);
}
