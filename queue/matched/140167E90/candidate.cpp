struct Widget;
struct WidgetEvent { unsigned long long id; };
extern const char g_0000000141630E01[]; // 0x141630E01
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
void sub_0000000140169C30(Widget*, WidgetEvent*); // 0x140169C30

// 0x140167E90
void sub_0000000140167E90(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_000000014005FAB0(g_0000000141630E01, 12638231181020770436ULL)) 
        sub_0000000140169C30(panel, event);
    sub_00000001405F7FA0(panel, event);
}
