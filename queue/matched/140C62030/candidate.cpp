struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_0000000141655329[]; // 0x141655329
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
struct Panel_140C62290;
void sub_0000000140C62290(Panel_140C62290* pThis);   // 0x0000000140C62290
void sub_0000000140C620C0(Widget*); // 0x140C620C0
void sub_0000000140C6BB70(Widget*, WidgetEvent*); // 0x140C6BB70

// 0x140C62030
void sub_0000000140C62030(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_0000000141655329, 0xAF64014C86022B6BULL)) {
        switch (event->target) {
        case 0xAC35B2F154A4BCB9ULL:
            sub_0000000140C62290((Panel_140C62290*)panel);
            return;
        case 0xFBA8540B50C1953CULL:
            sub_0000000140C620C0(panel);
            return;
        }
        return;
    }
    sub_0000000140C6BB70(panel, event);
}
