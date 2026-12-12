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
struct Container : Widget { unsigned char gap[40]; Widget embedded; };

// 0x1406B9EC0
void sub_00000001406B9EC0(Widget* widget)
{
    static_cast<Container*>(widget)->embedded.update();
    if (!widget->visible)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->visible)
            (*it)->update();
    }
}
