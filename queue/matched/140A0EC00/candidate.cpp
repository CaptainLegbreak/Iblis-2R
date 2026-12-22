// Ins_MIAP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define BOUNDSL( x, n )  ( (FT_ULong)(x) >= (FT_ULong)(n) )
#define FAST_PROJECT( v )                          \
          exc->func_project( exc, (v)->x, (v)->y )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )

enum
{
  FT_Err_Invalid_Reference = 0x86
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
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
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x2];  /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  unsigned char  unk0x020[0x20]; /* 0x020 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                  /* 0x000 */
  FT_UShort rp1;                  /* 0x002 */
  unsigned char  unk0x004[0xA];   /* 0x004 */
  FT_UnitVector freeVector;       /* 0x00E */
  unsigned char  unk0x012[0x12];  /* 0x012 */
  FT_F26Dot6 control_value_cutin; /* 0x024 */
  unsigned char  unk0x028[0x14];  /* 0x028 */
  FT_UShort gep0;                 /* 0x03C */
  unsigned char  unk0x03E[0x6];   /* 0x03E */
} TT_GraphicsState;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x14]; /* 0x000 */
  FT_F26Dot6 compensations[4];   /* 0x014 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
} TT_Size_Metrics;
typedef FT_F26Dot6 (*TT_Round_Func)( TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation );
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_F26Dot6 (*TT_Project_Func)( TT_ExecContext exc, FT_Pos dx, FT_Pos dy );
typedef FT_F26Dot6 (*TT_Get_CVT_Func)( TT_ExecContext exc, FT_ULong idx );
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                   /* 0x000 */
  FT_Error error;                                  /* 0x018 */
  unsigned char  unk0x01C[0x1C];                   /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight;    /* 0x038 */
  unsigned char  unk0x178[0x20];                   /* 0x178 */
  TT_Size_Metrics tt_metrics;                      /* 0x198 */
  TT_GraphicsState GS;                             /* 0x1C0 */
  unsigned char  unk0x204[0x14];                   /* 0x204 */
  FT_Byte opcode;                                  /* 0x218 */
  unsigned char  unk0x219[0xB];                    /* 0x219 */
  FT_ULong cvtSize;                                /* 0x224 */
  unsigned char  unk0x228[0xED];                   /* 0x228 */
  FT_Bool pedantic_hinting;                        /* 0x315 */
  unsigned char  unk0x316[0xA];                    /* 0x316 */
  TT_Round_Func func_round;                        /* 0x320 */
  TT_Project_Func func_project, func_dualproj, func_freeProj; /* 0x328 */
  TT_Move_Func func_move;                          /* 0x340 */
  unsigned char  unk0x348[0x10];                   /* 0x348 */
  TT_Get_CVT_Func func_read_cvt;                   /* 0x358 */
  unsigned char  unk0x360[0x28];                   /* 0x360 */
} TT_ExecContextRec;

static __forceinline FT_Int32 TT_MulFix14(FT_Int32 a, FT_Int b)
{
  FT_Int32   sign;
  FT_UInt32  ah, al, mid, lo, hi;

  sign = a ^ b;

  if ( a < 0 )
    a = -a;
  if ( b < 0 )
    b = -b;

  ah = (FT_UInt32)( ( a >> 16 ) & 0xFFFFU );
  al = (FT_UInt32)( a & 0xFFFFU );

  lo    = al * b;
  mid   = ah * b;
  hi    = mid >> 16;
  mid   = ( mid << 16 ) + ( 1 << 13 ); /* rounding */
  lo   += mid;
  if ( lo < mid )
    hi += 1;

  mid = ( lo >> 14 ) | ( hi << 18 );

  return sign >= 0 ? (FT_Int32)mid : -(FT_Int32)mid;
}

// 0x0000000140A0EC00
void sub_0000000140A0EC00(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong    cvtEntry;
  FT_UShort   point;
  FT_F26Dot6  distance;
  FT_F26Dot6  org_dist;
  FT_F26Dot6  control_value_cutin;

  control_value_cutin = exc->GS.control_value_cutin;
  cvtEntry            = (FT_ULong)args[1];
  point               = (FT_UShort)args[0];

  if ( BOUNDS( point,     exc->zp0.n_points ) ||
       BOUNDSL( cvtEntry, exc->cvtSize )      )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    goto Fail;
  }

  /* UNDOCUMENTED!                                                      */
  /*                                                                    */
  /* The behaviour of an MIAP instruction is quite different when used  */
  /* in the twilight zone.                                              */
  /*                                                                    */
  /* First, no control value cut-in test is performed as it would fail  */
  /* anyway.  Second, the original point, i.e. (org_x,org_y) of         */
  /* zp0.point, is set to the absolute, unrounded distance found in the */
  /* CVT.                                                               */
  /*                                                                    */
  /* This is used in the CVT programs of the Microsoft fonts Arial,     */
  /* Times, etc., in order to re-adjust some key font heights.  It      */
  /* allows the use of the IP instruction in the twilight zone, which   */
  /* otherwise would be invalid according to the specification.         */
  /*                                                                    */
  /* We implement it with a special sequence for the twilight zone.     */
  /* This is a bad hack, but it seems to work.                          */
  /*                                                                    */
  /* Confirmed by Greg Hitchcock.                                       */

  distance = exc->func_read_cvt( exc, cvtEntry );

  if ( exc->GS.gep0 == 0 )   /* If in twilight zone */
  {
      exc->zp0.org[point].x = TT_MulFix14( distance,
                                           exc->GS.freeVector.x );
    exc->zp0.org[point].y = TT_MulFix14( distance,
                                         exc->GS.freeVector.y ),
    exc->zp0.cur[point]   = exc->zp0.org[point];
  }

  org_dist = FAST_PROJECT( &exc->zp0.cur[point] );

  if ( ( exc->opcode & 1 ) != 0 )   /* rounding and control cut-in flag */
  {
    FT_F26Dot6  delta;

    delta = SUB_LONG( distance, org_dist );
    if ( delta < 0 )
      delta = NEG_LONG( delta );

    if ( delta > control_value_cutin )
      distance = org_dist;

      distance = exc->func_round( exc,
                                  distance,
                                  exc->tt_metrics.compensations[0] );
  }

  exc->func_move( exc, &exc->zp0, point, SUB_LONG( distance, org_dist ) );

Fail:
  exc->GS.rp0 = point;
  exc->GS.rp1 = point;
}
