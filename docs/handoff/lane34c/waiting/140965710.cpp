
// 0x140964FD0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140964FD0 {
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Pos;
typedef int FT_Error;

#define FT_PIX_FLOOR(x) ((x) & ~63)
#define FT_PIX_ROUND(x) FT_PIX_FLOOR((x) + 32)

// FreeType FT_Size_RequestRec
struct FT_Size_RequestRec_FT
{
    int type;                               // 0x00
    FT_Long width;                          // 0x04
    FT_Long height;                         // 0x08
    FT_UInt horiResolution;                 // 0x0C
    FT_UInt vertResolution;                 // 0x10
};
typedef FT_Size_RequestRec_FT* FT_Size_Request;
// FreeType FT_Bitmap_Size
struct FT_Bitmap_Size_FT
{
    FT_Short height;                        // 0x00
    FT_Short width;                         // 0x02
    FT_Pos size;                            // 0x04
    FT_Pos x_ppem;                          // 0x08
    FT_Pos y_ppem;                          // 0x0C
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_MS_FT
{
    FT_Long num_faces;                      // 0x00
    FT_Long face_index;                     // 0x04
    FT_Long face_flags;                     // 0x08
    char unk0x0C[0x28 - 0xC];
    FT_Int num_fixed_sizes;                 // 0x28
    FT_Bitmap_Size_FT* available_sizes;     // 0x30
};
typedef FT_FaceRec_MS_FT* FT_Face;

#define FT_REQUEST_WIDTH(req) ((req)->horiResolution ? ((req)->width * (FT_Pos)(req)->horiResolution + 36) / 72 : (req)->width)
#define FT_REQUEST_HEIGHT(req) ((req)->vertResolution ? ((req)->height * (FT_Pos)(req)->vertResolution + 36) / 72 : (req)->height)

// FreeType FT_Match_Size (ftobjs.c). Every caller passes ignore_width 0, which the whole-program
// optimizer folded into the body, so that argument is never read.
// 0x0000000140964FD0
static __declspec(noinline) FT_Error sub_0000000140964FD0(FT_Face face, FT_Size_Request req, FT_Bool ignore_width, FT_ULong* size_index)
{
    FT_Int i;
    FT_Long w, h;

    (void)ignore_width;

    if (!(face->face_flags & 2))
        return 0x23;

    if (req->type != 0)
        return 7;

    w = FT_REQUEST_WIDTH(req);
    h = FT_REQUEST_HEIGHT(req);

    if (req->width && !req->height)
        h = w;
    else if (!req->width && req->height)
        w = h;

    w = FT_PIX_ROUND(w);
    h = FT_PIX_ROUND(h);

    if (!w || !h)
        return 0x17;

    for (i = 0; i < face->num_fixed_sizes; i++)
    {
        FT_Bitmap_Size_FT* bsize = face->available_sizes + i;

        if (h != FT_PIX_ROUND(bsize->y_ppem))
            continue;

        if (w == FT_PIX_ROUND(bsize->x_ppem))
        {
            if (size_index)
                *size_index = (FT_ULong)i;

            return 0;
        }
    }

    return 0x17;
}
}

// 0x1409652F0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1409652F0 {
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

// 0x00000001409652F0
static __declspec(noinline) void sub_00000001409652F0(FT_Face face, FT_Size_Request req)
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
        scaled_h = sub_0000000140962BD0( scaled_w, h, w );
      }
    }
    else
    {
      metrics->x_scale = metrics->y_scale = FT_DivFix( scaled_h, h );
      scaled_w = sub_0000000140962BD0( scaled_h, w, h );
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
}
// FT_Request_Size from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )
#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )
#define FT_FACE_FLAG_FIXED_SIZES       ( 1L <<  1 )
#define FT_HAS_FIXED_SIZES( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_FIXED_SIZES )
#define FT_REQUEST_WIDTH( req )                                            \
          ( (req)->horiResolution                                          \
              ? ( (req)->width * (FT_Pos)(req)->horiResolution + 36 ) / 72 \
              : (req)->width )
