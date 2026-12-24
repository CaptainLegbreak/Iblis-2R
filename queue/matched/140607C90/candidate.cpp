struct Widget {
    virtual void slot0();
    virtual void slot1();
    virtual void update();
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};
struct Panel : Widget {
    unsigned char padding[1272];
    unsigned long long length;
    unsigned char gap[8];
    Widget child;
};
void sub_0000000140608DD0(Widget*); // 0x140608DD0

// 0x140607C90
void sub_0000000140607C90(Panel* panel)
{
    if (panel->length > 0)
        sub_0000000140608DD0(panel);
    panel->child.update();
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }

}
