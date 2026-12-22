// 0x00000001406B2200  set the content's scroll offset along one axis from a 0..1 position: the overflow of the
// content past the view, scaled and rounded, negated (no overflow: 0, or bottom-aligned when that flag is set)
#include <math.h>
struct Point_1406B2890 { int x, y; };
struct Rect_1406B2890 { union { void* origin; Point_1406B2890 pos; }; Point_1406B2890 size; };
struct Bounds_1406B2890
{
    char pad[0x70];
    Point_1406B2890 scroll;             // 0x70
    Rect_1406B2890 sub_0000000140667990(); // 0x140667990
};
struct Layout_1406B2890
{
    char pad[0x30];
    Layout_1406B2890* parent;           // 0x30
    char pad38[0x1A];
    bool inherit;                       // 0x52
    char pad53[0x1D];
    Rect_1406B2890 rect;                // 0x70
    char pad80[0x10];
    Bounds_1406B2890* child;            // 0x90
    char pad98[0xC8 - 0x98];
    bool bAlignEnd;                     // 0xC8
};

#define D2_NOINLINE __declspec(noinline)

// 0x0000000140667940
static D2_NOINLINE Rect_1406B2890* sub_0000000140667940(Layout_1406B2890* p, Rect_1406B2890* out)
{
    if (p->inherit)
    {
        Rect_1406B2890 temp;
        sub_0000000140667940(p->parent, &temp);
        out->pos.x = 0;
        out->pos.y = 0;
        out->size.x = temp.size.x;
        out->size.y = temp.size.y;
    }
    else
        *out = p->rect;
    return out;
}

// 0x00000001406B2200
void sub_00000001406B2200(Layout_1406B2890* p, float fPosition, bool bHorizontal)
{
    const auto& size = p->child->sub_0000000140667990().size;
    Rect_1406B2890 rect;
    if (p->inherit)
    {
        Rect_1406B2890 temp;
        sub_0000000140667940(p->parent, &temp);
        rect.origin = nullptr;
        rect.size.x = temp.size.x;
        rect.size.y = temp.size.y;
    }
    else
        rect = p->rect;
    if (bHorizontal)
    {
        Bounds_1406B2890* pChild = p->child;
        if (size.x > rect.size.x)
            pChild->scroll.x = -(int)roundf((float)(size.x - rect.size.x) * fPosition);
        else
            pChild->scroll.x = 0;
    }
    else
    {
        if (size.y > rect.size.y)
            p->child->scroll.y = -(int)roundf((float)(size.y - rect.size.y) * fPosition);
        else if (p->bAlignEnd)
            p->child->scroll.y = rect.size.y - size.y;
        else
            p->child->scroll.y = 0;
    }
}
