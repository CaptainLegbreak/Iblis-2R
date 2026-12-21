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
    Rect rect;
    if (widget->fillParent)
    {
        Rect parentBounds = widget->parent->sub_0000000140667940();
        rect.position.x = 0;
        rect.position.y = 0;
        rect.size = parentBounds.size;
    }
    else
        rect = widget->bounds;
    return rect;
}

// 0x140667CC0
Point* sub_0000000140667CC0(Widget* widget, Point* result)
{
    float x = 0, y = 0;
    for (Widget* parent; widget; widget = parent)
    {
        parent = widget->parent;
        Rect rect = Bounds(widget);
        x = rect.position.x + x;
        y = rect.position.y + y;
        if (parent)
        {
            Rect outer = Bounds(parent);
            float scale = parent->scale;
            x = (outer.size.x * widget->anchorX + x) * scale;
            y = (outer.size.y * widget->anchorY + y) * scale;
        }
    }
    Point point;
    point.x = static_cast<int>(roundf(x));
    point.y = static_cast<int>(roundf(y));
    *result = point;
    return result;
}
