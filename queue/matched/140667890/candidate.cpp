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

// 0x140667890
void sub_0000000140667890(Widget* widget)
{
    if (!widget->visible)
        return;
    Widget** end = widget->begin + widget->count;
    for (Widget** it = widget->begin; it != end; ++it) {
        if ((*it)->visible)
            (*it)->update();
    }
}
