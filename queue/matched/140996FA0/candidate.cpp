// ft_var_to_normalized from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c), with FT_DivFix
// (src/base/ftcalc.c, 64-bit path) inlined, and its record types cut down to the fields used here. It is FreeType's
// own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef unsigned short FT_UShort;
typedef unsigned long long FT_UInt64;
typedef char FT_String;

#define NEG_LONG( a )  (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define SUB_LONG( a, b )  (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )

#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  FT_BEGIN_STMNT                         \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  FT_END_STMNT
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )

typedef struct FT_Var_Axis_
{
  FT_String* name;                    /* 0x00 */
  FT_Fixed minimum;                   /* 0x08 */
  FT_Fixed def;                       /* 0x0C */
  FT_Fixed maximum;                   /* 0x10 */
  FT_ULong tag;                       /* 0x14 */
  FT_UInt strid;                      /* 0x18 */
} FT_Var_Axis;

typedef struct FT_MM_Var_
{
  FT_UInt num_axis;                   /* 0x00 */
  FT_UInt num_designs;                /* 0x04 */
  FT_UInt num_namedstyles;            /* 0x08 */
  FT_Var_Axis* axis;                  /* 0x10 */
} FT_MM_Var;

typedef struct GX_AVarCorrespondenceRec_
{
  FT_Fixed fromCoord;                 /* 0x00 */
  FT_Fixed toCoord;                   /* 0x04 */
} GX_AVarCorrespondenceRec, *GX_AVarCorrespondence;

typedef struct GX_AVarSegmentRec_
{
  FT_UShort pairCount;                /* 0x00 */
  GX_AVarCorrespondence correspondence; /* 0x08 */
} GX_AVarSegmentRec, *GX_AVarSegment;

typedef struct GX_BlendRec_
{
  unsigned char unk0x00[0x18];        /* 0x00 */
  FT_MM_Var* mmvar;                   /* 0x18 */
  unsigned char unk0x20[0x18];        /* 0x20 */
  GX_AVarSegment avar_segment;        /* 0x38 */
} GX_BlendRec, *GX_Blend;

typedef struct TT_FaceRec_
{
  unsigned char unk0x000[0x3D0];      /* 0x000 */
  GX_Blend blend;                     /* 0x3D0 */
} TT_FaceRec, *TT_Face;

// FT_MulDiv: its verified body, kept in the unit so the compiler knows it writes no memory (MATCHING_LESSONS:
// callee knowledge under LTCG).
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
#define FT_MulDiv sub_0000000140962BD0

static inline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, q;
  FT_Long    q_;


  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );

  q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
            : 0x7FFFFFFFUL;

  q_ = (FT_Long)q;

  return s < 0 ? NEG_LONG( q_ ) : q_;
}

// 0x0000000140996FA0
void sub_0000000140996FA0(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Fixed* normalized)
{
  GX_Blend        blend;
  FT_MM_Var*      mmvar;
  FT_UInt         i, j;
  FT_Var_Axis*    a;
  GX_AVarSegment  av;


  blend = face->blend;
  mmvar = blend->mmvar;

  if ( num_coords > mmvar->num_axis )
  {
    num_coords = mmvar->num_axis;
  }

  /* Axis normalization is a two-stage process.  First we normalize */
  /* based on the [min,def,max] values for the axis to be [-1,0,1]. */
  /* Then, if there's an `avar' table, we renormalize this range.   */

  a = mmvar->axis;
  for ( i = 0; i < num_coords; i++, a++ )
  {
    FT_Fixed  coord = coords[i];


    if ( coord > a->maximum || coord < a->minimum )
    {
      if ( coord > a->maximum )
        coord = a->maximum;
      else
        coord = a->minimum;
    }

    if ( coord < a->def )
      normalized[i] = -FT_DivFix( SUB_LONG( coord, a->def ),
                                  SUB_LONG( a->minimum, a->def ) );
    else if ( coord > a->def )
      normalized[i] = FT_DivFix( SUB_LONG( coord, a->def ),
                                 SUB_LONG( a->maximum, a->def ) );
    else
      normalized[i] = 0;
  }

  for ( ; i < mmvar->num_axis; i++ )
    normalized[i] = 0;

  if ( blend->avar_segment )
  {
    av = blend->avar_segment;
    for ( i = 0; i < mmvar->num_axis; i++, av++ )
    {
      for ( j = 1; j < (FT_UInt)av->pairCount; j++ )
      {
        if ( normalized[i] < av->correspondence[j].fromCoord )
        {
          normalized[i] =
            FT_MulDiv( normalized[i] - av->correspondence[j - 1].fromCoord,
                       av->correspondence[j].toCoord -
                         av->correspondence[j - 1].toCoord,
                       av->correspondence[j].fromCoord -
                         av->correspondence[j - 1].fromCoord ) +
            av->correspondence[j - 1].toCoord;
          break;
        }
      }
    }
  }
}
