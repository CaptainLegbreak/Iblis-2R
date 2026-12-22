// psh_globals_scale_widths from the published source of FreeType 2.9.1 (src/pshinter/pshglob.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )

typedef __int64 FT_Int64;
typedef signed long FT_Pos;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct PSH_WidthRec_
{
  FT_Int org; /* 0x000 */
  FT_Pos cur; /* 0x004 */
  FT_Pos fit; /* 0x008 */
} PSH_WidthRec, *PSH_Width;
typedef struct PSH_WidthsRec_
{
  FT_UInt count;           /* 0x000 */
  PSH_WidthRec widths[16]; /* 0x004 */
} PSH_WidthsRec, *PSH_Widths;
typedef struct PSH_DimensionRec_
{
  PSH_WidthsRec stdw;           /* 0x000 */
  FT_Fixed scale_mult;          /* 0x0C4 */
  unsigned char  unk0x0C8[0x4]; /* 0x0C8 */
} PSH_DimensionRec, *PSH_Dimension;
typedef struct PSH_GlobalsRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  PSH_DimensionRec dimension[2];  /* 0x008 */
  unsigned char  unk0x1A0[0x828]; /* 0x1A0 */
} PSH_GlobalsRec;

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
    FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;
    return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
  }

// 0x0000000140A01740
void sub_0000000140A01740(PSH_Globals globals, FT_UInt direction)
{
  PSH_Dimension  dim   = &globals->dimension[direction];
  PSH_Widths     stdw  = &dim->stdw;
  FT_UInt        count = stdw->count;
  PSH_Width      width = stdw->widths;
  PSH_Width      stand = width;               /* standard width/height */
  FT_Fixed       scale = dim->scale_mult;

  if ( count > 0 )
  {
    width->cur = FT_MulFix( width->org, scale );
    width->fit = FT_PIX_ROUND( width->cur );

    width++;
    count--;

    for ( ; count > 0; count--, width++ )
    {
      FT_Pos  w, dist;

      w    = FT_MulFix( width->org, scale );
      dist = w - stand->cur;

      if ( dist < 0 )
        dist = -dist;

      if ( dist < 128 )
        w = stand->cur;

      width->cur = w;
      width->fit = FT_PIX_ROUND( w );
    }
  }
}
