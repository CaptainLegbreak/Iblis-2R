struct Widget;
struct WidgetEvent { unsigned long long id; unsigned long long target; };
extern const char g_000000014162B9E9[]; // 0x14162B9E9
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
extern const char g_0000000141634AA9[]; // 0x141634AA9
struct Point { int x, y; };
struct Widget {
    unsigned char reserved[120];
    int x, y;
    unsigned char padding[8];
    Widget* parent;
};
Point* GetFrameSize(Widget*, Point*, int); // 0x1405F4570

// 0x1405FC310
void sub_00000001405FC310(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_000000014162B9E9, 12638242176137052546ULL) &&
        event->target == sub_000000014005FAB0(g_0000000141634AA9, 12638243275648680757ULL) && panel->parent) {
        Point temp;
        Point pos = *GetFrameSize(panel->parent, &temp, 0);
        panel->x = pos.x;
        panel->y = pos.y;
    }
    sub_00000001405F7FA0(panel, event);
}
