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
extern FrequencyGetter g_0000000141D1CA38; // 0x0000000141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);
struct sub_000000014066C040_Panel;
void sub_000000014067C240(sub_000000014066C040_Panel* panel, float fTime);   // 0x000000014067C240

// 0x000000014067BF90
void sub_000000014067BF90(Widget* widget)
{
    if (widget->enabled) {
        __int64 counter;
        QueryPerformanceCounter(&counter);
        unsigned __int64 ticks = counter;
        unsigned __int64 frequency = g_0000000141D1CA38();
        unsigned __int64 now = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
        unsigned __int64 elapsed = now - widget->timestamp;
        widget->timestamp = now;
        sub_000000014067C240((sub_000000014066C040_Panel*)widget, float(elapsed) / 1000000000.0f);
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
