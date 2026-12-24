#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  FT_BEGIN_STMNT                         \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  FT_END_STMNT
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef long FT_Long;
typedef long FT_Fixed;
typedef int FT_Error;

struct FT_FaceRec;
struct FT_FaceRec_;
typedef struct FT_FaceRec_* FT_Face;
struct FT_SizeRec;
struct FT_Size_RequestRec_;
typedef struct FT_Size_RequestRec_* FT_Size_Request;
void FT_Select_Metrics(FT_FaceRec* face, FT_ULong strike_index);   // 0x00000001409D7DC0
void sub_00000001409D7F00(FT_Face face, FT_Size_Request req);    // 0x00000001409D7F00

typedef unsigned __int64 FT_UInt64;
typedef signed int FT_Int;
// 0x00000001409D57E0
static __declspec(noinline) FT_Long sub_00000001409D57E0(FT_Long a_, FT_Long b_, FT_Long c_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

// FreeType PSH_Globals_FuncsRec, up to set_scale
struct PSH_Globals_FuncsRec_SS_FT
{
    void* create;                                                                        // 0x00
    FT_Error (*set_scale)(void* globals, FT_Fixed x_scale, FT_Fixed y_scale, FT_Fixed x_delta, FT_Fixed y_delta);   // 0x08
};
typedef PSH_Globals_FuncsRec_SS_FT* PSH_Globals_Funcs;
// FreeType CFF_SubFontRec, up to font_dict.units_per_em
struct CFF_SubFontRec_SS_FT
{
    char unk0x00[0x44];
    FT_ULong units_per_em;                  // 0x44 (font_dict.units_per_em)
};
typedef CFF_SubFontRec_SS_FT* CFF_SubFont;
// FreeType CFF_InternalRec
struct CFF_InternalRec_FT
{
    void* topfont;                          // 0x000
    void* subfonts[256];                    // 0x008
};
typedef CFF_InternalRec_FT* CFF_Internal;
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_SS_FT
{
    char unk0x000[0x5E0];
    char top_font[0x44];                    // 0x5E0 (a CFF_SubFontRec)
    FT_ULong top_units_per_em;              // 0x624 (top_font.font_dict.units_per_em)
    char unk0x628[0x8B0 - 0x628];
    FT_UInt num_subfonts;                   // 0x8B0
    CFF_SubFont subfonts[256];              // 0x8B8
};
typedef CFF_FontRec_SS_FT* CFF_Font;
struct SFNT_ServiceRec_FT
{
    char unk0x00[0xD0];
    FT_Error (*set_sbit_strike)(void* face, FT_Size_Request req, FT_ULong* strike_index); // 0xD0
};
typedef SFNT_ServiceRec_FT* SFNT_Service_FT;
// FreeType CFF_FaceRec, only what this function uses
struct CFF_FaceRec_SS_FT
{
    char unk0x000[8];
    int face_flags;                         // 0x008
    char unk0x00C[0x2D0 - 0x0C];
    SFNT_Service_FT sfnt;                   // 0x2D0
    char unk0x2D8[0x3A8 - 0x2D8];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
// FreeType FT_Size_InternalRec, up to module_data
struct FT_Size_InternalRec_SI_FT
{
    void* module_data;                      // 0x00
};
// FreeType CFF_SizeRec (an FT_SizeRec), only what this function uses
struct CFF_SizeRec_FT
{
    CFF_FaceRec_SS_FT* face;                // 0x00
    char unk0x08[0x1C - 0x8];
    FT_Fixed x_scale;                       // 0x1C (metrics.x_scale)
    FT_Fixed y_scale;                       // 0x20 (metrics.y_scale)
    char unk0x24[0x38 - 0x24];
    FT_Size_InternalRec_SI_FT* internal;    // 0x38
    FT_ULong strike_index;                  // 0x40
};
typedef CFF_SizeRec_FT* CFF_Size;
typedef CFF_SizeRec_FT* FT_Size;

struct Context_1409E2C30;
void* sub_00000001409E2C30(Context_1409E2C30* pContext);   // 0x00000001409E2C30

static __forceinline void cff_apply_scaling(CFF_Size cffsize, PSH_Globals_Funcs funcs)
{
    CFF_FaceRec_SS_FT* face = cffsize->face;
    CFF_Font font = face->extra_data;
    CFF_Internal internal = (CFF_Internal)cffsize->internal->module_data;

    FT_Long top_upm = (FT_Long)font->top_units_per_em;
    FT_UInt i;

    funcs->set_scale(internal->topfont, cffsize->x_scale, cffsize->y_scale, 0, 0);

    for (i = font->num_subfonts; i > 0; i--)
    {
        CFF_SubFont sub = font->subfonts[i - 1];
        FT_Long sub_upm = (FT_Long)sub->units_per_em;
        FT_Fixed x_scale, y_scale;

        if (top_upm != sub_upm)
        {
            x_scale = sub_00000001409D57E0(cffsize->x_scale, top_upm, sub_upm);
            y_scale = sub_00000001409D57E0(cffsize->y_scale, top_upm, sub_upm);
        }
        else
        {
            x_scale = cffsize->x_scale;
            y_scale = cffsize->y_scale;
        }

        funcs->set_scale(internal->subfonts[i - 1], x_scale, y_scale, 0, 0);
    }
}

static __forceinline FT_Error cff_size_select_local(CFF_Size cffsize, FT_ULong strike_index)
{
    PSH_Globals_Funcs funcs;

    cffsize->strike_index = strike_index;

    FT_Select_Metrics((FT_FaceRec*)cffsize->face, strike_index);

    funcs = (PSH_Globals_Funcs)sub_00000001409E2C30((Context_1409E2C30*)cffsize);

    if (funcs)
        cff_apply_scaling(cffsize, funcs);

    return 0;
}

// FreeType cff_size_request (cffobjs.c)
// 0x00000001409E3180
FT_Error sub_00000001409E3180(FT_Size size, FT_Size_Request req)
{
    CFF_Size cffsize = (CFF_Size)size;
    PSH_Globals_Funcs funcs;

    if (cffsize->face->face_flags & 2)
    {
        FT_ULong strike_index;

        if (cffsize->face->sfnt->set_sbit_strike(cffsize->face, req, &strike_index))
            cffsize->strike_index = 0xFFFFFFFFUL;
        else
            return cff_size_select_local(cffsize, strike_index);
    }

    sub_00000001409D7F00((FT_Face)cffsize->face, req);

    funcs = (PSH_Globals_Funcs)sub_00000001409E2C30((Context_1409E2C30*)cffsize);

    if (funcs)
        cff_apply_scaling(cffsize, funcs);

    return 0;
}
