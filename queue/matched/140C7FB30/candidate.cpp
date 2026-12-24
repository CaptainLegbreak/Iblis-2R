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
WidgetType* sub_00000001406034D0(); // 0x1406034D0
// iblis: differs caller uses return value as WidgetType* while verified declaration is void()

struct Panel_140C7FB30 : Widget
{
    unsigned char reserved[0x830 - sizeof(Widget)];
    const char* szCommunityLinkTile;   // 0x830
    unsigned char gap1[0x858 - 0x838];
    const char* szRotwTile;            // 0x858
    unsigned char gap2[0x880 - 0x860];
    Widget* pCommunityLinkTile;        // 0x880
    Widget* pRotwTile;                 // 0x888
};

static inline Widget* FindTile_140C7FB30(Widget* root, const char* szName)
{
    Widget* child = UI_FindDescendantByName(root, szName);
    if (child) {
        WidgetType* expected = sub_00000001406034D0();
        for (WidgetType* type = child->type(); type; type = type->parent) {
            if (type == expected)
                return child;
        }
    }
    return nullptr;
}

// 0x140C7FB30
void sub_0000000140C7FB30(Panel_140C7FB30* pThis)
{
    pThis->pCommunityLinkTile = FindTile_140C7FB30(pThis, pThis->szCommunityLinkTile);
    pThis->pRotwTile = FindTile_140C7FB30(pThis, pThis->szRotwTile);
}
