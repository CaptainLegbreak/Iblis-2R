struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void update() = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};
void sub_00000001401F1030(Widget*); // 0x1401F1030

// 0x1401F0B60
void sub_00000001401F0B60(Widget* panel)
{
    sub_00000001401F1030(panel);
    if (panel->active) {
        for (Widget** it = panel->begin, **last = panel->begin + panel->count; it != last; ++it) {
            Widget* child = *it;
            if (child->active)
                child->update();
        }
    }
}
