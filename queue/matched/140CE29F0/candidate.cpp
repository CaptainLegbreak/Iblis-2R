struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_0000000141741F69[]; // 0x141741F69
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
struct Panel_140CE2C50;
void sub_0000000140CE2C50(Panel_140CE2C50* pThis);   // 0x0000000140CE2C50
void sub_0000000140CE2A80(Widget*); // 0x140CE2A80
void sub_0000000140CEC680(Widget*, WidgetEvent*); // 0x140CEC680

// 0x140CE29F0
void sub_0000000140CE29F0(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_00000001400649B0(g_0000000141741F69, 0xAF64014C86022B6BULL)) {
        switch (event->target) {
        case 0xAC35B2F154A4BCB9ULL:
            sub_0000000140CE2C50((Panel_140CE2C50*)panel);
            return;
        case 0xFBA8540B50C1953CULL:
            sub_0000000140CE2A80(panel);
            return;
        }
        return;
    }
    sub_0000000140CEC680(panel, event);
}
