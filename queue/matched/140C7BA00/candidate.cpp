struct sub_0000000140C7BA00_Widget;
struct sub_0000000140C7BA00_Event { unsigned long long id; };
extern const char g_0000000141630E01[]; // 0x141630E01
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_0000000140C7BA50(sub_0000000140C7BA00_Widget*, sub_0000000140C7BA00_Event*); // 0x140C7BA50
void sub_0000000140C7C6C0(sub_0000000140C7BA00_Widget*, sub_0000000140C7BA00_Event*); // 0x140C7C6C0

// 0x0000000140C7BA00
void sub_0000000140C7BA00(sub_0000000140C7BA00_Widget* panel, sub_0000000140C7BA00_Event* event)
{
    if (event->id == sub_000000014005FAB0(g_0000000141630E01, 12638231181020770436ULL))
        sub_0000000140C7BA50(panel, event);
    else
        sub_0000000140C7C6C0(panel, event);
}
