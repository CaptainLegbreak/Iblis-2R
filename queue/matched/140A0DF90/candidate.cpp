// Ins_MD from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define PROJECT( v1, v2 )                                   \
          exc->func_project( exc,                           \
                             SUB_LONG( (v1)->x, (v2)->x ),  \
                             SUB_LONG( (v1)->y, (v2)->y ) )
#define DUALPROJ( v1, v2 )                                   \
          exc->func_dualproj( exc,                           \
                              SUB_LONG( (v1)->x, (v2)->x ),  \
                              SUB_LONG( (v1)->y, (v2)->y ) )
#define FAST_DUALPROJ( v )                          \
          exc->func_dualproj( exc, (v)->x, (v)->y )

enum
{
  FT_Err_Invalid_Reference = 0x86
};

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Fixed x_scale;              /* 0x004 */
  FT_Fixed y_scale;              /* 0x008 */
  unsigned char  unk0x00C[0x10]; /* 0x00C */
} FT_Size_Metrics;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x2];  /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  FT_Vector* orus;               /* 0x020 */
  unsigned char  unk0x028[0x18]; /* 0x028 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x3C]; /* 0x000 */
  FT_UShort gep0;                /* 0x03C */
  FT_UShort gep1;                /* 0x03E */
  unsigned char  unk0x040[0x4];  /* 0x040 */
} TT_GraphicsState;
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                   /* 0x000 */
  FT_Error error;                                  /* 0x018 */
  unsigned char  unk0x01C[0x1C];                   /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x4];                    /* 0x178 */
  FT_Size_Metrics metrics;                         /* 0x17C */
  unsigned char  unk0x198[0x28];                   /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x14];                   /* 0x204 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0xFC];                   /* 0x219 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0x12];                   /* 0x316 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  unsigned char  unk0x340[0x48];                   /* 0x340 */
} TT_ExecContextRec;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// 0x0000000140A0DF90
void sub_0000000140A0DF90(TT_ExecContext exc, FT_Long* args)
{
  FT_UShort   K, L;
  FT_F26Dot6  D;

  K = (FT_UShort)args[1];
  L = (FT_UShort)args[0];

  if ( BOUNDS( L, exc->zp0.n_points ) ||
       BOUNDS( K, exc->zp1.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    D = 0;
  }
  else
  {
    if ( exc->opcode & 1 )
      D = PROJECT( exc->zp0.cur + L, exc->zp1.cur + K );
    else
    {
      /* XXX: UNDOCUMENTED: twilight zone special case */

      if ( exc->GS.gep0 == 0 || exc->GS.gep1 == 0 )
      {
        FT_Vector*  vec1 = exc->zp0.org + L;
        FT_Vector*  vec2 = exc->zp1.org + K;

        D = DUALPROJ( vec1, vec2 );
      }
      else
      {
        FT_Vector*  vec1 = exc->zp0.orus + L;
        FT_Vector*  vec2 = exc->zp1.orus + K;

        if ( exc->metrics.x_scale == exc->metrics.y_scale )
        {
          /* this should be faster */
          D = DUALPROJ( vec1, vec2 );
          D = FT_MulFix( D, exc->metrics.x_scale );
        }
        else
        {
          FT_Vector  vec;

          vec.x = FT_MulFix( vec1->x - vec2->x, exc->metrics.x_scale );
          vec.y = FT_MulFix( vec1->y - vec2->y, exc->metrics.y_scale );

          D = FAST_DUALPROJ( &vec );
        }
      }
    }
  }

  args[0] = D;
}
