struct Widget {
    char pad[325];
    bool enabled;
    unsigned __int64 timestamp;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x000000014067C070
void sub_000000014067C070(Widget* widget, bool enabled)
{
    if (enabled && !widget->enabled) {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141D1CA38();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        widget->timestamp = now;
    }
    widget->enabled = enabled;
}
