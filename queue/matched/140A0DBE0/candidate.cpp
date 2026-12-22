// Dual_Project from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Pos;
typedef signed int FT_Int;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x6];  /* 0x000 */
  FT_UnitVector dualVector;      /* 0x006 */
  unsigned char  unk0x00A[0x3A]; /* 0x00A */
} TT_GraphicsState;
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x1C0]; /* 0x000 */
  TT_GraphicsState GS;            /* 0x1C0 */
  unsigned char  unk0x204[0x184]; /* 0x204 */
} TT_ExecContextRec;

static FT_Int32 TT_DotFix14(FT_Int32 ax, FT_Int32 ay, FT_Int bx, FT_Int by)
{
  FT_Int32   m, s, hi1, hi2, hi;
  FT_UInt32  l, lo1, lo2, lo;

  /* compute ax*bx as 64-bit value */
  l = (FT_UInt32)( ( ax & 0xFFFFU ) * bx );
  m = ( ax >> 16 ) * bx;

  lo1 = l + ( (FT_UInt32)m << 16 );
  hi1 = ( m >> 16 ) + ( (FT_Int32)l >> 31 ) + ( lo1 < l );

  /* compute ay*by as 64-bit value */
  l = (FT_UInt32)( ( ay & 0xFFFFU ) * by );
  m = ( ay >> 16 ) * by;

  lo2 = l + ( (FT_UInt32)m << 16 );
  hi2 = ( m >> 16 ) + ( (FT_Int32)l >> 31 ) + ( lo2 < l );

  /* add them */
  lo = lo1 + lo2;
  hi = hi1 + hi2 + ( lo < lo1 );

  /* divide the result by 2^14 with rounding */
  s   = hi >> 31;
  l   = lo + (FT_UInt32)s;
  hi += s + ( l < lo );
  lo  = l;

  l   = lo + 0x2000U;
  hi += ( l < lo );

  return (FT_Int32)( ( (FT_UInt32)hi << 18 ) | ( l >> 14 ) );
}

// 0x0000000140A0DBE0
FT_F26Dot6 sub_0000000140A0DBE0(TT_ExecContext exc, FT_Pos dx, FT_Pos dy)
{
  return TT_DotFix14( dx, dy,
                      exc->GS.dualVector.x,
                      exc->GS.dualVector.y );
}
