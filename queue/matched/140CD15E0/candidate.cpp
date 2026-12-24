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
    unsigned char reserved[0x168];
    Widget* pSelected0x170;
};
struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
WidgetType* sub_00000001406063D0(); // 0x1406063D0
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140CD15E0
void sub_0000000140CD15E0(Widget* root)
{
    Widget* child = static_cast<Widget*>(((void*)sub_00000001405F7C10((Object_00000001405F7C10*)(reinterpret_cast<D2Object140CB0CD0Strc*>(root)), "ElapsedTimeText")));
    if (child) {
        WidgetType* expected = sub_00000001406063D0();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected) {
                goto done;
            }
        }
    }
    child = nullptr;
done:
    root->pSelected0x170 = child;
}
