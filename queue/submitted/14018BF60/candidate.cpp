struct Widget;
struct WidgetEvent { unsigned long long id; };
extern const char g_000000014171CE51[]; // 0x14171CE51
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
struct UI {
    unsigned char reserved[184];
    bool pending;
};
extern UI* g_0000000141EF6910; // 0x141EF6910

// 0x14018BF60
void sub_000000014018BF60(Widget* panel, WidgetEvent* event)
{
    if (event->id == sub_00000001400649B0(g_000000014171CE51, 12638231181020770436ULL)) {
        if (g_0000000141EF6910)
            g_0000000141EF6910->pending = true;
        return;
    }
    sub_00000001406678E0(panel, event);
}
