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
extern void* g_0000000141EF6918; // 0x141EF6918
void sub_0000000140233CD0(Widget*, Unit*); // 0x140233CD0
void sub_00000001400A1070(int, int); // 0x1400A1070
void sub_00000001400F8DE0(void*, unsigned long long, bool*); // 0x1400F8DE0
void sub_0000000140233DF0(Widget*, bool); // 0x140233DF0

// 0x140233C40
void sub_0000000140233C40(Widget* panel)
{
    sub_0000000140233CD0(panel, nullptr);
    sub_00000001400A1070(1, 0);
    bool enabled = false;
    sub_00000001400F8DE0(g_0000000141EF6918, 6388014865341230748ULL, &enabled);
    sub_0000000140233DF0(panel, false);
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
