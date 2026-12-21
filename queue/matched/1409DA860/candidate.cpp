extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef int TCoord;
typedef long TArea;

// FreeType FT_Span
struct FT_Span_FT
{
    short x;
    unsigned short len;
    unsigned char coverage;
};
typedef void (*FT_SpanFunc)(int y, int count, const FT_Span_FT* spans, void* user);
// FreeType TCell (ftgrays.c)
struct TCell_FT
{
    TCoord x;                               // 0x00
    TCoord cover;                           // 0x04
    TArea area;                             // 0x08
    TCell_FT* next;                         // 0x10
};
typedef TCell_FT* PCell;
// FreeType gray_TWorker (ftgrays.c), only what this function uses
struct gray_TWorker_FT
{
    char unk0x000[0x108];
    TCoord min_ex;                          // 0x108
    TCoord max_ex;                          // 0x10C
    TCoord min_ey;                          // 0x110
    TCoord max_ey;                          // 0x114
    char unk0x118[0x128 - 0x118];
    PCell* ycells;                          // 0x128
    char unk0x130[0x170 - 0x130];
    int outline_flags;                      // 0x170 (outline.flags)
    unsigned char* target_origin;           // 0x178 (target.origin)
    int target_pitch;                       // 0x180 (target.pitch)
    FT_SpanFunc render_span;                // 0x188
    void* render_span_data;                 // 0x190
};
typedef gray_TWorker_FT* gray_PWorker;
#define ras (*worker)

void sub_00000001409DA740(gray_PWorker worker, TCoord x, TCoord y, TArea coverage, TCoord acount);   // 0x00000001409DA740

// FreeType gray_hline (ftgrays.c), the copy LTCG inlined for single-pixel spans
static __forceinline void gray_hline(gray_PWorker worker, TCoord x, TCoord y, TArea coverage, TCoord acount)
{
    coverage >>= 8 * 2 + 1 - 8;

    if (coverage < 0)
        coverage = ~coverage;

    if (ras.outline_flags & 2)
    {
        coverage &= 511;

        if (coverage >= 256)
            coverage = 511 - coverage;
    }
    else
    {
        if (coverage >= 256)
            coverage = 255;
    }

    if (ras.render_span)
    {
        FT_Span_FT span;

        span.x = (short)x;
        span.len = (unsigned short)acount;
        span.coverage = (unsigned char)coverage;

        ras.render_span(y, 1, &span, ras.render_span_data);
    }
    else
    {
        unsigned char* q = ras.target_origin - ras.target_pitch * y + x;
        unsigned char c = (unsigned char)coverage;

        switch (acount)
        {
        case 7:
            *q++ = c;
        case 6:
            *q++ = c;
        case 5:
            *q++ = c;
        case 4:
            *q++ = c;
        case 3:
            *q++ = c;
        case 2:
            *q++ = c;
        case 1:
            *q = c;
        case 0:
            break;
        default:
            memset(q, c, (unsigned long long)acount);
        }
    }
}

// FreeType gray_sweep (ftgrays.c)
// 0x00000001409DA860
void sub_00000001409DA860(gray_PWorker worker)
{
    int y;

    for (y = ras.min_ey; y < ras.max_ey; y++)
    {
        PCell cell = ras.ycells[y - ras.min_ey];
        TCoord x = ras.min_ex;
        TArea cover = 0;
        TArea area;

        for (; cell != 0; cell = cell->next)
        {
            if (cover != 0 && cell->x > x)
                sub_00000001409DA740(worker, x, y, cover, cell->x - x);

            cover += (TArea)cell->cover * (256 * 2);
            area = cover - cell->area;

            if (area != 0 && cell->x >= ras.min_ex)
                gray_hline(worker, cell->x, y, area, 1);

            x = cell->x + 1;
        }

        if (cover != 0)
            sub_00000001409DA740(worker, x, y, cover, ras.max_ex - x);
    }
}
