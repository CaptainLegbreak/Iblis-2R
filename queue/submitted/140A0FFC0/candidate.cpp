// Ins_DELTAP from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define BOUNDS( x, n )   ( (FT_UInt)(x)  >= (FT_UInt)(n)  )
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define TT_INTERPRETER_VERSION_40  40
#define SUBPIXEL_HINTING_MINIMAL                                             \
          ( ((TT_Driver)FT_FACE_DRIVER( exc->face ))->interpreter_version == \
            TT_INTERPRETER_VERSION_40 )
#define FT_CURVE_TAG_TOUCH_Y      16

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
  unsigned char  unk0x000[0x2]; /* 0x000 */
  FT_F2Dot14 y;                 /* 0x002 */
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
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x1A]; /* 0x00E */
  FT_Byte* tags;                 /* 0x028 */
  unsigned char  unk0x030[0x10]; /* 0x030 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0xE];  /* 0x000 */
  FT_UnitVector freeVector;      /* 0x00E */
  unsigned char  unk0x012[0x1E]; /* 0x012 */
  FT_UShort delta_base;          /* 0x030 */
  FT_UShort delta_shift;         /* 0x032 */
  unsigned char  unk0x034[0x10]; /* 0x034 */
} TT_GraphicsState;
typedef struct TT_DriverRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_UInt interpreter_version;   /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
} TT_DriverRec;
typedef void (*TT_Move_Func)( TT_ExecContext exc, TT_GlyphZone zone, FT_UShort point, FT_F26Dot6 distance );
typedef FT_Long (*TT_Cur_Ppem_Func)( TT_ExecContext exc );
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                 /* 0x000 */
  unsigned char  unk0x008[0x10];                /* 0x008 */
  FT_Error error;                               /* 0x018 */
  unsigned char  unk0x01C[0xC];                 /* 0x01C */
  FT_Long* stack;                               /* 0x028 */
  FT_Long args;                                 /* 0x030 */
  FT_Long new_top;                              /* 0x034 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  unsigned char  unk0x178[0x48];                /* 0x178 */
  TT_GraphicsState GS;                          /* 0x1C0 */
  unsigned char  unk0x204[0x14];                /* 0x204 */
  FT_Byte opcode;                               /* 0x218 */
  unsigned char  unk0x219[0xFB];                /* 0x219 */
  FT_Bool is_composite;                         /* 0x314 */
  FT_Bool pedantic_hinting;                     /* 0x315 */
  unsigned char  unk0x316[0x2A];                /* 0x316 */
  TT_Move_Func func_move;                       /* 0x340 */
  unsigned char  unk0x348[0x8];                 /* 0x348 */
  TT_Cur_Ppem_Func func_cur_ppem;               /* 0x350 */
  unsigned char  unk0x358[0x1B];                /* 0x358 */
  FT_Bool backward_compatibility;               /* 0x373 */
  FT_Bool iupx_called;                          /* 0x374 */
  FT_Bool iupy_called;                          /* 0x375 */
  unsigned char  unk0x376[0x12];                /* 0x376 */
} TT_ExecContextRec;

enum
{
  FT_Err_Invalid_Reference = 0x86,
  FT_Err_Too_Few_Arguments = 0x81
};

// 0x0000000140A0FFC0
void sub_0000000140A0FFC0(TT_ExecContext exc, FT_Long* args)
{
  FT_ULong   nump, k;
  FT_UShort  A;
  FT_ULong   C, P;
  FT_Long    B;

  P    = (FT_ULong)exc->func_cur_ppem( exc );
  nump = (FT_ULong)args[0];   /* some points theoretically may occur more
                                 than once, thus UShort isn't enough */

  for ( k = 1; k <= nump; k++ )
  {
    if ( exc->args < 2 )
    {
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Too_Few_Arguments;
      exc->args = 0;
      goto Fail;
    }

    exc->args -= 2;

    A = (FT_UShort)exc->stack[exc->args + 1];
    B = exc->stack[exc->args];

    /* XXX: Because some popular fonts contain some invalid DeltaP */
    /*      instructions, we simply ignore them when the stacked   */
    /*      point reference is off limit, rather than returning an */
    /*      error.  As a delta instruction doesn't change a glyph  */
    /*      in great ways, this shouldn't be a problem.            */

    if ( !BOUNDS( A, exc->zp0.n_points ) )
    {
      C = ( (FT_ULong)B & 0xF0 ) >> 4;

      switch ( exc->opcode )
      {
      case 0x5D:
        break;

      case 0x71:
        C += 16;
        break;

      case 0x72:
        C += 32;
        break;
      }

      C += exc->GS.delta_base;

      if ( P == C )
      {
        B = ( (FT_ULong)B & 0xF ) - 8;
        if ( B >= 0 )
          B++;
        B *= 1L << ( 6 - exc->GS.delta_shift );

        {

          /* See `ttinterp.h' for details on backward compatibility */
          /* mode.                                                  */
          if ( SUBPIXEL_HINTING_MINIMAL    &&
               exc->backward_compatibility )
          {
            if ( !( exc->iupx_called && exc->iupy_called )              &&
                 ( ( exc->is_composite && exc->GS.freeVector.y != 0 ) ||
                   ( exc->zp0.tags[A] & FT_CURVE_TAG_TOUCH_Y )        ) )
              exc->func_move( exc, &exc->zp0, A, B );
          }
          else
            exc->func_move( exc, &exc->zp0, A, B );
        }
      }
    }
    else
      if ( exc->pedantic_hinting )
        exc->error = FT_Err_Invalid_Reference;
  }

Fail:
  exc->new_top = exc->args;
}
