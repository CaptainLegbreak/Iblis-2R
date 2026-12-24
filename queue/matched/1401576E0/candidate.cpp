struct Widget;
struct WidgetEvent { unsigned long long id; };
extern const char g_0000000141630E01[]; // 0x141630E01
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
struct UI {
    unsigned char reserved[184];
    bool pending;
};
extern UI* g_0000000141E076A8; // 0x141E076A8

// 0x1401576E0
void sub_00000001401576E0(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_0000000141630E01, 12638231181020770436ULL)) {
        if (g_0000000141E076A8)
            g_0000000141E076A8->pending = true;
        return;
    }
    sub_00000001405F7FA0(panel, event);
}
