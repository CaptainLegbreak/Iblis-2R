struct Point_1406430A0 { int x, y; };
struct Rect_1406430A0 { union { void* origin; Point_1406430A0 pos; }; Point_1406430A0 size; };
struct Bounds_1406430A0
{
    Rect_1406430A0 GetChildrenRect(); // 0x1405F8050
};
struct Layout_1406430A0
{
    char pad[0x30];
    Layout_1406430A0* parent;
    char pad38[0x1A];
    bool inherit;
    char pad53[0x1D];
    Rect_1406430A0 rect;
    char pad80[0x10];
    Bounds_1406430A0* child;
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

// 0x00000001406430A0
Point_1406430A0* sub_00000001406430A0(Layout_1406430A0* p, Point_1406430A0* out)
{
    const auto& size = p->child->GetChildrenRect().size;
    int width = size.x;
    int height = size.y;
    Rect_1406430A0 rect;
    if (p->inherit)
    {
        Rect_1406430A0 temp;
        sub_00000001405F8000(p->parent, &temp);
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
