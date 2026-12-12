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
extern int g_PlayerIndex; // 0x141EBE5EC
Unit* sub_0000000140073B10(int); // 0x140073B10
void sub_0000000140233CD0(Widget*, Unit*); // 0x140233CD0
void sub_00000001400A0E00(int, int); // 0x1400A0E00
void sub_0000000140233DF0(Widget*, bool); // 0x140233DF0

// 0x140233BC0
void sub_0000000140233BC0(Widget* panel)
{
    sub_0000000140233CD0(panel, sub_0000000140073B10(g_PlayerIndex));
    sub_00000001400A0E00(1, 0);
    sub_0000000140233DF0(panel, true);
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
