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
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
extern int g_00000001419E95C0; // 0x00000001419E95C0
extern float g_00000001419E95C8; // 0x00000001419E95C8
void sub_00000001401E3E90(); // 0x00000001401E3E90

// 0x00000001401E4180
void sub_00000001401E4180(HoldControl* control, TimePoint now)
{
    if (!control->running || control->active || now.ticks - control->startTime < 400000000)
        return;
    control->active = true;
    sub_00000001401E3E90();
    if (!g_0000000141EF6910 || !g_0000000141EF6910->pending)
        return;
    if (g_00000001419E95C0 == 8 || g_00000001419E95C0 == 9) {
        g_00000001419E95C0 = 7;
        g_00000001419E95C8 = 0.0f;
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
