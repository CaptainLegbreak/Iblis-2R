// FT_Request_Metrics from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )
#define FT_REQUEST_WIDTH( req )                                            \
          ( (req)->horiResolution                                          \
              ? ( (req)->width * (FT_Pos)(req)->horiResolution + 36 ) / 72 \
              : (req)->width )
#define FT_REQUEST_HEIGHT( req )                                            \
          ( (req)->vertResolution                                           \
              ? ( (req)->height * (FT_Pos)(req)->vertResolution + 36 ) / 72 \
              : (req)->height )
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
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_CEIL( x )      FT_PIX_FLOOR( (x) + 63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )

typedef unsigned __int64 size_t;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_BBox_
{
  FT_Pos xMin, yMin; /* 0x000 */
  FT_Pos xMax, yMax; /* 0x008 */
} FT_BBox;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef size_t FT_Offset;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x4C]; /* 0x00C */
  FT_BBox bbox;                  /* 0x058 */
  FT_UShort units_per_EM;        /* 0x068 */
  FT_Short ascender;             /* 0x06A */
  FT_Short descender;            /* 0x06C */
  FT_Short height;               /* 0x06E */
  FT_Short max_advance_width;    /* 0x070 */
  unsigned char  unk0x072[0xE];  /* 0x072 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x50]; /* 0x088 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;   /* 0x000 */
  FT_UShort y_ppem;   /* 0x002 */
  FT_Fixed x_scale;   /* 0x004 */
  FT_Fixed y_scale;   /* 0x008 */
  FT_Pos ascender;    /* 0x00C */
  FT_Pos descender;   /* 0x010 */
  FT_Pos height;      /* 0x014 */
  FT_Pos max_advance; /* 0x018 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef enum FT_Size_Request_Type_
  {
    FT_SIZE_REQUEST_TYPE_NOMINAL,
    FT_SIZE_REQUEST_TYPE_REAL_DIM,
    FT_SIZE_REQUEST_TYPE_BBOX,
    FT_SIZE_REQUEST_TYPE_CELL,
    FT_SIZE_REQUEST_TYPE_SCALES,
    FT_SIZE_REQUEST_TYPE_MAX
  } FT_Size_Request_Type;
typedef struct FT_Size_RequestRec_
{
  FT_Size_Request_Type type; /* 0x000 */
  FT_Long width;             /* 0x004 */
  FT_Long height;            /* 0x008 */
  FT_UInt horiResolution;    /* 0x00C */
  FT_UInt vertResolution;    /* 0x010 */
} FT_Size_RequestRec;
typedef struct FT_Size_RequestRec_ *FT_Size_Request;

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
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

static __forceinline void ft_recompute_scaled_metrics(FT_Face face, FT_Size_Metrics* metrics)
{
  /* Compute root ascender, descender, test height, and max_advance */

  metrics->ascender    = FT_PIX_CEIL( FT_MulFix( face->ascender,
                                                 metrics->y_scale ) );

  metrics->descender   = FT_PIX_FLOOR( FT_MulFix( face->descender,
                                                  metrics->y_scale ) );

  metrics->height      = FT_PIX_ROUND( FT_MulFix( face->height,
                                                  metrics->y_scale ) );

  metrics->max_advance = FT_PIX_ROUND( FT_MulFix( face->max_advance_width,
                                                  metrics->x_scale ) );
}

// 0x00000001409D7F00
void sub_00000001409D7F00(FT_Face face, FT_Size_Request req)
{
  FT_Size_Metrics*  metrics;

  metrics = &face->size->metrics;

  if ( FT_IS_SCALABLE( face ) )
  {
    FT_Long  w = 0, h = 0, scaled_w = 0, scaled_h = 0;

    switch ( req->type )
    {
    case FT_SIZE_REQUEST_TYPE_NOMINAL:
      w = h = face->units_per_EM;
      break;

    case FT_SIZE_REQUEST_TYPE_REAL_DIM:
      w = h = face->ascender - face->descender;
      break;

    case FT_SIZE_REQUEST_TYPE_BBOX:
      w = face->bbox.xMax - face->bbox.xMin;
      h = face->bbox.yMax - face->bbox.yMin;
      break;

    case FT_SIZE_REQUEST_TYPE_CELL:
      w = face->max_advance_width;
      h = face->ascender - face->descender;
      break;

    case FT_SIZE_REQUEST_TYPE_SCALES:
      metrics->x_scale = (FT_Fixed)req->width;
      metrics->y_scale = (FT_Fixed)req->height;
      if ( !metrics->x_scale )
        metrics->x_scale = metrics->y_scale;
      else if ( !metrics->y_scale )
        metrics->y_scale = metrics->x_scale;
      goto Calculate_Ppem;

    case FT_SIZE_REQUEST_TYPE_MAX:
      break;
    }

    /* to be on the safe side */
    if ( w < 0 )
      w = -w;

    if ( h < 0 )
      h = -h;

    scaled_w = FT_REQUEST_WIDTH ( req );
    scaled_h = FT_REQUEST_HEIGHT( req );

    /* determine scales */
    if ( req->width )
    {
      metrics->x_scale = FT_DivFix( scaled_w, w );

      if ( req->height )
      {
        metrics->y_scale = FT_DivFix( scaled_h, h );

        if ( req->type == FT_SIZE_REQUEST_TYPE_CELL )
        {
          if ( metrics->y_scale > metrics->x_scale )
            metrics->y_scale = metrics->x_scale;
          else
            metrics->x_scale = metrics->y_scale;
        }
      }
      else
      {
        metrics->y_scale = metrics->x_scale;
        scaled_h = sub_00000001409D57E0( scaled_w, h, w );
      }
    }
    else
    {
      metrics->x_scale = metrics->y_scale = FT_DivFix( scaled_h, h );
      scaled_w = sub_00000001409D57E0( scaled_h, w, h );
    }

Calculate_Ppem:
    /* calculate the ppems */
    if ( req->type != FT_SIZE_REQUEST_TYPE_NOMINAL )
    {
      scaled_w = FT_MulFix( face->units_per_EM, metrics->x_scale );
      scaled_h = FT_MulFix( face->units_per_EM, metrics->y_scale );
    }

    metrics->x_ppem = (FT_UShort)( ( scaled_w + 32 ) >> 6 );
    metrics->y_ppem = (FT_UShort)( ( scaled_h + 32 ) >> 6 );

    ft_recompute_scaled_metrics( face, metrics );
  }
  else
  {
    FT_ZERO( metrics );
    metrics->x_scale = 1L << 16;
    metrics->y_scale = 1L << 16;
  }
}
