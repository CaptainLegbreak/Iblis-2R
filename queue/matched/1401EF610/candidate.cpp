struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void invoke() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


struct Unit;
extern void* g_0000000141E076B0; // 0x141E076B0
void sub_00000001401EF6A0(Widget*, Unit*); // 0x1401EF6A0
void sub_00000001400909B0(int, int); // 0x1400909B0
void sub_00000001400DCEF0(void*, unsigned long long, bool*); // 0x1400DCEF0
void sub_00000001401EF7C0(Widget*, bool); // 0x1401EF7C0

// 0x1401EF610
void sub_00000001401EF610(Widget* panel)
{
    sub_00000001401EF6A0(panel, nullptr);
    sub_00000001400909B0(1, 0);
    bool enabled = false;
    sub_00000001400DCEF0(g_0000000141E076B0, 6388014865341230748ULL, &enabled);
    sub_00000001401EF7C0(panel, false);
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
