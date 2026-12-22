// 0x00000001406B23F0  the scroll position (0..1) along one axis: the content's offset over its overflow past the view
struct Point_1406B2890 { int x, y; };
struct Rect_1406B2890 { union { void* origin; Point_1406B2890 pos; }; Point_1406B2890 size; };
struct Layout_1406B2890
{
    char pad[0x30];
    Layout_1406B2890* parent;           // 0x30
    char pad38[0x1A];
    bool inherit;                       // 0x52
    char pad53[0x1D];
    Rect_1406B2890 rect;                // 0x70
    char pad80[0x10];
    Layout_1406B2890* child;            // 0x90
    Rect_1406B2890 sub_0000000140667990(); // 0x140667990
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

inline Rect_1406B2890 LocalRect_1406B23F0(Layout_1406B2890* p)
{
    Rect_1406B2890 rect;
    if (p->inherit)
        rect.origin = nullptr;
    else
        rect = p->rect;
    return rect;
}

// 0x00000001406B23F0
float sub_00000001406B23F0(Layout_1406B2890* p, bool bHorizontal)
{
    const auto& size = p->child->sub_0000000140667990().size;
    Rect_1406B2890 rect;
    if (p->inherit)
        sub_0000000140667940(p->parent, &rect);
    else
        rect = p->rect;
    int nWidth = rect.size.x;
    int nHeight = rect.size.y;
    if (bHorizontal)
    {
        if (size.x > nWidth)
        {
            Layout_1406B2890* pChild = p->child;
            int x = pChild->inherit ? 0 : pChild->rect.pos.x;
            return (float)-x / (float)(size.x - nWidth);
        }
    }
    else
    {
        if (size.y > nHeight)
            return (float)-LocalRect_1406B23F0(p->child).pos.y / (float)(size.y - nHeight);
    }
    return 0.0f;
}
