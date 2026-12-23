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
struct Widget_140667CC0;
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result);   // 0x0000000140667CC0
void sub_000000014066BCE0(Widget*, int, Point*); // 0x14066BCE0

// 0x14066BBE0
void sub_000000014066BBE0(Container* widget)
{
    Point position;
    sub_000000014066BCE0(widget, widget->state, PositionPhysical_140D096B0((Widget_140667CC0*)widget, &position));
    if (!widget->visible)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->visible)
            (*it)->update();
    }
}
