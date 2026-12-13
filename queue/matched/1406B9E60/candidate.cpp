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
struct TimedWidget : Widget {
    unsigned char gap[36];
    unsigned long lastTick;
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// 0x1406B9E60
void sub_00000001406B9E60(TimedWidget* widget)
{
    volatile TimedWidget* frame = widget;
    frame->lastTick = GetTickCount();
    // Record the timestamp before sampling the child list.
    Widget** it = frame->begin;
    Widget** end = it + frame->count;
    for (; it != end; ++it) {
        if ((*it)->active)
            (*it)->tick();
    }
}
