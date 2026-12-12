struct WidgetType {
    unsigned char reserved[16];
    WidgetType* parent;
};
struct Widget {
    virtual void slot0() = 0;
    virtual void slot1() = 0;
    virtual void slot2() = 0;
    virtual void slot3() = 0;
    virtual void slot4() = 0;
    virtual void slot5() = 0;
    virtual void slot6() = 0;
    virtual void slot7() = 0;
    virtual void slot8() = 0;
    virtual void slot9() = 0;
    virtual void slot10() = 0;
    virtual WidgetType* type() = 0;
    unsigned char padding[40];
    Widget* parent;
    unsigned char gap[32];
    Widget** children;
    unsigned long long count;
    unsigned char tail[1328];
    Widget* owner;
};
WidgetType* sub_00000001406CC870(); // 0x1406CC870
// iblis: differs This caller compares the returned type pointer against widget ancestors. The void wrapper ignores the return value.
void sub_00000001406CCB10(Widget*, Widget*); // 0x1406CCB10

// 0x1406BD5E0
void sub_00000001406BD5E0(Widget* root)
{
    Widget* child = root->parent;
    if (!child)
        return;
    WidgetType* expected = sub_00000001406CC870();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            sub_00000001406CCB10(child, root);
            return;
        }
    }
    return;
}
