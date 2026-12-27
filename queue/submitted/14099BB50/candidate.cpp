// Ins_SHZ from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define FAILURE  1
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define PROJECT( v1, v2 )                                   \
          exc->func_project( exc,                           \
                             SUB_LONG( (v1)->x, (v2)->x ),  \
                             SUB_LONG( (v1)->y, (v2)->y ) )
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
#define SUCCESS  0
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define TT_INTERPRETER_VERSION_40  40
#define SUBPIXEL_HINTING_MINIMAL                                             \
          ( ((TT_Driver)FT_FACE_DRIVER( exc->face ))->interpreter_version == \
            TT_INTERPRETER_VERSION_40 )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define FT_CURVE_TAG_TOUCH_X       8
#define FT_CURVE_TAG_TOUCH_Y      16
#define FALSE  0

enum
{
  FT_Err_Invalid_Reference = 0x86
};

typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef int FT_Error;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x90]; /* 0x000 */
  FT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x40]; /* 0x098 */
} FT_FaceRec;
typedef struct FT_DriverRec_  FT_DriverRec;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_  TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC]; /* 0x000 */
  FT_UShort n_points;           /* 0x00C */
  FT_Short n_contours;          /* 0x00E */
  FT_Vector* org;               /* 0x010 */
  FT_Vector* cur;               /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
  FT_Byte* tags;                /* 0x028 */
  FT_UShort* contours;          /* 0x030 */
  FT_UShort first_point;        /* 0x038 */
  unsigned char  unk0x03A[0x6]; /* 0x03A */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x2];  /* 0x000 */
  FT_UShort rp1;                 /* 0x002 */
  FT_UShort rp2;                 /* 0x004 */
  unsigned char  unk0x006[0x8];  /* 0x006 */
  FT_UnitVector freeVector;      /* 0x00E */
  unsigned char  unk0x012[0x2E]; /* 0x012 */
  FT_UShort gep2;                /* 0x040 */
  unsigned char  unk0x042[0x2];  /* 0x042 */
} TT_GraphicsState;
typedef struct TT_DriverRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_UInt interpreter_version;   /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
} TT_DriverRec;
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                    /* 0x000 */
  unsigned char  unk0x008[0x10];                   /* 0x008 */
  FT_Error error;                                  /* 0x018 */
  unsigned char  unk0x01C[0x1C];                   /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x48];                   /* 0x178 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x14];                   /* 0x204 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0xFC];                   /* 0x219 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0x2];                    /* 0x316 */
  FT_Long F_dot_P;                                 /* 0x318 */
  unsigned char  unk0x31C[0xC];                    /* 0x31C */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  unsigned char  unk0x340[0x33];                   /* 0x340 */
  FT_Bool backward_compatibility;                  /* 0x373 */
  FT_Bool iupx_called;                             /* 0x374 */
  FT_Bool iupy_called;                             /* 0x375 */
  unsigned char  unk0x376[0x12];                   /* 0x376 */
} TT_ExecContextRec;

// FT_MulDiv
// 0x0000000140962BD0
static __declspec(noinline) FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_)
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

static __forceinline FT_Bool Compute_Point_Displacement(TT_ExecContext exc, FT_F26Dot6* x, FT_F26Dot6* y, TT_GlyphZone zone, FT_UShort* refp)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        p;
  FT_F26Dot6       d;

  if ( exc->opcode & 1 )
  {
    zp = exc->zp0;
    p  = exc->GS.rp1;
  }
  else
  {
    zp = exc->zp1;
    p  = exc->GS.rp2;
  }

  if ( BOUNDS( p, zp.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    *refp = 0;
    return FAILURE;
  }

  *zone = zp;
  *refp = p;

  d = PROJECT( zp.cur + p, zp.org + p );

  *x = sub_0000000140962BD0( d, (FT_Long)exc->GS.freeVector.x, exc->F_dot_P );
  *y = sub_0000000140962BD0( d, (FT_Long)exc->GS.freeVector.y, exc->F_dot_P );

  return SUCCESS;
}

static __forceinline void Move_Zp2_Point(TT_ExecContext exc, FT_UShort point, FT_F26Dot6 dx, FT_F26Dot6 dy, FT_Bool touch)
{
  if ( exc->GS.freeVector.x != 0 )
  {
    if ( !( SUBPIXEL_HINTING_MINIMAL    &&
            exc->backward_compatibility ) )
      exc->zp2.cur[point].x = ADD_LONG( exc->zp2.cur[point].x, dx );

    if ( touch )
      exc->zp2.tags[point] |= FT_CURVE_TAG_TOUCH_X;
  }

  if ( exc->GS.freeVector.y != 0 )
  {
    if ( !( SUBPIXEL_HINTING_MINIMAL    &&
            exc->backward_compatibility &&
            exc->iupx_called            &&
            exc->iupy_called            ) )
      exc->zp2.cur[point].y = ADD_LONG( exc->zp2.cur[point].y, dy );

    if ( touch )
      exc->zp2.tags[point] |= FT_CURVE_TAG_TOUCH_Y;
  }
}

// 0x000000014099BB50
void sub_000000014099BB50(TT_ExecContext exc, FT_Long* args)
{
  TT_GlyphZoneRec  zp;
  FT_UShort        refp;
  FT_F26Dot6       dx, dy;

  FT_UShort        limit, i;

  if ( BOUNDS( args[0], 2 ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  if ( Compute_Point_Displacement( exc, &dx, &dy, &zp, &refp ) )
    return;

  /* XXX: UNDOCUMENTED! SHZ doesn't move the phantom points.     */
  /*      Twilight zone has no real contours, so use `n_points'. */
  /*      Normal zone's `n_points' includes phantoms, so must    */
  /*      use end of last contour.                               */
  if ( exc->GS.gep2 == 0 )
    limit = (FT_UShort)exc->zp2.n_points;
  else if ( exc->GS.gep2 == 1 && exc->zp2.n_contours > 0 )
    limit = (FT_UShort)( exc->zp2.contours[exc->zp2.n_contours - 1] + 1 );
  else
    limit = 0;

  /* XXX: UNDOCUMENTED! SHZ doesn't touch the points */
  for ( i = 0; i < limit; i++ )
  {
    if ( zp.cur != exc->zp2.cur || refp != i )
      Move_Zp2_Point( exc, i, dx, dy, FALSE );
  }
}
