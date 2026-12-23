struct D2Object140D33A80Strc;
struct Entry_0000000140667550;
struct Object_0000000140667550;
Entry_0000000140667550* sub_0000000140667550(Object_0000000140667550* pObject, const char* szName);   // 0x0000000140667550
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
extern const char g_000000014173D970[]; // 0x14173D970

// 0x14065C360
void sub_000000014065C360(Panel* panel)
{
    auto root = reinterpret_cast<D2Object140D33A80Strc*>(panel);
    panel->child = static_cast<Widget*>(((void*)sub_0000000140667550((Object_0000000140667550*)root, g_000000014173D970)));
    if (panel->child)
        panel->child->setState(false);
}
