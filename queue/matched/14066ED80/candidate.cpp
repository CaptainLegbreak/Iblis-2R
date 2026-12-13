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
struct ItemWidget : Widget {
    unsigned char space[456];
};
struct WidgetList : Widget {
    unsigned char gap[40];
    unsigned long long itemCount;
    unsigned char gap2[1508];
    bool active;
    ItemWidget items[];
};

// 0x14066ED80
void sub_000000014066ED80(WidgetList* widget)
{
    if (!widget->active)
        return;
    for (int index = 0; index < widget->itemCount; ++index)
        widget->items[index].update();
    if (!widget->visible)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->visible)
            (*it)->update();
    }
}
