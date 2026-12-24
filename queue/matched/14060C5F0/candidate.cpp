struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    unsigned char pad[72];
    bool active;
    bool visible;
    Widget** begin;
    unsigned long long count;
    char gap[221];
    bool enabled;
    unsigned __int64 timestamp;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141C2D860; // 0x0000000141C2D860
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
struct sub_00000001405FC700_Panel;
void sub_000000014060C8A0(sub_00000001405FC700_Panel* panel, float fTime);   // 0x000000014060C8A0

// 0x000000014060C5F0
void sub_000000014060C5F0(Widget* widget)
{
    if (widget->enabled) {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141C2D860();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        unsigned __int64 elapsed = now - widget->timestamp;
        widget->timestamp = now;
        sub_000000014060C8A0((sub_00000001405FC700_Panel*)widget, float(elapsed) / 1000000000.0f);
    }
    if (widget->active) {
        Widget** it = widget->begin;
        Widget** end = it + widget->count;
        for (; it != end; ++it) {
            if ((*it)->active)
                (*it)->slot2();
        }
    }
}
