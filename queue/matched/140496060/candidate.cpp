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
Widget* UI_FindDescendantByName(Widget*, const char*); // 0x1405F7CC0
WidgetType* sub_00000001405FC540(); // 0x1405FC540
// iblis: differs This caller compares the returned type pointer with each widget ancestor. The void wrapper ignores the return value.

struct Panel_140496060 : Widget
{
    unsigned char reserved[0x170 - sizeof(Widget)];
    Widget* pCommunityLinkTile;     // 0x170
    Widget* pRotwTile;              // 0x178
};

// Finds a descendant by name and returns it only if it is of the tile type.
static inline Widget* FindTile_140496060(Widget* root, const char* szName)
{
    Widget* child = UI_FindDescendantByName(root, szName);
    if (child) {
        WidgetType* expected = sub_00000001405FC540();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected)
                return child;
        }
    }
    return nullptr;
}

// Looks up the panel's two tiles.
// 0x140496060
void sub_0000000140496060(Panel_140496060* pThis)
{
    pThis->pCommunityLinkTile = FindTile_140496060(pThis, "CommunityLinkTile");
    pThis->pRotwTile = FindTile_140496060(pThis, "RotwTile");
}
