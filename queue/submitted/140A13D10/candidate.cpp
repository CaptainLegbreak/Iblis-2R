// FreeType (src/truetype/ttobjs.c): tt_size_reset, with FT_MulFix and FT_DivFix (ftcalc.c, 64-bit paths) inlined.
typedef long FT_Long;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef long FT_F26Dot6;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned char FT_Bool;
typedef int FT_Error;
typedef int FT_Int;
typedef long long FT_Int64;
typedef unsigned long long FT_UInt64;

#define FT_PIX_ROUND(x) (((x) + 32) & -64)

static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}

#define FT_MOVE_SIGN(x_, x, s) \
    do                         \
    {                          \
        if (x_ < 0)            \
        {                      \
            x = 0 - x;         \
            s = -s;            \
        }                      \
    } while (0)

// The b > 0 test is written as an if/else (as older FreeType releases spell it); the ternary allocates one register differently.
static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN(a_, a, s);
    FT_MOVE_SIGN(b_, b, s);

    if (b > 0)
        q = ((a << 16) + (b >> 1)) / b;
    else
        q = 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? -q_ : q_;
}

struct FT_Size_Metrics
{
    FT_UShort x_ppem;           // 0x00
    FT_UShort y_ppem;           // 0x02
    FT_Fixed x_scale;           // 0x04
    FT_Fixed y_scale;           // 0x08
    FT_Pos ascender;            // 0x0C
    FT_Pos descender;           // 0x10
    FT_Pos height;              // 0x14
    FT_Pos max_advance;         // 0x18
};

struct TT_Face_0000000140A13D10
{
    char pad000[0x68];
    FT_UShort units_per_EM;     // 0x068  root.units_per_EM
    FT_Short ascender;          // 0x06A
    FT_Short descender;         // 0x06C
    FT_Short height;            // 0x06E
    FT_Short max_advance_width; // 0x070
    char pad072[0x110 - 0x72];
    FT_UShort header_Flags;     // 0x110  header.Flags
    char pad112[0x3C8 - 0x112];
    FT_Bool is_cff2;            // 0x3C8
};

struct TT_Size_Metrics
{
    FT_Long x_ratio;            // 0x00
    FT_Long y_ratio;            // 0x04
    FT_UShort ppem;             // 0x08
    FT_Long ratio;              // 0x0C
    FT_Fixed scale;             // 0x10
    FT_F26Dot6 compensations[4];    // 0x14
    FT_Bool valid;              // 0x24
    FT_Bool rotated;            // 0x25
    FT_Bool stretched;          // 0x26
};

struct TT_SizeRec_0000000140A13D10
{
    TT_Face_0000000140A13D10* face;     // 0x000  root.face
    char pad008[0x10];
    FT_Size_Metrics metrics;            // 0x018  root.metrics
    char pad034[0x0C];
    FT_Size_Metrics* pmetrics;          // 0x040  metrics
    FT_Size_Metrics hinted_metrics;     // 0x048
    TT_Size_Metrics ttmetrics;          // 0x064
    char pad08C[0x19C - 0x8C];
    FT_Long cvt_ready;                  // 0x19C
};

// 0x0000000140A13D10
FT_Error sub_0000000140A13D10(TT_SizeRec_0000000140A13D10* size, FT_Bool only_height)
{
    TT_Face_0000000140A13D10* face;
    FT_Size_Metrics* size_metrics;

    face = size->face;

    if (face->is_cff2)
        return 0;

    size->ttmetrics.valid = 0;

    size_metrics = &size->hinted_metrics;

    *size_metrics = size->metrics;

    if (size_metrics->x_ppem < 1 || size_metrics->y_ppem < 1)
        return 0x97;

    if (face->header_Flags & 8)
    {
        size_metrics->ascender = FT_PIX_ROUND(FT_MulFix(face->ascender, size_metrics->y_scale));
        size_metrics->descender = FT_PIX_ROUND(FT_MulFix(face->descender, size_metrics->y_scale));
        size_metrics->height = FT_PIX_ROUND(FT_MulFix(face->height, size_metrics->y_scale));
    }

    size->ttmetrics.valid = 1;

    if (only_height)
        return 0;

    if (face->header_Flags & 8)
    {
        size_metrics->x_scale = FT_DivFix(size_metrics->x_ppem << 6, face->units_per_EM);
        size_metrics->y_scale = FT_DivFix(size_metrics->y_ppem << 6, face->units_per_EM);

        size_metrics->max_advance = FT_PIX_ROUND(FT_MulFix(face->max_advance_width, size_metrics->x_scale));
    }

    if (size_metrics->x_ppem >= size_metrics->y_ppem)
    {
        size->ttmetrics.scale = size_metrics->x_scale;
        size->ttmetrics.ppem = size_metrics->x_ppem;
        size->ttmetrics.x_ratio = 0x10000L;
        size->ttmetrics.y_ratio = FT_DivFix(size_metrics->y_ppem, size_metrics->x_ppem);
    }
    else
    {
        size->ttmetrics.scale = size_metrics->y_scale;
        size->ttmetrics.ppem = size_metrics->y_ppem;
        size->ttmetrics.x_ratio = FT_DivFix(size_metrics->x_ppem, size_metrics->y_ppem);
        size->ttmetrics.y_ratio = 0x10000L;
    }

    size->pmetrics = size_metrics;

    size->cvt_ready = -1;

    return 0;
}
