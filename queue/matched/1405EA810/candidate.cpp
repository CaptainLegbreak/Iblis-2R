struct Point_1405EA810 { int x, y; };
struct Rect_1405EA810 { union { void* origin; Point_1405EA810 pos; }; Point_1405EA810 size; };

struct Owner_688CF0;
void sub_0000000140619300(Owner_688CF0* pScroll, float fPosition, bool bNotify);   // 0x0000000140619300

struct Layout_1405EA810
{
    char pad[0x30];
    Layout_1405EA810* parent;               // 0x30
    char pad38[0x1A];
    bool inherit;                           // 0x52
    char pad53[0x1D];
    Rect_1405EA810 rect;                    // 0x70
    char pad80[0x40];
    Owner_688CF0* pScroll;              // 0xC0
    char padC8[0x10];
    Layout_1405EA810* pContent;             // 0xD8
};

#define D2_NOINLINE __declspec(noinline)

// 0x00000001405F8000
static D2_NOINLINE Rect_1405EA810* sub_00000001405F8000(Layout_1405EA810* p, Rect_1405EA810* out)
{
    if (p->inherit)
    {
        Rect_1405EA810 temp;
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

static __forceinline Rect_1405EA810 GetRect_1405EA810(Layout_1405EA810* p)
{
    Rect_1405EA810 rect;
    if (p->inherit)
    {
        Rect_1405EA810 temp;
        sub_00000001405F8000(p->parent, &temp);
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
// 0x00000001405EA810
void sub_00000001405EA810(Layout_1405EA810* p, float fPosition, int nOffset)
{
    Owner_688CF0* pScroll = p->pScroll;
    if (!pScroll)
        return;
    if (fPosition != 1.0f && fPosition != 0.0f)
    {
        int nContentHeight = p->pContent ? GetRect_1405EA810(p->pContent).size.y : 0;
        int nOverflow = nContentHeight - GetRect_1405EA810(p).size.y;
        if (nOverflow)
            fPosition = (float)nOffset / (float)nOverflow;
    }
    sub_0000000140619300(pScroll, fPosition, true);
}
