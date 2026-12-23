struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void update() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
    unsigned char padding[36];
    int mode;
};
void sub_00000001406C88A0(Widget*); // 0x1406C88A0
struct Flow_1406C86E0
{
    void PlaceChildrenInRow();   // 0x00000001406C86E0
};

// 0x1406C8660
void sub_00000001406C8660(Widget* panel)
{

    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
    if (panel->mode >= 2)
        sub_00000001406C88A0(panel);
    else
        ((Flow_1406C86E0*)panel)->PlaceChildrenInRow();
}
