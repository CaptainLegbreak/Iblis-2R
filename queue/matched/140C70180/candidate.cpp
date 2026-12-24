struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_0000000141655329[]; // 0x141655329
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_0000000140C6BB70(Widget*, WidgetEvent*); // 0x140C6BB70
struct Panel_140C62290;
void sub_0000000140C62290(Panel_140C62290* pThis);   // 0x0000000140C62290
void sub_0000000140C70210(Widget*); // 0x140C70210

// Handles the modal message's two commands and passes every other event to the base handler.
// 0x140C70180
void sub_0000000140C70180(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_0000000141655329, 0xaf64014c86022b6bULL)) {
        switch (event->target) {
        case 0xac35b2f154a4bcb9ULL:
            sub_0000000140C62290((Panel_140C62290*)panel);
            return;
        case 0xf9ea0c257fc66c81ULL:
            sub_0000000140C70210(panel);
            return;
        }
        return;
    }
    sub_0000000140C6BB70(panel, event);
}
