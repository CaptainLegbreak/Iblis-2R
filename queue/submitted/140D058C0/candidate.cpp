struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_00000001417177B1[]; // 0x1417177B1
extern const char g_0000000141720D29[]; // 0x141720D29
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
struct Point { int x, y; };
struct Widget {
    unsigned char reserved[120];
    int x, y;                                   // 0x78
    unsigned char padding[8];
    Widget* parent;                             // 0x88
};
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
Point* sub_0000000140663EB0(Widget*, Point*, int); // 0x140663EB0

// A panel that follows the position of a widget it embeds.
struct AnchoredPanel_140D058C0 : Widget {
    unsigned char padding90[0xA8 - 0x90];
    Widget tAnchor;                             // 0xA8
};

// On the system-message "rendering to HD changed" event, takes the position of the
// embedded anchor widget; then passes the event on.
// 0x140D058C0
void sub_0000000140D058C0(AnchoredPanel_140D058C0* panel, WidgetEvent* event)
{
    if (event->id == sub_00000001400649B0(g_00000001417177B1, 12638242176137052546ULL) &&
        event->target == sub_00000001400649B0(g_0000000141720D29, 12638243275648680757ULL)) {
        Point temp;
        Point pos = *sub_0000000140663EB0(&panel->tAnchor, &temp, 0);
        panel->x = pos.x;
        panel->y = pos.y;
    }
    sub_00000001406678E0(panel, event);
}
