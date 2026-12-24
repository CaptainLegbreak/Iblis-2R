// FreeType's FT_Select_Metrics, with FT_DivFix inlined.

typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef unsigned long long FT_UInt64;

#define FT_MOVE_SIGN(x_unsigned, x, s) \
    do                                   \
    {                                    \
        if (x < 0)                       \
        {                                \
            x_unsigned = 0U - (x_unsigned); \
            s = -s;                      \
        }                                \
    } while (0)

#define NEG_LONG(a) (FT_Long)(0UL - (FT_ULong)(a))

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, q;
    FT_Long q_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;

    FT_MOVE_SIGN(a, a_, s);
    FT_MOVE_SIGN(b, b_, s);

    q = b > 0 ? ((a << 16) + (b >> 1)) / b : 0x7FFFFFFFUL;

    q_ = (FT_Long)q;

    return s < 0 ? NEG_LONG(q_) : q_;
}

struct FT_Bitmap_Size
{
    FT_Short height;   // 0x00
    FT_Short width;   // 0x02
    FT_Pos size;   // 0x04
    FT_Pos x_ppem;   // 0x08
    FT_Pos y_ppem;   // 0x0C
};

struct FT_Size_Metrics
{
    FT_UShort x_ppem;   // 0x00
    FT_UShort y_ppem;   // 0x02
    FT_Fixed x_scale;   // 0x04
    FT_Fixed y_scale;   // 0x08
    FT_Pos ascender;   // 0x0C
    FT_Pos descender;   // 0x10
    FT_Pos height;   // 0x14
    FT_Pos max_advance;   // 0x18
};

struct FT_SizeRec
{
    void* face;   // 0x00
    void* generic[2];   // 0x08
    FT_Size_Metrics metrics;   // 0x18
};

struct FT_FaceRec
{
    FT_Long num_faces;   // 0x00
    FT_Long face_index;   // 0x04
    FT_Long face_flags;   // 0x08
    char aPad0C[0x24];   // 0x0C
    FT_Bitmap_Size* available_sizes;   // 0x30
    char aPad38[0x30];   // 0x38
    FT_UShort units_per_EM;   // 0x68
    char aPad6A[0x16];   // 0x6A
    FT_SizeRec* size;   // 0x80
};

#define FT_FACE_FLAG_SCALABLE (1L << 0)
#define FT_IS_SCALABLE(face) ((face)->face_flags & FT_FACE_FLAG_SCALABLE)

void sub_0000000140965100(FT_FaceRec* face, FT_Size_Metrics* metrics);   // 0x0000000140965100

// 0x00000001409651B0
void FT_Select_Metrics(FT_FaceRec* face, FT_ULong strike_index)
{
    FT_Size_Metrics* metrics;
    FT_Bitmap_Size* bsize;

    metrics = &face->size->metrics;
    bsize = face->available_sizes + strike_index;

    metrics->x_ppem = (FT_UShort)((bsize->x_ppem + 32) >> 6);
    metrics->y_ppem = (FT_UShort)((bsize->y_ppem + 32) >> 6);

    if (FT_IS_SCALABLE(face))
    {
        metrics->x_scale = FT_DivFix(bsize->x_ppem, face->units_per_EM);
        metrics->y_scale = FT_DivFix(bsize->y_ppem, face->units_per_EM);

        sub_0000000140965100(face, metrics);
    }
    else
    {
        metrics->x_scale = 1L << 16;
        metrics->y_scale = 1L << 16;
        metrics->ascender = bsize->y_ppem;
        metrics->descender = 0;
        metrics->height = bsize->height << 6;
        metrics->max_advance = bsize->x_ppem;
    }
}
