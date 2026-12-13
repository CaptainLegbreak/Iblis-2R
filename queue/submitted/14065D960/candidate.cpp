struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update();
    virtual void slot4();
    virtual void slot5();
    virtual void tick();
    virtual void layout();
    unsigned char pad[72];
    bool active;
    bool visible;
    Widget** begin;
    unsigned long long count;
};
struct ClockWidget : Widget {
    unsigned char space[256];
    unsigned __int64 timestamp;
};
typedef __int64 (*FrequencyGetter)();
extern FrequencyGetter g_0000000141D1CA38; // 0x141D1CA38
extern "C" __declspec(dllimport) int __stdcall QueryPerformanceCounter(__int64*);

// 0x14065D960
void sub_000000014065D960(ClockWidget* widget)
{
    __int64 counter;
    QueryPerformanceCounter(&counter);
    unsigned __int64 ticks = counter;
    unsigned __int64 frequency = g_0000000141D1CA38();
    volatile ClockWidget* frame = widget;
    frame->timestamp = (ticks / frequency) * 1000000000 + (ticks % frequency) * 1000000000 / frequency;
    // Record the timestamp before sampling the child list.
    Widget** it = frame->begin;
    Widget** end = it + frame->count;
    for (; it != end; ++it) {
        if ((*it)->active)
            (*it)->tick();
    }
}