#define FT_REQUEST_HEIGHT( req )                                            \
          ( (req)->vertResolution                                           \
              ? ( (req)->height * (FT_Pos)(req)->vertResolution + 36 ) / 72 \
              : (req)->height )
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )
#define FT_TRACE3( varformat )  FT_TRACE( 3, varformat )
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
#define FT_PIX_CEIL( x )      FT_PIX_FLOOR( (x) + 63 )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Face_Handle = 0x23,
  FT_Err_Invalid_Pixel_Size = 0x17,
  FT_Err_Unimplemented_Feature = 7
};

typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_BBox_
{
  FT_Pos xMin, yMin; /* 0x000 */
  FT_Pos xMax, yMax; /* 0x008 */
} FT_BBox;
typedef unsigned __int64 size_t;
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct FT_Bitmap_Size_
{
  FT_Short height; /* 0x000 */
  FT_Short width;  /* 0x002 */
  FT_Pos size;     /* 0x004 */
  FT_Pos x_ppem;   /* 0x008 */
  FT_Pos y_ppem;   /* 0x00C */
} FT_Bitmap_Size;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];    /* 0x000 */
  FT_Long face_flags;              /* 0x008 */
  unsigned char  unk0x00C[0x1C];   /* 0x00C */
  FT_Int num_fixed_sizes;          /* 0x028 */
  unsigned char  unk0x02C[0x4];    /* 0x02C */
  FT_Bitmap_Size* available_sizes; /* 0x030 */
  unsigned char  unk0x038[0x20];   /* 0x038 */
  FT_BBox bbox;                    /* 0x058 */
  FT_UShort units_per_EM;          /* 0x068 */
  FT_Short ascender;               /* 0x06A */
  FT_Short descender;              /* 0x06C */
  FT_Short height;                 /* 0x06E */
  FT_Short max_advance_width;      /* 0x070 */
  unsigned char  unk0x072[0xE];    /* 0x072 */
  FT_Size size;                    /* 0x080 */
  unsigned char  unk0x088[0x8];    /* 0x088 */
  FT_Driver driver;                /* 0x090 */
  unsigned char  unk0x098[0x38];   /* 0x098 */
  FT_Face_Internal internal;       /* 0x0D0 */
} FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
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
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Size_Internal internal;     /* 0x038 */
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
typedef struct FT_Module_Class_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  const FT_String* module_name;  /* 0x008 */
  unsigned char  unk0x010[0x28]; /* 0x010 */
} FT_Module_Class;
typedef FT_Error (*FT_Size_RequestFunc)( FT_Size size, FT_Size_Request req );
typedef FT_Error (*FT_Size_SelectFunc)( FT_Size size, FT_ULong size_index );
typedef struct FT_Driver_ClassRec_
{
  FT_Module_Class root;             /* 0x000 */
  unsigned char  unk0x038[0x60];    /* 0x038 */
  FT_Size_RequestFunc request_size; /* 0x098 */
  FT_Size_SelectFunc select_size;   /* 0x0A0 */
} FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_Face_InternalRec_  FT_Face_InternalRec;
typedef struct FT_Size_InternalRec_
{
  unsigned char  unk0x000[0xC];     /* 0x000 */
  FT_Size_Metrics autohint_metrics; /* 0x00C */
} FT_Size_InternalRec;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz;        /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
} FT_ModuleRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;             /* 0x000 */
  FT_Driver_Class clazz;         /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
} FT_DriverRec;

// FT_Match_Size
__forceinline FT_Error call_140964FD0(FT_Face a0, FT_Size_Request a1, FT_Bool a2, FT_ULong* a3) { return (FT_Error)callee_140964FD0::sub_0000000140964FD0((callee_140964FD0::FT_Face)a0, (callee_140964FD0::FT_Size_Request)a1, (callee_140964FD0::FT_Bool)a2, (callee_140964FD0::FT_ULong*)a3); }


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

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// ft_recompute_scaled_metrics
// 0x0000000140965100
static __declspec(noinline) void sub_0000000140965100(FT_Face face, FT_Size_Metrics* metrics)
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

