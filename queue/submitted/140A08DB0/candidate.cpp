// ft_var_get_value_pointer from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_MAKE_TAG( _x1, _x2, _x3, _x4 ) \
          (FT_Tag)                        \
          ( ( (FT_ULong)_x1 << 24 ) |     \
            ( (FT_ULong)_x2 << 16 ) |     \
            ( (FT_ULong)_x3 <<  8 ) |     \
              (FT_ULong)_x4         )
#define MVAR_TAG_GASP_0  FT_MAKE_TAG( 'g', 's', 'p', '0' )
#define MVAR_TAG_GASP_1  FT_MAKE_TAG( 'g', 's', 'p', '1' )
#define MVAR_TAG_GASP_2  FT_MAKE_TAG( 'g', 's', 'p', '2' )
#define MVAR_TAG_GASP_3  FT_MAKE_TAG( 'g', 's', 'p', '3' )
#define MVAR_TAG_GASP_4  FT_MAKE_TAG( 'g', 's', 'p', '4' )
#define MVAR_TAG_GASP_5  FT_MAKE_TAG( 'g', 's', 'p', '5' )
#define MVAR_TAG_GASP_6  FT_MAKE_TAG( 'g', 's', 'p', '6' )
#define MVAR_TAG_GASP_7  FT_MAKE_TAG( 'g', 's', 'p', '7' )
#define MVAR_TAG_GASP_8  FT_MAKE_TAG( 'g', 's', 'p', '8' )
#define MVAR_TAG_GASP_9  FT_MAKE_TAG( 'g', 's', 'p', '9' )
#define NULL  0
#define GX_GASP_CASE( idx )                                       \
          case MVAR_TAG_GASP_ ## idx :                            \
            if ( idx < face->gasp.numRanges - 1 )                 \
              p = (FT_Short*)&face->gasp.gaspRanges[idx].maxPPEM; \
            else                                                  \
              p = NULL;                                           \
            break
#define MVAR_TAG_CPHT  FT_MAKE_TAG( 'c', 'p', 'h', 't' )
#define MVAR_TAG_HASC  FT_MAKE_TAG( 'h', 'a', 's', 'c' )
#define MVAR_TAG_HCLA  FT_MAKE_TAG( 'h', 'c', 'l', 'a' )
#define MVAR_TAG_HCLD  FT_MAKE_TAG( 'h', 'c', 'l', 'd' )
#define MVAR_TAG_HCOF  FT_MAKE_TAG( 'h', 'c', 'o', 'f' )
#define MVAR_TAG_HCRN  FT_MAKE_TAG( 'h', 'c', 'r', 'n' )
#define MVAR_TAG_HCRS  FT_MAKE_TAG( 'h', 'c', 'r', 's' )
#define MVAR_TAG_HDSC  FT_MAKE_TAG( 'h', 'd', 's', 'c' )
#define MVAR_TAG_HLGP  FT_MAKE_TAG( 'h', 'l', 'g', 'p' )
#define MVAR_TAG_SBXO  FT_MAKE_TAG( 's', 'b', 'x', 'o' )
#define MVAR_TAG_SBXS  FT_MAKE_TAG( 's', 'b', 'x', 's' )
#define MVAR_TAG_SBYO  FT_MAKE_TAG( 's', 'b', 'y', 'o' )
#define MVAR_TAG_SBYS  FT_MAKE_TAG( 's', 'b', 'y', 's' )
#define MVAR_TAG_SPXO  FT_MAKE_TAG( 's', 'p', 'x', 'o' )
#define MVAR_TAG_SPXS  FT_MAKE_TAG( 's', 'p', 'x', 's' )
#define MVAR_TAG_SPYO  FT_MAKE_TAG( 's', 'p', 'y', 'o' )
#define MVAR_TAG_SPYS  FT_MAKE_TAG( 's', 'p', 'y', 's' )
#define MVAR_TAG_STRO  FT_MAKE_TAG( 's', 't', 'r', 'o' )
#define MVAR_TAG_STRS  FT_MAKE_TAG( 's', 't', 'r', 's' )
#define MVAR_TAG_UNDO  FT_MAKE_TAG( 'u', 'n', 'd', 'o' )
#define MVAR_TAG_UNDS  FT_MAKE_TAG( 'u', 'n', 'd', 's' )
#define MVAR_TAG_VASC  FT_MAKE_TAG( 'v', 'a', 's', 'c' )
#define MVAR_TAG_VCOF  FT_MAKE_TAG( 'v', 'c', 'o', 'f' )
#define MVAR_TAG_VCRN  FT_MAKE_TAG( 'v', 'c', 'r', 'n' )
#define MVAR_TAG_VCRS  FT_MAKE_TAG( 'v', 'c', 'r', 's' )
#define MVAR_TAG_VDSC  FT_MAKE_TAG( 'v', 'd', 's', 'c' )
#define MVAR_TAG_VLGP  FT_MAKE_TAG( 'v', 'l', 'g', 'p' )
#define MVAR_TAG_XHGT  FT_MAKE_TAG( 'x', 'h', 'g', 't' )
#define GX_VALUE_CASE( tag, dflt )      \
          case MVAR_TAG_ ## tag :       \
            p = (FT_Short*)&face->dflt; \
            break

