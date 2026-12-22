// Places the widget at the rectangle's origin and sets its size to the rectangle's size divided by the widget's
// scale (its parent's scale, or 1, times its own).
struct Point { int x, y; };
struct sub_0000000140189160_Node {
    virtual void slot0();
    virtual void slot1();
    virtual void refresh();
    virtual void update();
    virtual void slot4();
    virtual void slot5();
    virtual void tick();
    unsigned char pad[40];
    sub_0000000140189160_Node* pParent;
    unsigned char gap[24];
    bool active;
    sub_0000000140189160_Node** begin;
    unsigned long long count;
    unsigned char gap2[16];
    int width, height;
    float fScale;
    unsigned char gap3[36];
    bool fit;
};
using Widget = sub_0000000140189160_Node;
void sub_0000000140667E10(Widget*, Point*); // 0x140667E10
float sub_0000000140189160(sub_0000000140189160_Node*); // 0x140189160

struct Rect_140668160 { Point origin; Point size; };

// 0x140668160
void sub_0000000140668160(Widget* widget, Rect_140668160* rect)
{
    // non-original: a lambda around the body; its copies give the parameters the original's registers
    [&, widget]() mutable
    {
        auto& widget2 = widget;
        Point origin;
        origin.x = rect->origin.x;
        origin.y = rect->origin.y;
        sub_0000000140667E10(widget2, &origin);
        float scale = (widget2->pParent ? sub_0000000140189160(widget2->pParent) : 1.0f) * widget2->fScale;
        Point dimensions = { int(rect->size.x / scale), int(rect->size.y / scale) };
        widget2->width = dimensions.x;
        widget2->height = dimensions.y;
    }();
}
