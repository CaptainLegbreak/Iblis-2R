struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_0000000141741F69[]; // 0x141741F69
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_0000000140CEC680(Widget*, WidgetEvent*); // 0x140CEC680
struct Panel_140CE2C50;
void sub_0000000140CE2C50(Panel_140CE2C50* pThis);   // 0x0000000140CE2C50
void sub_0000000140CF0D50(Widget*); // 0x140CF0D50

// Handles the modal message's two commands and passes every other event to the base handler.
// 0x140CF0CC0
void sub_0000000140CF0CC0(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_00000001400649B0(g_0000000141741F69, 0xaf64014c86022b6bULL)) {
        switch (event->target) {
        case 0xac35b2f154a4bcb9ULL:
            sub_0000000140CE2C50((Panel_140CE2C50*)panel);
            return;
        case 0xf9ea0c257fc66c81ULL:
            sub_0000000140CF0D50(panel);
            return;
        }
        return;
    }
    sub_0000000140CEC680(panel, event);
}
