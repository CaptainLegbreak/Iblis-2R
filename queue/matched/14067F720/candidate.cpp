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
    unsigned char padding[272];
    void* saved;
};
extern int g_0000000141EDADD0;   // 0x0000000141EDADD0

// 0x14067F720
void sub_000000014067F720(Panel* panel)
{
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
    panel->saved = (*(void**)&g_0000000141EDADD0);
}
