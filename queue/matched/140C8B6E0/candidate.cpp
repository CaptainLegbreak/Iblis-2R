struct Widget;
struct WidgetEvent1405F7FA0
{
    unsigned long long id;
    unsigned long long subId;
};
extern const char g_000000014162B9E9[];   // 0x000000014162B9E9
extern const char g_0000000141631EB1[];   // 0x0000000141631EB1
unsigned long long sub_000000014005FAB0(const char* pString, unsigned long long nHash);   // 0x000000014005FAB0
void sub_00000001405F7FA0(Widget* panel, void* event);   // 0x00000001405F7FA0
void sub_0000000140C8B750(Widget* panel);   // 0x0000000140C8B750

// On the system-message "resolution changed" event, relays out the panel; then passes the event on.
// 0x0000000140C8B6E0
void sub_0000000140C8B6E0(Widget* panel, WidgetEvent1405F7FA0* event)
{
    if (event->id == sub_000000014005FAB0(g_000000014162B9E9, 0xAF640E4C86024182ull)
        && event->subId == sub_000000014005FAB0(g_0000000141631EB1, 0xAF640F4C86024335ull))
    {
        sub_0000000140C8B750(panel);
    }
    sub_00000001405F7FA0(panel, event);
}
