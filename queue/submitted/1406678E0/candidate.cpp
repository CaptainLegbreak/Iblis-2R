struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void invoke(void*) = 0;
    unsigned char reserved[72];
    bool active;
    Widget** begin;
    unsigned long long count;
};


// 0x1406678E0
void sub_00000001406678E0(Widget* panel, void* event)
{
    if (panel->active) {
        Widget** it = panel->begin + panel->count;
        while (it != panel->begin) {
            Widget* child = it[-1];
            --it;
            if (child->active)
                child->invoke(event);
        }
    }
}
