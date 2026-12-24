struct D2Object140CB0CD0Strc;
struct Entry_00000001405F7C10;
struct Object_00000001405F7C10;
Entry_00000001405F7C10* sub_00000001405F7C10(Object_00000001405F7C10* pObject, const char* szName);   // 0x00000001405F7C10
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
    virtual void setState(bool) = 0;
};
struct Panel {
    unsigned char reserved[416];
    Widget* child;
};

// 0x1405ECA10
void sub_00000001405ECA10(Panel* panel)
{
    auto root = reinterpret_cast<D2Object140CB0CD0Strc*>(panel);
    panel->child = static_cast<Widget*>(((void*)sub_00000001405F7C10((Object_00000001405F7C10*)root, "FocusIndicator")));
    if (panel->child)
        panel->child->setState(false);
}
