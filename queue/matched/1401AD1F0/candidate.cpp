struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_000000014162B9E9[]; // 0x14162B9E9
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
extern const char g_0000000141634C21[]; // 0x141634C21
struct Widget {
    unsigned char reserved[444];
    bool pending;
};
void sub_00000001401AD800(Widget*, WidgetEvent*); // 0x1401AD800

// 0x1401AD1F0
void sub_00000001401AD1F0(Widget* panel, WidgetEvent* event)
{
    if (event->id != 5395426454304153666ULL) {
        if (event->id == sub_000000014005FAB0(g_000000014162B9E9, 12638242176137052546ULL) &&
            event->target == sub_000000014005FAB0(g_0000000141634C21, 12638231181020770436ULL))
            panel->pending = false;
        sub_00000001405F7FA0(panel, event);
    } else {
        sub_00000001401AD800(panel, event);
    }
}
