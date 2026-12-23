struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    unsigned char pad[72];
    bool active;
    bool visible;
    Widget** begin;
    unsigned long long count;
    virtual void update();
};
struct TimedPanel : Widget {
    char gap[256];
    unsigned __int64 timestamp;
    float delay, duration;
    char space[64];
    int mode;
};
struct UI;
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern const char g_000000014173CE18[]; // 0x000000014173CE18
Widget* sub_000000014068FC60(UI*, const char*); // 0x000000014068FC60
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x0000000140691BC0
void sub_0000000140691BC0(TimedPanel* panel)
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    __int64 elapsed = static_cast<__int64>(now - panel->timestamp) / 1000000;
    if (elapsed >= panel->delay * 1000.0f) {
        if (panel->mode == 2 && g_0000000141EF6910) {
            Widget* other = sub_000000014068FC60(g_0000000141EF6910, g_000000014173CE18);
            if (other && other->visible)
                return;
        }
        if (panel->visible) {
            Widget** it = panel->begin;
            Widget** end = it + panel->count;
            for (; it != end; ++it) {
                if ((*it)->visible)
                    (*it)->update();
            }
        }
    }
}
