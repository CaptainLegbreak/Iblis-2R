struct Widget;
struct WidgetEvent1406678E0
{
    unsigned long long id;
    unsigned long long subId;
};
extern const char g_00000001417177B1[];   // 0x00000001417177B1
extern const char g_000000014171E039[];   // 0x000000014171E039
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
void sub_0000000140D0F010(Widget* panel);   // 0x0000000140D0F010

// On the system-message "resolution changed" event, relays out the panel; then passes the event on.
// 0x0000000140D0EFA0
void sub_0000000140D0EFA0(Widget* panel, WidgetEvent1406678E0* event)
{
    if (event->id == sub_00000001400649B0(g_00000001417177B1, 0xAF640E4C86024182ull)
        && event->subId == sub_00000001400649B0(g_000000014171E039, 0xAF640F4C86024335ull))
    {
        sub_0000000140D0F010(panel);
    }
    sub_00000001406678E0(panel, event);
}
