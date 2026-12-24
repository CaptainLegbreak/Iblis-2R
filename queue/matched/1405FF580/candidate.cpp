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
bool sub_0000000140602040(Widget*); // 0x140602040

// 0x1405FF580
void sub_00000001405FF580(Widget* panel)
{
    panel->state = sub_0000000140602040(panel);
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }

}
