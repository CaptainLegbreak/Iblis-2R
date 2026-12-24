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


// 0x1405F7F00
void sub_00000001405F7F00(Widget* panel)
{
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
