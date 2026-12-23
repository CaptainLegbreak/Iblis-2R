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

extern long long g_0000000141D709B8;   // 0x0000000141D709B8
struct Counter_1406AB240
{
    void SetCount(long long nCount);   // 0x00000001406AB240
};

// 0x1406AB1E0
void sub_00000001406AB1E0(Widget* panel)
{
    ((Counter_1406AB240*)panel)->SetCount((long long)(*(void**)&g_0000000141D709B8));
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
