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
void sub_0000000140658F40(Widget*); // 0x140658F40
struct Flow_140658D80
{
    void PlaceChildrenInRow();   // 0x0000000140658D80
};

// 0x140658D00
void sub_0000000140658D00(Widget* panel)
{

    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
    if (panel->mode >= 2)
        sub_0000000140658F40(panel);
    else
        ((Flow_140658D80*)panel)->PlaceChildrenInRow();
}
