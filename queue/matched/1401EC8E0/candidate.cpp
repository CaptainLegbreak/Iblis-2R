struct Widget;
struct WidgetEvent1406678E0
{
    unsigned long long id;
    unsigned long long subId;
};
extern const char g_00000001417177B1[];   // 0x00000001417177B1
extern const char g_0000000141720D29[];   // 0x0000000141720D29
unsigned long long sub_00000001400649B0(const char* pString, unsigned long long nHash);   // 0x00000001400649B0
void sub_00000001406678E0(Widget* panel, void* event);   // 0x00000001406678E0
extern void* g_0000000141EF6918;   // 0x0000000141EF6918
// iblis: differs the shared value table
void sub_00000001401ED710(void* pTable, unsigned long long nKey, const void* pValue);   // 0x00000001401ED710
struct KeyEvent_1401ED200;
void sub_00000001401ED200(Widget* pThis, KeyEvent_1401ED200* pEvent);   // 0x00000001401ED200

// On the "RenderingToHDChanged" system message, stores the panel's value at 0x170 in the shared table; hands an
// "InputMessage" to the key handler and everything else to the base panel.
// 0x00000001401EC8E0
void sub_00000001401EC8E0(Widget* panel, WidgetEvent1406678E0* event)
{
    if (event->id == sub_00000001400649B0(g_00000001417177B1, 0xAF640E4C86024182ull)
        && event->subId == sub_00000001400649B0(g_0000000141720D29, 0xAF640F4C86024335ull))
    {
        // the second argument is never read: the callee holds the key 0xB412003129E211ED itself
        sub_00000001401ED710(g_0000000141EF6918, 0, reinterpret_cast<const char*>(panel) + 0x170);
    }
    else if (event->id == sub_00000001400649B0("nputMessage", 0xAF64044C86023084ull))
    {
        sub_00000001401ED200(panel, reinterpret_cast<KeyEvent_1401ED200*>(event));
        return;
    }
    sub_00000001406678E0(panel, event);
}
