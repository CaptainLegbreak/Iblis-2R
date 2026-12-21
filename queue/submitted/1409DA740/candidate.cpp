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
// FreeType gray_TWorker (ftgrays.c), only what this function uses
struct gray_TWorker_FT
{
    char unk0x000[0x170];
    int outline_flags;                      // 0x170 (outline.flags)
    unsigned char* target_origin;           // 0x178 (target.origin)
    int target_pitch;                       // 0x180 (target.pitch)
    FT_SpanFunc render_span;                // 0x188
    void* render_span_data;                 // 0x190
};
typedef gray_TWorker_FT* gray_PWorker;
#define ras (*worker)

// FreeType gray_hline (ftgrays.c)
// 0x00000001409DA740
void sub_00000001409DA740(gray_PWorker worker, TCoord x, TCoord y, TArea coverage, TCoord acount)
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
