struct Point_14065A160 { int x, y; };
struct Rect_14065A160 { union { void* origin; Point_14065A160 pos; }; Point_14065A160 size; };

struct Owner_688CF0;
void sub_0000000140688CF0(Owner_688CF0* pScroll, float fPosition, bool bNotify);   // 0x0000000140688CF0

struct Layout_14065A160
{
    char pad[0x30];
    Layout_14065A160* parent;               // 0x30
    char pad38[0x1A];
    bool inherit;                           // 0x52
    char pad53[0x1D];
    Rect_14065A160 rect;                    // 0x70
    char pad80[0x40];
    Owner_688CF0* pScroll;              // 0xC0
    char padC8[0x10];
    Layout_14065A160* pContent;             // 0xD8
};

#define D2_NOINLINE __declspec(noinline)

// 0x0000000140667940
static D2_NOINLINE Rect_14065A160* sub_0000000140667940(Layout_14065A160* p, Rect_14065A160* out)
{
    if (p->inherit)
    {
        Rect_14065A160 temp;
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

static __forceinline Rect_14065A160 GetRect_14065A160(Layout_14065A160* p)
{
    Rect_14065A160 rect;
    if (p->inherit)
    {
        Rect_14065A160 temp;
        sub_0000000140667940(p->parent, &temp);
        rect.origin = nullptr;
        rect.size.x = temp.size.x;
        rect.size.y = temp.size.y;
    }
    else
        rect = p->rect;
    return rect;
}

// Moves the scroll bar: a position of 0 or 1 is passed straight on; anything else is replaced by nOffset as a
// fraction of the content's overflow height, when the content overflows.
// 0x000000014065A160
void sub_000000014065A160(Layout_14065A160* p, float fPosition, int nOffset)
{
    Owner_688CF0* pScroll = p->pScroll;
    if (!pScroll)
        return;
    if (fPosition != 1.0f && fPosition != 0.0f)
    {
        int nContentHeight = p->pContent ? GetRect_14065A160(p->pContent).size.y : 0;
        int nOverflow = nContentHeight - GetRect_14065A160(p).size.y;
        if (nOverflow)
            fPosition = (float)nOffset / (float)nOverflow;
    }
    sub_0000000140688CF0(pScroll, fPosition, true);
}
