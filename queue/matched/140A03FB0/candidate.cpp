// tt_size_request from the published source of FreeType 2.9.1 (src/truetype/ttdriver.c, src/raster/ftmisc.h),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_FACE_FLAG_FIXED_SIZES       ( 1L <<  1 )
#define FT_HAS_FIXED_SIZES( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_FIXED_SIZES )
#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )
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

enum
{
  FT_Err_Ok = 0
};

typedef unsigned __int64 FT_UInt64;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0xCC]; /* 0x00C */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;              /* 0x000 */
  FT_UShort y_ppem;              /* 0x002 */
  unsigned char  unk0x004[0x18]; /* 0x004 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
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
  FT_Size_Request_Type type;    /* 0x000 */
  unsigned char  unk0x004[0x8]; /* 0x004 */
  FT_UInt horiResolution;       /* 0x00C */
  FT_UInt vertResolution;       /* 0x010 */
} FT_Size_RequestRec;
typedef struct FT_Size_RequestRec_ *FT_Size_Request;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x2D0]; /* 0x000 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0x1B8]; /* 0x2D8 */
} TT_FaceRec;
typedef struct TT_SizeRec_* TT_Size;
typedef FT_Error (*TT_Set_SBit_Strike_Func)( TT_Face face, FT_Size_Request req, FT_ULong* astrike_index );
typedef FT_Error (*TT_Load_Strike_Metrics_Func)( TT_Face face, FT_ULong strike_index, FT_Size_Metrics* metrics );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0xD0];                   /* 0x000 */
  TT_Set_SBit_Strike_Func set_sbit_strike;         /* 0x0D0 */
  TT_Load_Strike_Metrics_Func load_strike_metrics; /* 0x0D8 */
  unsigned char  unk0x0E0[0x18];                   /* 0x0E0 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_UShort ppem;                /* 0x008 */
  unsigned char  unk0x00A[0x1E]; /* 0x00A */
} TT_Size_Metrics;
typedef struct TT_SizeRec_
{
  unsigned char  unk0x000[0x40];  /* 0x000 */
  FT_Size_Metrics* metrics;       /* 0x040 */
  unsigned char  unk0x048[0x1C];  /* 0x048 */
  TT_Size_Metrics ttmetrics;      /* 0x064 */
  FT_ULong strike_index;          /* 0x08C */
  FT_Long point_size;             /* 0x090 */
  unsigned char  unk0x094[0x10C]; /* 0x094 */
} TT_SizeRec;

// FT_Select_Metrics
void FT_Select_Metrics(FT_Face face, FT_ULong strike_index);   // 0x00000001409D7DC0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// FT_Request_Metrics
void sub_00000001409D7F00(FT_Face face, FT_Size_Request req);   // 0x00000001409D7F00
// tt_size_reset
FT_Error sub_0000000140A13D10(TT_Size size, FT_Bool only_height);   // 0x0000000140A13D10
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline FT_Error tt_size_select(FT_Size size, FT_ULong strike_index)
{
  TT_Face   ttface = (TT_Face)size->face;
  TT_Size   ttsize = (TT_Size)size;
  FT_Error  error  = FT_Err_Ok;

  ttsize->strike_index = strike_index;

  if ( FT_IS_SCALABLE( size->face ) )
  {
    /* use the scaled metrics, even when sub_0000000140A13D10 fails */
    FT_Select_Metrics( size->face, strike_index );

    sub_0000000140A13D10( ttsize, 0 ); /* ignore return value */
  }
  else
  {
    SFNT_Service      sfnt         = (SFNT_Service)ttface->sfnt;
    FT_Size_Metrics*  size_metrics = &size->metrics;

    error = sfnt->load_strike_metrics( ttface,
                                       strike_index,
                                       size_metrics );
    if ( error )
      ttsize->strike_index = 0xFFFFFFFFUL;
  }

  return error;
}

static __forceinline FT_Long FT_MulDiv(FT_Long a_, FT_Long b_, FT_Long c_)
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

// 0x0000000140A03FB0
FT_Error sub_0000000140A03FB0(FT_Size size, FT_Size_Request req)
{
  TT_Size   ttsize = (TT_Size)size;
  FT_Error  error  = FT_Err_Ok;

  if ( FT_HAS_FIXED_SIZES( size->face ) )
  {
    TT_Face       ttface = (TT_Face)size->face;
    SFNT_Service  sfnt   = (SFNT_Service)ttface->sfnt;
    FT_ULong      strike_index;

    error = sfnt->set_sbit_strike( ttface, req, &strike_index );

    if ( error )
      ttsize->strike_index = 0xFFFFFFFFUL;
    else
      return tt_size_select( size, strike_index );
  }

  sub_00000001409D7F00( size->face, req );

  if ( FT_IS_SCALABLE( size->face ) )
  {
    error = sub_0000000140A13D10( ttsize, 0 );

    /* for the `MPS' bytecode instruction we need the point size */
    if ( !error )
    {
      FT_UInt  resolution =
                 ttsize->metrics->x_ppem > ttsize->metrics->y_ppem
                   ? req->horiResolution
                   : req->vertResolution;

      /* if we don't have a resolution value, assume 72dpi */
      if ( req->type == FT_SIZE_REQUEST_TYPE_SCALES ||
           !resolution                              )
        resolution = 72;

      ttsize->point_size = FT_MulDiv( ttsize->ttmetrics.ppem,
                                      64 * 72,
                                      resolution );
    }
  }

  return error;
}