// FT_Select_Metrics
// 0x00000001409651B0
static __declspec(noinline) void sub_00000001409651B0(FT_Face face, FT_ULong strike_index)
{
  FT_Size_Metrics*  metrics;
  FT_Bitmap_Size*   bsize;

  metrics = &face->size->metrics;
  bsize   = face->available_sizes + strike_index;

  metrics->x_ppem = (FT_UShort)( ( bsize->x_ppem + 32 ) >> 6 );
  metrics->y_ppem = (FT_UShort)( ( bsize->y_ppem + 32 ) >> 6 );

  if ( FT_IS_SCALABLE( face ) )
  {
    metrics->x_scale = FT_DivFix( bsize->x_ppem,
                                  face->units_per_EM );
    metrics->y_scale = FT_DivFix( bsize->y_ppem,
                                  face->units_per_EM );

    sub_0000000140965100( face, metrics );
  }
  else
  {
    metrics->x_scale     = 1L << 16;
    metrics->y_scale     = 1L << 16;
    metrics->ascender    = bsize->y_ppem;
    metrics->descender   = 0;
    metrics->height      = bsize->height << 6;
    metrics->max_advance = bsize->x_ppem;
  }
}

static __forceinline FT_Error FT_Select_Size(FT_Face face, FT_Int strike_index)
{
  FT_Error         error = FT_Err_Ok;
  FT_Driver_Class  clazz;

  if ( !face || !FT_HAS_FIXED_SIZES( face ) )
    return FT_Err_Invalid_Face_Handle;

  if ( strike_index < 0 || strike_index >= face->num_fixed_sizes )
    return FT_Err_Invalid_Argument;

  clazz = face->driver->clazz;

  if ( clazz->select_size )
  {
    error = clazz->select_size( face->size, (FT_ULong)strike_index );

    FT_TRACE5(( "FT_Select_Size (%s driver):\n",
                face->driver->root.clazz->module_name ));
  }
  else
  {
    sub_00000001409651B0( face, (FT_ULong)strike_index );

    FT_TRACE5(( "FT_Select_Size:\n" ));
  }

  return error;
}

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

// FT_Request_Metrics
__forceinline void call_1409652F0(FT_Face a0, FT_Size_Request a1) { callee_1409652F0::sub_00000001409652F0((callee_1409652F0::FT_Face)a0, (callee_1409652F0::FT_Size_Request)a1); }


// 0x0000000140965710
FT_Error sub_0000000140965710(FT_Face face, FT_Size_Request req)
{
  FT_Error         error = FT_Err_Ok;
  FT_Driver_Class  clazz;
  FT_ULong         strike_index;

  if ( !face )
    return FT_Err_Invalid_Face_Handle;

  if ( !req || req->width < 0 || req->height < 0 ||
       req->type >= FT_SIZE_REQUEST_TYPE_MAX )
    return FT_Err_Invalid_Argument;

  /* signal the auto-hinter to recompute its size metrics */
  /* (if requested)                                       */
  face->size->internal->autohint_metrics.x_scale = 0;

  clazz = face->driver->clazz;

  if ( clazz->request_size )
  {
    error = clazz->request_size( face->size, req );

    FT_TRACE5(( "sub_0000000140965710 (%s driver):\n",
                face->driver->root.clazz->module_name ));
  }
  else if ( !FT_IS_SCALABLE( face ) && FT_HAS_FIXED_SIZES( face ) )
  {
    /*
     * The reason that a driver doesn't have `request_size' defined is
     * either that the scaling here suffices or that the supported formats
     * are bitmap-only and size matching is not implemented.
     *
     * In the latter case, a simple size matching is done.
     */
    error = call_140964FD0( face, req, 0, &strike_index );
    if ( error )
      return error;

    return FT_Select_Size( face, (FT_Int)strike_index );
  }
  else
  {
    call_1409652F0( face, req );

    FT_TRACE5(( "sub_0000000140965710:\n" ));
  }

  return error;
}
