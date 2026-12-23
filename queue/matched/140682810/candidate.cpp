struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void invoke();
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


struct Panel : Widget {
    unsigned char padding[2488];
    bool pending;
    unsigned char gap[35];
    char first[512];
    char second[1022];
    char third[2];
};
struct Panel_140683FB0;
void sub_0000000140683FB0(Panel_140683FB0* pThis);   // 0x0000000140683FB0

// 0x140682810
void sub_0000000140682810(Panel* panel)
{
    if (panel->pending) {
        panel->first[0] = 0;
        panel->second[0] = 0;
        panel->third[0] = 0;
        sub_0000000140683FB0((Panel_140683FB0*)panel);
    }
    for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
        Widget* child = *it;
        if (child->active)
            child->invoke();
    }
}
