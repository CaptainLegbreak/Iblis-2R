struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_000000014162B9E9[]; // 0x14162B9E9
extern const char g_0000000141634AA9[]; // 0x141634AA9
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
struct Point { int x, y; };
struct Widget {
    unsigned char reserved[120];
    int x, y;                                   // 0x78
    unsigned char padding[8];
    Widget* parent;                             // 0x88
};
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
Point* GetFrameSize(Widget*, Point*, int); // 0x1405F4570

// A panel that follows the position of a widget it embeds.
struct AnchoredPanel_140C4A7C0 : Widget {
    unsigned char padding90[0xC8 - 0x90];
    Widget tAnchor;                             // 0xC8
};

// On the system-message "rendering to HD changed" event, takes the position of the
// embedded anchor widget; then passes the event on.
// 0x140C4A7C0
void sub_0000000140C4A7C0(AnchoredPanel_140C4A7C0* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_000000014162B9E9, 12638242176137052546ULL) &&
        event->target == sub_000000014005FAB0(g_0000000141634AA9, 12638243275648680757ULL)) {
        Point temp;
        Point pos = *GetFrameSize(&panel->tAnchor, &temp, 0);
        panel->x = pos.x;
        panel->y = pos.y;
    }
    sub_00000001405F7FA0(panel, event);
}
