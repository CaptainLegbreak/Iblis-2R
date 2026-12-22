// Ins_SDPVTL from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define SUCCESS  0

enum
{
  FT_Err_Invalid_Reference = 0x86
};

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
  unsigned char  unk0x000[0x6];  /* 0x000 */
  FT_UnitVector dualVector;      /* 0x006 */
  FT_UnitVector projVector;      /* 0x00A */
  unsigned char  unk0x00E[0x36]; /* 0x00E */
} TT_GraphicsState;
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x18];                /* 0x000 */
  FT_Error error;                               /* 0x018 */
  unsigned char  unk0x01C[0x1C];                /* 0x01C */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  unsigned char  unk0x178[0x48];                /* 0x178 */
  TT_GraphicsState GS;                          /* 0x1C0 */
  unsigned char  unk0x204[0x14];                /* 0x204 */
  FT_Byte opcode;                               /* 0x218 */
  unsigned char  unk0x219[0xFC];                /* 0x219 */
  FT_Bool pedantic_hinting;                     /* 0x315 */
  unsigned char  unk0x316[0x72];                /* 0x316 */
} TT_ExecContextRec;

// FT_Vector_NormLen
FT_UInt32 sub_00000001409D5880(FT_Vector* vector);   // 0x00000001409D5880
// iblis: differs FreeType prototype; this unit spells the record types its own way
// Compute_Funcs
void sub_0000000140A0DCA0(TT_ExecContext exc);   // 0x0000000140A0DCA0

static FT_Bool Normalize(FT_F26Dot6 Vx, FT_F26Dot6 Vy, FT_UnitVector* R)
{
  FT_Vector V;

  if ( Vx == 0 && Vy == 0 )
  {
    /* XXX: UNDOCUMENTED! It seems that it is possible to try   */
    /*      to normalize the vector (0,0).  Return immediately. */
    return SUCCESS;
  }

  V.x = Vx;
  V.y = Vy;

  sub_00000001409D5880( &V );

  R->x = (FT_F2Dot14)( V.x / 4 );
  R->y = (FT_F2Dot14)( V.y / 4 );

  return SUCCESS;
}

// 0x0000000140A0E140
void sub_0000000140A0E140(TT_ExecContext exc, FT_Long* args)
{
  FT_Long    A, B, C;
  FT_UShort  p1, p2;            /* was FT_Int in pas type ERROR */

  FT_Byte  opcode = exc->opcode;

  p1 = (FT_UShort)args[1];
  p2 = (FT_UShort)args[0];

  if ( BOUNDS( p2, exc->zp1.n_points ) ||
       BOUNDS( p1, exc->zp2.n_points ) )
  {
    if ( exc->pedantic_hinting )
      exc->error = FT_Err_Invalid_Reference;
    return;
  }

  {
    FT_Vector*  v1 = exc->zp1.org + p2;
    FT_Vector*  v2 = exc->zp2.org + p1;

    A = SUB_LONG( v1->x, v2->x );
    B = SUB_LONG( v1->y, v2->y );

    /* If v1 == v2, SDPvTL behaves the same as */
    /* SVTCA[X], respectively.                 */
    /*                                         */
    /* Confirmed by Greg Hitchcock.            */

    if ( A == 0 && B == 0 )
    {
      A      = 0x4000;
      opcode = 0;
    }
  }

  if ( ( opcode & 1 ) != 0 )
  {
    C = B;   /* counter clockwise rotation */
    B = A;
    A = NEG_LONG( C );
  }

  Normalize( A, B, &exc->GS.dualVector );

  {
    FT_Vector*  v1 = exc->zp1.cur + p2;
    FT_Vector*  v2 = exc->zp2.cur + p1;

    A = SUB_LONG( v1->x, v2->x );
    B = SUB_LONG( v1->y, v2->y );

    if ( A == 0 && B == 0 )
    {
      A      = 0x4000;
      opcode = 0;
    }
  }

  if ( ( opcode & 1 ) != 0 )
  {
    C = B;   /* counter clockwise rotation */
    B = A;
    A = NEG_LONG( C );
  }

  Normalize( A, B, &exc->GS.projVector );
  sub_0000000140A0DCA0( exc );
}
