struct DelayWidget {
    unsigned char pad[136];
    unsigned long start;
    unsigned long elapsed;
    bool enabled;
    bool timed;
    unsigned long long timestamp;
    bool running;
    unsigned char gap[87];
    int duration;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x0000000140655540
bool sub_0000000140655540(DelayWidget* widget)
{
    if (widget->running) {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141C2D860();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        if (static_cast<__int64>(now - widget->timestamp) / 1000000 >= widget->duration)
            return true;
    }
    return false;
}
