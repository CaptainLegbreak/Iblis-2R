// non-original: verified 0x140667940 kept in this unit (internal linkage, noinline) so the compiler knows which
// registers it leaves alone, as LTCG did.
namespace {
struct D2UIPointStrc {int nX,nY;D2UIPointStrc()=default;D2UIPointStrc(int x,int y):nX(x),nY(y){}};
struct D2UIRectStrc {D2UIPointStrc tPosition,tSize;D2UIRectStrc()=default;D2UIRectStrc(int x,int y,int w,int h):tPosition(x,y),tSize(w,h){}};
struct D2UIWidgetStrc {char _unk0x00[0x30];D2UIWidgetStrc* pParent;char _unk0x38[0x1a];bool bFitToParent;char _unk0x53[0x1d];D2UIRectStrc tRect;float fScale;
 __declspec(noinline)
 D2UIRectStrc GetRect()const; // 0x0000000140667940
};
__declspec(noinline)
// 0x0000000140667940
D2UIRectStrc D2UIWidgetStrc::GetRect()const {if(bFitToParent){const D2UIRectStrc parent=pParent->GetRect();return D2UIRectStrc(0,0,parent.tSize.nX,parent.tSize.nY);}return tRect;}
}

struct Point { int x, y; };
struct Widget_140667CC0 {
    unsigned char reserved[48];
    Widget_140667CC0* parent;
    unsigned char gap[16];
    float anchorX, anchorY;
    unsigned char flags[2];
    bool fillParent;
    unsigned char padding[29];
    D2UIRectStrc bounds;
    float scale;
};
extern "C" float roundf(float); // 0x14157FECC

static inline D2UIRectStrc Bounds(Widget_140667CC0* widget)
{
    if (widget->fillParent)
    {
        const D2UIRectStrc parent = ((const D2UIWidgetStrc*)widget->parent)->GetRect();
        return D2UIRectStrc(0, 0, parent.tSize.nX, parent.tSize.nY);
    }
    return widget->bounds;
}

// 0x140667CC0
Point* PositionPhysical_140D096B0(Widget_140667CC0* widget, Point* result)
// iblis: differs field view (parent, anchors, fill flag, bounds, scale) of the canonical Widget; same object layout
{
    float x = 0, y = 0;
    for (Widget_140667CC0* parent; widget; widget = parent)
    {
        parent = widget->parent;
        D2UIRectStrc rect = Bounds(widget);
        // non-original: the value held in a class of one member, which settles the registers
        struct Value_rx_1_140667CC0 { float v; }; Value_rx_1_140667CC0 tValue_rx; tValue_rx.v = rect.tPosition.nX + x; float& rx = tValue_rx.v;
        // non-original: the value held in a class of one member, which settles the registers
        struct Value_ry_2_140667CC0 { float v; }; Value_ry_2_140667CC0 tValue_ry; tValue_ry.v = rect.tPosition.nY + y;
        x = rx;
        y = tValue_ry.v;
        if (parent)
        {
            D2UIRectStrc outer = Bounds(parent);
            float scale = parent->scale;
            x = (outer.tSize.nX * widget->anchorX + rx) * scale;
            y = (outer.tSize.nY * widget->anchorY + tValue_ry.v) * scale;
        }
    }
    Point point;
    point.x = static_cast<int>(roundf(x));
    point.y = static_cast<int>(roundf(y));
    *result = point;
    return result;
}