typedef unsigned int FT_UInt32;
typedef FT_UInt32 FT_Tag;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned long FT_ULong;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  FT_Short Line_Gap;             /* 0x008 */
  unsigned char  unk0x00A[0x8];  /* 0x00A */
  FT_Short caret_Slope_Rise;     /* 0x012 */
  FT_Short caret_Slope_Run;      /* 0x014 */
  FT_Short caret_Offset;         /* 0x016 */
  unsigned char  unk0x018[0x20]; /* 0x018 */
} TT_HoriHeader;
typedef struct TT_VertHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  FT_Short Line_Gap;             /* 0x008 */
  unsigned char  unk0x00A[0x8];  /* 0x00A */
  FT_Short caret_Slope_Rise;     /* 0x012 */
  FT_Short caret_Slope_Run;      /* 0x014 */
  FT_Short caret_Offset;         /* 0x016 */
  unsigned char  unk0x018[0x20]; /* 0x018 */
} TT_VertHeader;
typedef struct TT_OS2_
{
  unsigned char  unk0x000[0xA];  /* 0x000 */
  FT_Short ySubscriptXSize;      /* 0x00A */
  FT_Short ySubscriptYSize;      /* 0x00C */
  FT_Short ySubscriptXOffset;    /* 0x00E */
  FT_Short ySubscriptYOffset;    /* 0x010 */
  FT_Short ySuperscriptXSize;    /* 0x012 */
  FT_Short ySuperscriptYSize;    /* 0x014 */
  FT_Short ySuperscriptXOffset;  /* 0x016 */
  FT_Short ySuperscriptYOffset;  /* 0x018 */
  FT_Short yStrikeoutSize;       /* 0x01A */
  FT_Short yStrikeoutPosition;   /* 0x01C */
  unsigned char  unk0x01E[0x28]; /* 0x01E */
  FT_Short sTypoAscender;        /* 0x046 */
  FT_Short sTypoDescender;       /* 0x048 */
  FT_Short sTypoLineGap;         /* 0x04A */
  FT_UShort usWinAscent;         /* 0x04C */
  FT_UShort usWinDescent;        /* 0x04E */
  unsigned char  unk0x050[0x8];  /* 0x050 */
  FT_Short sxHeight;             /* 0x058 */
  FT_Short sCapHeight;           /* 0x05A */
  unsigned char  unk0x05C[0xC];  /* 0x05C */
} TT_OS2;
typedef struct TT_Postscript_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Short underlinePosition;    /* 0x008 */
  FT_Short underlineThickness;   /* 0x00A */
  unsigned char  unk0x00C[0x14]; /* 0x00C */
} TT_Postscript;
typedef struct TT_GaspRangeRec_
{
  FT_UShort maxPPEM;            /* 0x000 */
  unsigned char  unk0x002[0x2]; /* 0x002 */
} TT_GaspRangeRec, *TT_GaspRange;
typedef struct TT_Gasp_
{
  unsigned char  unk0x000[0x2]; /* 0x000 */
  FT_UShort numRanges;          /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  TT_GaspRange gaspRanges;      /* 0x008 */
} TT_GaspRec;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x138]; /* 0x000 */
  TT_HoriHeader horizontal;       /* 0x138 */
  unsigned char  unk0x170[0x28];  /* 0x170 */
  TT_VertHeader vertical;         /* 0x198 */
  unsigned char  unk0x1D0[0x38];  /* 0x1D0 */
  TT_OS2 os2;                     /* 0x208 */
  TT_Postscript postscript;       /* 0x270 */
  unsigned char  unk0x290[0x68];  /* 0x290 */
  TT_GaspRec gasp;                /* 0x2F8 */
  unsigned char  unk0x308[0x188]; /* 0x308 */
} TT_FaceRec;

