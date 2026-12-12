struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void update() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
    unsigned char padding[1556];
    bool state;
};
bool sub_00000001406718F0(Widget*); // 0x1406718F0

// 0x14066EE30
void sub_000000014066EE30(Widget* panel)
{
    panel->state = sub_00000001406718F0(panel);
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }

}
