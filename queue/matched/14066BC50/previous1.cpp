struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_00000001417177B1[]; // 0x1417177B1
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
extern const char g_0000000141720D29[]; // 0x141720D29
struct Point { int x, y; };
struct Widget {
    unsigned char reserved[120];
    int x, y;
    unsigned char padding[8];
    Widget* parent;
};
Point* sub_0000000140663EB0(Widget*, Point*, int); // 0x140663EB0

// 0x14066BC50
void sub_000000014066BC50(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_00000001400649B0(g_00000001417177B1, 12638242176137052546ULL) &&
        event->target == sub_00000001400649B0(g_0000000141720D29, 12638243275648680757ULL) && panel->parent) {
        Point temp;
        Point pos = *sub_0000000140663EB0(panel->parent, &temp, 0);
        panel->x = pos.x;
        panel->y = pos.y;
    }
    sub_00000001406678E0(panel, event);
}