// 0x0000000140A08DB0
FT_Short* sub_0000000140A08DB0(TT_Face face, FT_ULong mvar_tag)
{
  FT_Short*  p;

  switch ( mvar_tag )
  {
    GX_GASP_CASE( 0 );
    GX_GASP_CASE( 1 );
    GX_GASP_CASE( 2 );
    GX_GASP_CASE( 3 );
    GX_GASP_CASE( 4 );
    GX_GASP_CASE( 5 );
    GX_GASP_CASE( 6 );
    GX_GASP_CASE( 7 );
    GX_GASP_CASE( 8 );
    GX_GASP_CASE( 9 );

    GX_VALUE_CASE( CPHT, os2.sCapHeight );
    GX_VALUE_CASE( HASC, os2.sTypoAscender );
    GX_VALUE_CASE( HCLA, os2.usWinAscent );
    GX_VALUE_CASE( HCLD, os2.usWinDescent );
    GX_VALUE_CASE( HCOF, horizontal.caret_Offset );
    GX_VALUE_CASE( HCRN, horizontal.caret_Slope_Run );
    GX_VALUE_CASE( HCRS, horizontal.caret_Slope_Rise );
    GX_VALUE_CASE( HDSC, os2.sTypoDescender );
    GX_VALUE_CASE( HLGP, os2.sTypoLineGap );
    GX_VALUE_CASE( SBXO, os2.ySubscriptXOffset);
    GX_VALUE_CASE( SBXS, os2.ySubscriptXSize );
    GX_VALUE_CASE( SBYO, os2.ySubscriptYOffset );
    GX_VALUE_CASE( SBYS, os2.ySubscriptYSize );
    GX_VALUE_CASE( SPXO, os2.ySuperscriptXOffset );
    GX_VALUE_CASE( SPXS, os2.ySuperscriptXSize );
    GX_VALUE_CASE( SPYO, os2.ySuperscriptYOffset );
    GX_VALUE_CASE( SPYS, os2.ySuperscriptYSize );
    GX_VALUE_CASE( STRO, os2.yStrikeoutPosition );
    GX_VALUE_CASE( STRS, os2.yStrikeoutSize );
    GX_VALUE_CASE( UNDO, postscript.underlinePosition );
    GX_VALUE_CASE( UNDS, postscript.underlineThickness );
    GX_VALUE_CASE( VASC, vertical.Ascender );
    GX_VALUE_CASE( VCOF, vertical.caret_Offset );
    GX_VALUE_CASE( VCRN, vertical.caret_Slope_Run );
    GX_VALUE_CASE( VCRS, vertical.caret_Slope_Rise );
    GX_VALUE_CASE( VDSC, vertical.Descender );
    GX_VALUE_CASE( VLGP, vertical.Line_Gap );
    GX_VALUE_CASE( XHGT, os2.sxHeight );

  default:
    /* ignore unknown tag */
    p = NULL;
  }

  return p;
}
