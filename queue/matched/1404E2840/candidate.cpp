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
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x140667600
WidgetType* sub_000000014066BE80(); // 0x14066BE80
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Panel_1404E2840 : Widget
{
    unsigned char reserved[0x170 - sizeof(Widget)];
    Widget* pCommunityLinkTile;     // 0x170
    Widget* pRotwTile;              // 0x178
};

// Finds a descendant by name and returns it only if it is of the tile type.
static inline Widget* FindTile_1404E2840(Widget* root, const char* szName)
{
    Widget* child = UI_FindDescendantByName(root, szName);
    if (child) {
        WidgetType* expected = sub_000000014066BE80();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected)
                return child;
        }
    }
    return nullptr;
}

// Looks up the panel's two tiles.
// 0x1404E2840
void sub_00000001404E2840(Panel_1404E2840* pThis)
{
    pThis->pCommunityLinkTile = FindTile_1404E2840(pThis, "CommunityLinkTile");
    pThis->pRotwTile = FindTile_1404E2840(pThis, "RotwTile");
}
