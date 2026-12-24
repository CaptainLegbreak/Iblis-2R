// On the system-message "resolution changed" event, refreshes the panel unless the UI is active; every event is then
// passed on to the widget dispatcher.
struct Widget;
struct WidgetEvent { unsigned long long nCategory; unsigned long long nId; };
extern const char g_000000014162B9E9[]; // 0x14162B9E9
extern const char g_0000000141631EB1[]; // 0x141631EB1
unsigned long long sub_000000014005FAB0(const char*, unsigned long long); // 0x14005FAB0
void sub_00000001405F7FA0(Widget*, void*); // 0x1405F7FA0
// iblis: differs The widget dispatcher takes both the panel and event as in the submitted 1405F7FA0 definition.
void sub_0000000140C877D0(Widget* pWidget);   // 0x0000000140C877D0
struct UI { char pad[0xB9]; bool bEnabled; };
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern float g_0000000141DEF328; // 0x0000000141DEF328

inline bool IsActive_140C876B0()
{
    if (g_0000000141E076A8)
        return g_0000000141E076A8->bEnabled;
    return g_0000000141DEF328 > 0.0f;
}

// 0x0000000140C876B0
void sub_0000000140C876B0(Widget* pWidget, WidgetEvent* pEvent)
{
    if (pEvent->nCategory == sub_000000014005FAB0(g_000000014162B9E9, 12638242176137052546ULL) &&
        pEvent->nId == sub_000000014005FAB0(g_0000000141631EB1, 12638243275648680757ULL) &&
        !IsActive_140C876B0())
        sub_0000000140C877D0(pWidget);
    sub_00000001405F7FA0(pWidget, pEvent);
}
