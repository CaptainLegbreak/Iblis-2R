// ft_var_to_design from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE2( varformat )  FT_TRACE( 2, varformat )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )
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

typedef unsigned __int64 size_t;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef struct FT_Var_Axis_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Fixed minimum;             /* 0x008 */
  FT_Fixed def;                 /* 0x00C */
  FT_Fixed maximum;             /* 0x010 */
  unsigned char  unk0x014[0xC]; /* 0x014 */
} FT_Var_Axis;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;             /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
  FT_Var_Axis* axis;            /* 0x010 */
  unsigned char  unk0x018[0x8]; /* 0x018 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x3D0]; /* 0x000 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_AVarCorrespondenceRec_
{
  FT_Fixed fromCoord; /* 0x000 */
  FT_Fixed toCoord;   /* 0x004 */
} GX_AVarCorrespondenceRec_, *GX_AVarCorrespondence;
typedef struct GX_AVarSegmentRec_
{
  FT_UShort pairCount;                  /* 0x000 */
  unsigned char  unk0x002[0x6];         /* 0x002 */
  GX_AVarCorrespondence correspondence; /* 0x008 */
} GX_AVarSegmentRec, *GX_AVarSegment;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x14]; /* 0x004 */
  FT_MM_Var* mmvar;              /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
  GX_AVarSegment avar_segment;   /* 0x038 */
  unsigned char  unk0x040[0x50]; /* 0x040 */
} GX_BlendRec;

// memset
void* memset(void*, int, size_t);   // 0x0000000141571240

// FT_MulDiv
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

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// 0x0000000140A09DF0
void sub_0000000140A09DF0(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Fixed* design)
{
  GX_Blend      blend;
  FT_MM_Var*    mmvar;
  FT_Var_Axis*  a;

  FT_UInt  i, j, nc;

  blend = face->blend;

  nc = num_coords;
  if ( num_coords > blend->num_axis )
  {
    FT_TRACE2(( "sub_0000000140A09DF0:"
                " only using first %d of %d coordinates\n",
                blend->num_axis, num_coords ));
    nc = blend->num_axis;
  }

  for ( i = 0; i < nc; i++ )
    design[i] = coords[i];

  for ( ; i < num_coords; i++ )
    design[i] = 0;

  if ( blend->avar_segment )
  {
    GX_AVarSegment  av = blend->avar_segment;

    FT_TRACE5(( "design coordinates"
                " after removing `avar' distortion:\n" ));

    for ( i = 0; i < nc; i++, av++ )
    {
      for ( j = 1; j < (FT_UInt)av->pairCount; j++ )
      {
        if ( design[i] < av->correspondence[j].toCoord )
        {
          design[i] =
            sub_00000001409D57E0( design[i] - av->correspondence[j - 1].toCoord,
                       av->correspondence[j].fromCoord -
                         av->correspondence[j - 1].fromCoord,
                       av->correspondence[j].toCoord -
                         av->correspondence[j - 1].toCoord ) +
            av->correspondence[j - 1].fromCoord;

          FT_TRACE5(( "  %.5f\n", design[i] / 65536.0 ));
          break;
        }
      }
    }
  }

  mmvar = blend->mmvar;
  a     = mmvar->axis;

  for ( i = 0; i < nc; i++, a++ )
  {
    if ( design[i] < 0 )
      design[i] = a->def + FT_MulFix( design[i],
                                      a->def - a->minimum );
    else if ( design[i] > 0 )
      design[i] = a->def + FT_MulFix( design[i],
                                      a->maximum - a->def );
    else
      design[i] = a->def;
  }
}
