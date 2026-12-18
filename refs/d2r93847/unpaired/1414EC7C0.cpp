// With the gamepad UI on (0x140077E10), resets the input target (0x14014F510 with 0) and runs 0x140858050 and
// 0x1414EA840 on the widget; then the base 0x140856C70. Written from the disassembly.

struct D2UIWidgetStrc;
struct D2RLoadingStrc;

bool sub_0000000140077E10();   // 0x0000000140077E10
void sub_000000014014F510(void* pTarget);   // 0x000000014014F510
void sub_0000000140858050(D2UIWidgetStrc* pWidget);   // 0x0000000140858050
void sub_00000001414EA840(void* pWidget);   // 0x00000001414EA840
void sub_0000000140856C70(D2RLoadingStrc* p);   // 0x0000000140856C70

// 0x00000001414EC7C0
void sub_00000001414EC7C0(void* pWidget)
{
    if (sub_0000000140077E10())
    {
        sub_000000014014F510(nullptr);
        sub_0000000140858050(static_cast<D2UIWidgetStrc*>(pWidget));
        sub_00000001414EA840(pWidget);
    }

    sub_0000000140856C70(static_cast<D2RLoadingStrc*>(pWidget));
}
