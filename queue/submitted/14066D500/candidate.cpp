struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void invoke();
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


struct Panel : Widget {
    unsigned char padding[1304];
    Widget first;
    unsigned char gap[304];
    Widget second;
};


// 0x14066D500
void sub_000000014066D500(Panel* panel)
{
    panel->first.invoke();
    panel->second.invoke();
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
