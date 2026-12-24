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
};
struct Peer_140C83A10 {
    unsigned char reserved[0xC0];
    Widget* pChild;                         // 0xC0
};
struct Owner_140C83A10 {
    unsigned char reserved[0x168];
    Peer_140C83A10* pPeer;                  // 0x168
};
Widget* sub_0000000140C3DAE0(Widget* root); // 0x140C3DAE0
// iblis: differs this unit's own view of the types; same registers and sizes
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_0000000140618850(); // 0x140618850
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140C83A10
void sub_0000000140C83A10(Owner_140C83A10* pOwner)
{
    pOwner->pPeer = reinterpret_cast<Peer_140C83A10*>(sub_0000000140C3DAE0(reinterpret_cast<Widget*>(pOwner)));
    Widget* child = UI_FindDescendantByName(reinterpret_cast<Widget*>(pOwner), "ScrollController");
    if (!child)
        return;
    WidgetType* expected = sub_0000000140618850();
    for (WidgetType* type = child->type(); type; type = type->parent) {
        if (type == expected)
            {
                if (pOwner->pPeer)
                    pOwner->pPeer->pChild = child;
                return;
            }
    }
    return;
}
