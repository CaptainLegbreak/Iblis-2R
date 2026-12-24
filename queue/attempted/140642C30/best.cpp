// 0x0000000140642C30  the scroll position (0..1) along one axis: the content's offset over its overflow past the view
struct Point_1406430A0 { int x, y; };
struct Rect_1406430A0 { union { void* origin; Point_1406430A0 pos; }; Point_1406430A0 size; };
struct Layout_1406430A0
{
    char pad[0x30];
    Layout_1406430A0* parent;           // 0x30
    char pad38[0x1A];
    bool inherit;                       // 0x52
    char pad53[0x1D];
    Rect_1406430A0 rect;                // 0x70
    char pad80[0x10];
    Layout_1406430A0* child;            // 0x90
    Rect_1406430A0 sub_00000001405F8050(); // 0x1405F8050
};

#define D2_NOINLINE __declspec(noinline)

// 0x00000001405F8000
static D2_NOINLINE Rect_1406430A0* sub_00000001405F8000(Layout_1406430A0* p, Rect_1406430A0* out)
{
    if (p->inherit)
    {
        Rect_1406430A0 temp;
        sub_00000001405F8000(p->parent, &temp);
        out->pos.x = 0;
        out->pos.y = 0;
        out->size.x = temp.size.x;
        out->size.y = temp.size.y;
    }
    else
        *out = p->rect;
    return out;
}

inline Rect_1406430A0 LocalRect_140642C30(Layout_1406430A0* p)
{
    Rect_1406430A0 rect;
    if (p->inherit)
        rect.origin = nullptr;
    else
        rect = p->rect;
    return rect;
}

// 0x0000000140642C30
float sub_0000000140642C30(Layout_1406430A0* p, bool bHorizontal)
{
    const auto& size = p->child->sub_00000001405F8050().size;
    Rect_1406430A0 rect;
    if (p->inherit)
        sub_00000001405F8000(p->parent, &rect);
    else
        rect = p->rect;
    int nWidth = rect.size.x;
    int nHeight = rect.size.y;
    if (bHorizontal)
    {
        if (size.x > nWidth)
        {
            Layout_1406430A0* pChild = p->child;
            int x = pChild->inherit ? 0 : pChild->rect.pos.x;
            return (float)-x / (float)(size.x - nWidth);
        }
    }
    else
    {
        if (size.y > nHeight)
            return (float)-LocalRect_140642C30(p->child).pos.y / (float)(size.y - nHeight);
    }
    return 0.0f;
}
