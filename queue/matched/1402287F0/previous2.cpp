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
    virtual void setFirst(bool) = 0;
    virtual void setSecond(bool) = 0;
    virtual WidgetType* type() = 0;
    unsigned char reserved[136];
    int value;
    unsigned char gap[212];
    Widget* selected;
    unsigned char padding[104];
    int saved;
};
struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
extern const char g_0000000141722840[]; // 0x141722840
void sub_000000014067C070(Widget*, bool); // 0x14067C070
WidgetType* sub_000000014067BD20(); // 0x14067BD20
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x1402287F0
void sub_00000001402287F0(Widget* root, bool enabled)
{
    Widget* child = static_cast<Widget*>(((void*)sub_0000000140667550((Object_0000000140667550*)(reinterpret_cast<D2Object140D33A80Strc*>(root)), g_0000000141722840)));
    if (!child)
        return;
    WidgetType* expected = sub_000000014067BD20();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected) {
            child->setFirst(enabled);
            child->setSecond(enabled);
            sub_000000014067C070(child, enabled);
            if (enabled)
                child->value = 0;
            return;
        }
    }
    return;
}
