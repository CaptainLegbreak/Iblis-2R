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
struct Peer_140D05DA0 {
    unsigned char reserved[0xC0];
    Widget* pChild;                         // 0xC0
};
struct Owner_140D05DA0 {
    unsigned char reserved[0x168];
    Peer_140D05DA0* pPeer;                  // 0x168
};
Widget* sub_0000000140CB8D10(Widget* root); // 0x140CB8D10
// iblis: differs this unit's own view of the types; same registers and sizes
extern const char g_0000000141740350[]; // 0x141740350
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_0000000140688240(); // 0x140688240
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

// 0x140D05DA0
void sub_0000000140D05DA0(Owner_140D05DA0* pOwner)
{
    pOwner->pPeer = reinterpret_cast<Peer_140D05DA0*>(sub_0000000140CB8D10(reinterpret_cast<Widget*>(pOwner)));
    Widget* child = UI_FindDescendantByName(reinterpret_cast<Widget*>(pOwner), g_0000000141740350);
    if (!child)
        return;
    WidgetType* expected = sub_0000000140688240();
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
