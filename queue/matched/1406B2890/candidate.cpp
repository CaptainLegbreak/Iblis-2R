struct Point_1406B2890 { int x, y; };
struct Rect_1406B2890 { union { void* origin; Point_1406B2890 pos; }; Point_1406B2890 size; };
struct Bounds_1406B2890
{
    Rect_1406B2890 sub_0000000140667990(); // 0x140667990
};
struct Layout_1406B2890
{
    char pad[0x30];
    Layout_1406B2890* parent;
    char pad38[0x1A];
    bool inherit;
    char pad53[0x1D];
    Rect_1406B2890 rect;
    char pad80[0x10];
    Bounds_1406B2890* child;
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

// 0x00000001406B2890
Point_1406B2890* sub_00000001406B2890(Layout_1406B2890* p, Point_1406B2890* out)
{
    const auto& size = p->child->sub_0000000140667990().size;
    int width = size.x;
    int height = size.y;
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
    auto& other = rect.size;
    int x = width - other.x;
    out->x = x <= 0 ? 0 : x;
    int y = height - other.y;
    out->y = y <= 0 ? 0 : y;
    return out;
}
