struct ScrollPanel {
    char pad[4816];
    int step;
    char gap[24];
    int delta;
    bool running;
    unsigned __int64 timestamp;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x000000014068B9E0
void sub_000000014068B9E0(ScrollPanel* panel)
{
    if (panel->running)
        return;
    if (panel->delta >= 0)
        panel->delta = -panel->step;
    panel->running = true;
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    panel->timestamp = now;
}
