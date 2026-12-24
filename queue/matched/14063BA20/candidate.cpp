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

extern long long g_0000000141C817A8;   // 0x0000000141C817A8
struct Counter_14063BA80
{
    void SetCount(long long nCount);   // 0x000000014063BA80
};

// 0x14063BA20
void sub_000000014063BA20(Widget* panel)
{
    ((Counter_14063BA80*)panel)->SetCount((long long)(*(void**)&g_0000000141C817A8));
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
