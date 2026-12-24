struct Point { int x, y; };
struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void update();
    unsigned char pad[73];
    bool visible;
    Widget** begin;
    unsigned long long count;
};
struct Container : Widget { unsigned char gap[40]; int state; };
struct Widget_1405F8380;
Point* PositionPhysical_140C87220(Widget_1405F8380* widget, Point* result);   // 0x00000001405F8380
void sub_00000001405FC3A0(Widget*, int, Point*); // 0x1405FC3A0

// 0x1405FC2A0
void sub_00000001405FC2A0(Container* widget)
{
    Point position;
    sub_00000001405FC3A0(widget, widget->state, PositionPhysical_140C87220((Widget_1405F8380*)widget, &position));
    if (!widget->visible)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->visible)
            (*it)->update();
    }
}
