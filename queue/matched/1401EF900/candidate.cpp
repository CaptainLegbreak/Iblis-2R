struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_00000001417177B1[]; // 0x1417177B1
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
extern const char g_0000000141720E61[]; // 0x141720E61
struct Widget {
    unsigned char reserved[444];
    bool pending;
};
void sub_00000001401EFF10(Widget*, WidgetEvent*); // 0x1401EFF10

// 0x1401EF900
void sub_00000001401EF900(Widget* panel, WidgetEvent* event)
{
    if (event->id != 5395426454304153666ULL) {
        if (event->id == sub_00000001400649B0(g_00000001417177B1, 12638242176137052546ULL) &&
            event->target == sub_00000001400649B0(g_0000000141720E61, 12638231181020770436ULL))
            panel->pending = false;
        sub_00000001406678E0(panel, event);
    } else {
        sub_00000001401EFF10(panel, event);
    }
}
