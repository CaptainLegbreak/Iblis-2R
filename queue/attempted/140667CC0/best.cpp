struct Point { int x, y; };
struct Rect { Point position, size; };
struct Widget {
    unsigned char reserved[48];
    Widget* parent;
    unsigned char gap[16];
    float anchorX, anchorY;
    unsigned char flags[2];
    bool fillParent;
    unsigned char padding[29];
    Rect bounds;
    float scale;
    Rect sub_0000000140667940(); // 0x140667940
};
extern "C" float roundf(float); // 0x14157FECC

static inline Rect Bounds(Widget* widget)
{
    if (!widget->fillParent) return widget->bounds;
    Rect parentBounds = widget->parent->sub_0000000140667940();
    return {{0, 0}, parentBounds.size};
}
// 0x140667CC0
Point* sub_0000000140667CC0(Widget* widget, Point* result)
{
    float x = 0, y = 0;
    while (widget) {
        Rect rect = Bounds(widget);
        x = rect.position.x + x;
        y = rect.position.y + y;

        if (widget->parent) {
            Rect outer = Bounds(widget->parent);
            x = (outer.size.x * widget->anchorX + x) * widget->parent->scale;
            y = (outer.size.y * widget->anchorY + y) * widget->parent->scale;
        }
        widget = widget->parent;
    }
    *result = {static_cast<int>(roundf(x)), static_cast<int>(roundf(y))};
    return result;
}


