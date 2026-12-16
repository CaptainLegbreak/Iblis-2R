// On the system-message "resolution changed" event, refreshes the panel unless the UI is active; every event is then
// passed on to the widget dispatcher.
struct Widget;
struct WidgetEvent { unsigned long long nCategory; unsigned long long nId; };
extern const char g_00000001417177B1[]; // 0x1417177B1
extern const char g_000000014171E039[]; // 0x14171E039
unsigned long long sub_00000001400649B0(const char*, unsigned long long); // 0x1400649B0
void sub_00000001406678E0(Widget*, void*); // 0x1406678E0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1406678E0 definition.
void sub_0000000140D09C60(Widget* pWidget);   // 0x0000000140D09C60
struct UI { char pad[0xB9]; bool bEnabled; };
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern float g_0000000141EDE590; // 0x0000000141EDE590

inline bool IsActive_140D09B40()
{
    if (g_0000000141EF6910)
        return g_0000000141EF6910->bEnabled;
    return g_0000000141EDE590 > 0.0f;
}

// 0x0000000140D09B40
void sub_0000000140D09B40(Widget* pWidget, WidgetEvent* pEvent)
{
    if (pEvent->nCategory == sub_00000001400649B0(g_00000001417177B1, 12638242176137052546ULL) &&
        pEvent->nId == sub_00000001400649B0(g_000000014171E039, 12638243275648680757ULL) &&
        !IsActive_140D09B40())
        sub_0000000140D09C60(pWidget);
    sub_00000001406678E0(pWidget, pEvent);
}
