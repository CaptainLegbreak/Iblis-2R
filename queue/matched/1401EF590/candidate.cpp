struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void invoke() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


struct Unit;
extern int g_PlayerIndex; // 0x141DD2314
Unit* sub_000000014006B290(int); // 0x14006B290
void sub_00000001401EF6A0(Widget*, Unit*); // 0x1401EF6A0
void sub_0000000140090750(int, int); // 0x140090750
void sub_00000001401EF7C0(Widget*, bool); // 0x1401EF7C0

// 0x1401EF590
void sub_00000001401EF590(Widget* panel)
{
    sub_00000001401EF6A0(panel, sub_000000014006B290(g_PlayerIndex));
    sub_0000000140090750(1, 0);
    sub_00000001401EF7C0(panel, true);
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
