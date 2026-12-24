struct TimePoint { __int64 ticks; };
struct HoldControl {
    virtual void slot0() = 0;
    virtual void start(TimePoint now) = 0;
    virtual void slot2() = 0;
    virtual void stop() = 0;
    char pad[25];
    bool active;
    char gap[30];
    __int64 startTime;
    bool running;
    char gap2[7];
    bool restart;
};
struct UI {
    char pad[184];
    bool pending;
};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
extern int g_0000000141DEBBA8; // 0x0000000141DEBBA8
extern float g_0000000141DEBBB0; // 0x0000000141DEBBB0
void sub_00000001401A1600(); // 0x00000001401A1600

// 0x00000001401A18F0
void sub_00000001401A18F0(HoldControl* control, TimePoint now)
{
    if (!control->running || control->active || now.ticks - control->startTime < 400000000)
        return;
    control->active = true;
    sub_00000001401A1600();
    if (!g_0000000141E076A8 || !g_0000000141E076A8->pending)
        return;
    if (g_0000000141DEBBA8 == 8 || g_0000000141DEBBA8 == 9) {
        g_0000000141DEBBA8 = 7;
        g_0000000141DEBBB0 = 0.0f;
    }
    if (control->restart) {
        control->running = false;
        control->active = false;
        control->stop();
        control->startTime = now.ticks;
        control->running = true;
        control->start(now);
        control->restart = false;
    }
}
