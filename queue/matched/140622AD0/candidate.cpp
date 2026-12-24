struct TimedPanel {
    char pad[360];
    unsigned __int64 timestamp;
    float delay, duration;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x0000000140622AD0
bool sub_0000000140622AD0(TimedPanel* panel)
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141C2D860();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    __int64 elapsed = static_cast<__int64>(now - panel->timestamp) / 1000000;
    return panel->delay * 1000.0f >= elapsed || elapsed >= (panel->delay + panel->duration) * 1000.0f;
}
