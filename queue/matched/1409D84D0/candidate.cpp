typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef long long FT_Int64;
typedef unsigned long long FT_UInt64;
typedef unsigned short FT_UShort;
typedef int FT_Error;

#define FT_MOVE_SIGN(x, x_unsigned, s) \
    do                                   \
    {                                    \
        if (x < 0)                       \
        {                                \
            x_unsigned = 0U - (x_unsigned); \
            s = -s;                      \
        }                                \
    } while (0)
#define NEG_LONG(a) (FT_Long)(0UL - (FT_ULong)(a))
#define FT_PIX_FLOOR(x) ((x) & ~63)
#define FT_PIX_ROUND(x) FT_PIX_FLOOR((x) + 32)

// FreeType FT_MulFix (ftcalc.c, 64-bit path)
static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)((ab + 0x8000L - (ab < 0)) >> 16);
}
// FreeType FT_MulDiv (ftcalc.c, 64-bit path)
static __forceinline FT_Long FT_MulDiv(FT_Long a_, FT_Long b_, FT_Long c_)
{
    FT_Int s = 1;
    FT_UInt64 a, b, c, d;
    FT_Long d_;

    a = (FT_UInt64)a_;
    b = (FT_UInt64)b_;
    c = (FT_UInt64)c_;

    FT_MOVE_SIGN(a_, a, s);
    FT_MOVE_SIGN(b_, b, s);
    FT_MOVE_SIGN(c_, c, s);

    d = c > 0 ? (a * b + (c >> 1)) / c : 0x7FFFFFFFUL;

    d_ = (FT_Long)d;

    return s < 0 ? NEG_LONG(d_) : d_;
}

// FreeType FT_Vector
struct FT_Vector_FT
{
    FT_Pos x;
    FT_Pos y;
};
typedef FT_Vector_FT FT_Vector;
struct FT_FaceRec_Kern2_FT;
// FreeType FT_Driver_ClassRec, up to get_kerning
struct FT_Driver_ClassRec_FT
{
    char unk0x00[0x80];
    FT_Error (*get_kerning)(FT_FaceRec_Kern2_FT* face, FT_UInt left_glyph, FT_UInt right_glyph, FT_Vector* kerning);   // 0x80
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_FT
{
    char root[0x18];                        // 0x00 (FT_ModuleRec)
    FT_Driver_ClassRec_FT* clazz;           // 0x18
};
// FreeType FT_Size_Metrics
struct FT_Size_Metrics_FT
{
    FT_UShort x_ppem;                       // 0x00
    FT_UShort y_ppem;                       // 0x02
    FT_Fixed x_scale;                       // 0x04
    FT_Fixed y_scale;                       // 0x08
};
// FreeType FT_SizeRec, up to metrics
struct FT_SizeRec_FT
{
    void* face;                             // 0x00
    char generic[0x10];                     // 0x08
    FT_Size_Metrics_FT metrics;             // 0x18
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_Kern2_FT
{
    char unk0x00[0x80];
    FT_SizeRec_FT* size;                    // 0x80
    char unk0x88[0x90 - 0x88];
    FT_DriverRec_FT* driver;                // 0x90
};
typedef FT_FaceRec_Kern2_FT* FT_Face;

// FreeType FT_Get_Kerning (ftobjs.c). Every caller passes FT_KERNING_DEFAULT, which the whole-program
// optimizer folded into the body, so kern_mode is never read.
// 0x00000001409D84D0
FT_Error sub_00000001409D84D0(FT_Face face, FT_UInt left_glyph, FT_UInt right_glyph, FT_UInt kern_mode, FT_Vector* akerning)
{
    FT_Error error = 0;
    FT_DriverRec_FT* driver;

    (void)kern_mode;

    if (!face)
        return 0x23;

    if (!akerning)
        return 6;

    driver = face->driver;

    akerning->x = 0;
    akerning->y = 0;

    if (driver->clazz->get_kerning)
    {
        error = driver->clazz->get_kerning(face, left_glyph, right_glyph, akerning);
        if (!error)
        {
            akerning->x = FT_MulFix(akerning->x, face->size->metrics.x_scale);
            akerning->y = FT_MulFix(akerning->y, face->size->metrics.y_scale);

            if (face->size->metrics.x_ppem < 25)
                akerning->x = FT_MulDiv(akerning->x, face->size->metrics.x_ppem, 25);
            if (face->size->metrics.y_ppem < 25)
                akerning->y = FT_MulDiv(akerning->y, face->size->metrics.y_ppem, 25);

            akerning->x = FT_PIX_ROUND(akerning->x);
            akerning->y = FT_PIX_ROUND(akerning->y);
        }
    }

    return error;
}
