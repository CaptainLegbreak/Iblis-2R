// TT_Process_Composite_Component from the published source of FreeType 2.9.1 (src/truetype/ttgload.c), with
// FT_Outline_Transform and FT_Outline_Translate (src/base/ftoutln.c) and FT_MulFix (src/base/ftcalc.c, 64-bit path)
// inlined, and its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef long FT_Long;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef long long FT_Int64;
typedef int FT_Int32;
typedef int FT_Error;
typedef unsigned int FT_UInt;
typedef int FT_Int;
typedef unsigned short FT_UShort;
typedef short FT_Short;
typedef unsigned char FT_Bool;
typedef char FT_Byte;

#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_ERR( e )  FT_Err_ ## e
#define FT_THROW( e )  FT_ERR( e )
#define FT_PIX_FLOOR( x )     ( (x) & ~63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )

#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define IS_HINTED( flags )  ( ( (flags) & FT_LOAD_NO_HINTING ) == 0 )

#define ARGS_ARE_XY_VALUES          0x0002
#define ROUND_XY_TO_GRID            0x0004
#define WE_HAVE_A_SCALE             0x0008
#define WE_HAVE_AN_XY_SCALE         0x0040
#define WE_HAVE_A_2X2               0x0080
#define SCALED_COMPONENT_OFFSET     0x0800

#define TT_INTERPRETER_VERSION_35  35

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Composite = 0x15
};

typedef struct FT_Vector_1409D9380
{
  FT_Pos x;
  FT_Pos y;
} FT_Vector;

typedef struct FT_Matrix_1409D9380
{
  FT_Fixed xx, xy;
  FT_Fixed yx, yy;
} FT_Matrix;

typedef struct FT_Outline_
{
  short n_contours;                   /* 0x00 */
  short n_points;                     /* 0x02 */
  FT_Vector* points;                  /* 0x08 */
  char* tags;                         /* 0x10 */
  short* contours;                    /* 0x18 */
  int flags;                          /* 0x20 */
} FT_Outline;

typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;                 /* 0x00 */
} FT_GlyphLoadRec;

typedef struct FT_GlyphLoaderRec_
{
  unsigned char unk0x00[0x18];        /* 0x00 */
  FT_GlyphLoadRec base;               /* 0x18 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;

typedef struct FT_SubGlyphRec_
{
  FT_Int index;                       /* 0x00 */
  FT_UShort flags;                    /* 0x04 */
  FT_Int arg1;                        /* 0x08 */
  FT_Int arg2;                        /* 0x0C */
  FT_Matrix transform;                /* 0x10 */
} FT_SubGlyphRec, *FT_SubGlyph;

typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;                   /* 0x00 */
  FT_UShort y_ppem;                   /* 0x02 */
  FT_Fixed x_scale;                   /* 0x04 */
  FT_Fixed y_scale;                   /* 0x08 */
} FT_Size_Metrics;

typedef struct TT_SizeRec_
{
  unsigned char unk0x00[0x40];        /* 0x00 */
  FT_Size_Metrics* metrics;           /* 0x40 */
} TT_SizeRec, *TT_Size;

typedef struct TT_DriverRec_
{
  unsigned char unk0x00[0x78];        /* 0x00 */
  FT_UInt interpreter_version;        /* 0x78 */
} TT_DriverRec, *TT_Driver;

typedef struct TT_FaceRec_
{
  unsigned char unk0x00[0x90];        /* 0x00 */
  TT_Driver driver;                   /* 0x90 (root.driver) */
} TT_FaceRec, *TT_Face;

typedef struct TT_LoaderRec_
{
  TT_Face face;                       /* 0x00 */
  TT_Size size;                       /* 0x08 */
  unsigned char unk0x10[0x8];         /* 0x10 */
  FT_GlyphLoader gloader;             /* 0x18 */
  FT_Int32 load_flags;                /* 0x20 */
} TT_LoaderRec, *TT_Loader;

#define FT_FACE_DRIVER( x )  ( (x)->driver )

// The verified bodies of FT_Hypot (FT_Vector_Length) and the two trig helpers it calls, kept in the unit so the
// compiler knows they touch nothing of the caller's (MATCHING_LESSONS: callee knowledge under LTCG).
typedef unsigned int FT_UInt32;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_UInt64;
typedef FT_Fixed FT_Angle;
struct FT_Vector_FT
{
    FT_Pos x;
    FT_Pos y;
};
#define FT_ABS(a) ((a) < 0 ? -(a) : (a))
#define FT_TRIG_SAFE_MSB 29

// FreeType FT_MSB (ftcalc.c, portable version)
static __forceinline FT_Int FT_MSB(FT_UInt32 z)
{
    FT_Int shift = 0;

    if (z & 0xFFFF0000UL)
    {
        z >>= 16;
        shift += 16;
    }
    if (z & 0x0000FF00UL)
    {
        z >>= 8;
        shift += 8;
    }
    if (z & 0x000000F0UL)
    {
        z >>= 4;
        shift += 4;
    }
    if (z & 0x0000000CUL)
    {
        z >>= 2;
        shift += 2;
    }
    if (z & 0x00000002UL)
    {
        shift += 1;
    }

    return shift;
}

// FreeType ft_trig_prenorm (fttrigon.c)
// 0x00000001409D9AB0
static __declspec(noinline) FT_Int sub_00000001409D9AB0(FT_Vector_FT* vec)
{
    FT_Pos x, y;
    FT_Int shift;

    x = vec->x;
    y = vec->y;

    shift = FT_MSB((FT_UInt32)(FT_ABS(x) | FT_ABS(y)));

    if (shift <= FT_TRIG_SAFE_MSB)
    {
        shift = FT_TRIG_SAFE_MSB - shift;
        vec->x = (FT_Pos)((FT_ULong)x << shift);
        vec->y = (FT_Pos)((FT_ULong)y << shift);
    }
    else
    {
        shift -= FT_TRIG_SAFE_MSB;
        vec->x = x >> shift;
        vec->y = y >> shift;
        shift = -shift;
    }

    return shift;
}

#define FT_ANGLE_PI (180L << 16)
#define FT_ANGLE_PI2 (FT_ANGLE_PI / 2)
#define FT_TRIG_MAX_ITERS 23
#define FT_PAD_FLOOR(x, n) ((x) & ~((n) - 1))
#define FT_PAD_ROUND(x, n) FT_PAD_FLOOR((x) + ((n) / 2), n)

// ft_trig_arctan_table
extern const FT_Angle g_000000014165DEE0[];   // 0x000000014165DEE0

// FreeType ft_trig_pseudo_polarize (fttrigon.c)
// 0x00000001409D9B90
static __declspec(noinline) void sub_00000001409D9B90(FT_Vector_FT* vec)
{
    FT_Angle theta;
    FT_Int i;
    FT_Fixed x, y, xtemp, b;
    const FT_Angle* arctanptr;

    x = vec->x;
    y = vec->y;

    if (y > x)
    {
        if (y > -x)
        {
            theta = FT_ANGLE_PI2;
            xtemp = y;
            y = -x;
            x = xtemp;
        }
        else
        {
            theta = y > 0 ? FT_ANGLE_PI : -FT_ANGLE_PI;
            x = -x;
            y = -y;
        }
    }
    else
    {
        if (y < -x)
        {
            theta = -FT_ANGLE_PI2;
            xtemp = -y;
            y = x;
            x = xtemp;
        }
        else
        {
            theta = 0;
        }
    }

    arctanptr = g_000000014165DEE0;

    for (i = 1, b = 1; i < FT_TRIG_MAX_ITERS; b <<= 1, i++)
    {
        if (y > 0)
        {
            xtemp = x + ((y + b) >> i);
            y = y - ((x + b) >> i);
            x = xtemp;
            theta += *arctanptr++;
        }
        else
        {
            xtemp = x - ((y + b) >> i);
            y = y + ((x + b) >> i);
            x = xtemp;
            theta -= *arctanptr++;
        }
    }

    if (theta >= 0)
        theta = FT_PAD_ROUND(theta, 16);
    else
        theta = -FT_PAD_ROUND(-theta, 16);

    vec->x = x;
    vec->y = theta;
}

#define FT_TRIG_SCALE 0xDBD95B16UL


// FreeType ft_trig_downscale (fttrigon.c, 64-bit path)
static __forceinline FT_Fixed ft_trig_downscale(FT_Fixed val)
{
    FT_Int s = 1;
    FT_UInt64 v;

    if (val < 0)
    {
        val = -val;
        s = -1;
    }

    v = (FT_UInt64)val * FT_TRIG_SCALE + 0x40000000UL;
    val = (FT_Fixed)(v >> 32);

    return s < 0 ? -val : val;
}

// FreeType FT_Vector_Length (fttrigon.c). The whole-program optimizer passes the vector's two
// coordinates in registers in place of the pointer.
// 0x00000001409D5720
static __declspec(noinline) FT_Fixed sub_00000001409D5720(FT_Pos x, FT_Pos y)
{
    FT_Int shift;
    FT_Vector_FT v;

    // LTCG passed the vector as one packed 64-bit value; rebuilding it that way keeps its 64-bit copy
    *(unsigned long long*)&v = ((unsigned long long)(FT_ULong)y << 32) | (FT_ULong)x;

    if (v.x == 0)
    {
        return FT_ABS(v.y);
    }
    else if (v.y == 0)
    {
        return FT_ABS(v.x);
    }

    shift = sub_00000001409D9AB0(&v);
    sub_00000001409D9B90(&v);

    v.x = ft_trig_downscale(v.x);

    if (shift > 0)
        return (v.x + (1L << (shift - 1))) >> shift;

    return (FT_Fixed)((FT_UInt32)v.x << -shift);
}

#define FT_Hypot sub_00000001409D5720
// FT_Vector_Transform
void sub_00000001409D9380(FT_Vector_1409D9380* vector, const FT_Matrix_1409D9380* matrix);   // 0x00000001409D9380
#define FT_Vector_Transform sub_00000001409D9380

static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
  FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
}

static inline void FT_Outline_Transform(const FT_Outline* outline, const FT_Matrix* matrix)
{
  FT_Vector*  vec;
  FT_Vector*  limit;


  if ( !outline || !matrix )
    return;

  vec   = outline->points;
  limit = vec + outline->n_points;

  for ( ; vec < limit; vec++ )
    FT_Vector_Transform( vec, matrix );
}

static inline void FT_Outline_Translate(const FT_Outline* outline, FT_Pos xOffset, FT_Pos yOffset)
{
  FT_UShort   n;
  FT_Vector*  vec;


  if ( !outline )
    return;

  vec = outline->points;

  for ( n = 0; n < outline->n_points; n++ )
  {
    vec->x += xOffset;
    vec->y += yOffset;
    vec++;
  }
}

// 0x0000000140A052F0
FT_Error sub_0000000140A052F0(TT_Loader loader, FT_SubGlyph subglyph, FT_UInt start_point, FT_UInt num_base_points)
{
  FT_GlyphLoader  gloader = loader->gloader;
  FT_Outline      current;
  FT_Bool         have_scale;
  FT_Pos          x, y;


  current.points   = gloader->base.outline.points +
                       num_base_points;
  current.n_points = gloader->base.outline.n_points -
                       (short)num_base_points;

  have_scale = FT_BOOL( subglyph->flags & ( WE_HAVE_A_SCALE     |
                                            WE_HAVE_AN_XY_SCALE |
                                            WE_HAVE_A_2X2       ) );

  /* perform the transform required for this subglyph */
  if ( have_scale )
    FT_Outline_Transform( &current, &subglyph->transform );

  /* get offset */
  if ( !( subglyph->flags & ARGS_ARE_XY_VALUES ) )
  {
    FT_UInt     num_points = (FT_UInt)gloader->base.outline.n_points;
    FT_UInt     k = (FT_UInt)subglyph->arg1;
    FT_UInt     l = (FT_UInt)subglyph->arg2;
    FT_Vector*  p1;
    FT_Vector*  p2;


    /* match l-th point of the newly loaded component to the k-th point */
    /* of the previously loaded components.                             */

    /* change to the point numbers used by our outline */
    k += start_point;
    l += num_base_points;
    if ( k >= num_base_points ||
         l >= num_points      )
      return FT_THROW( Invalid_Composite );

    p1 = gloader->base.outline.points + k;
    p2 = gloader->base.outline.points + l;

    x = p1->x - p2->x;
    y = p1->y - p2->y;
  }
  else
  {
    x = subglyph->arg1;
    y = subglyph->arg2;

    if ( !x && !y )
      return FT_Err_Ok;

    /* Use a default value dependent on                                  */
    /* TT_CONFIG_OPTION_COMPONENT_OFFSET_SCALED.  This is useful for old */
    /* TT fonts which don't set the xxx_COMPONENT_OFFSET bit.            */

    if ( have_scale &&
         ( subglyph->flags & SCALED_COMPONENT_OFFSET ) )
    {
      FT_Fixed  mac_xscale = FT_Hypot( subglyph->transform.xx,
                                       subglyph->transform.xy );
      FT_Fixed  mac_yscale = FT_Hypot( subglyph->transform.yy,
                                       subglyph->transform.yx );


      x = FT_MulFix( x, mac_xscale );
      y = FT_MulFix( y, mac_yscale );
    }

    if ( !( loader->load_flags & FT_LOAD_NO_SCALE ) )
    {
      FT_Fixed  x_scale = loader->size->metrics->x_scale;
      FT_Fixed  y_scale = loader->size->metrics->y_scale;


      x = FT_MulFix( x, x_scale );
      y = FT_MulFix( y, y_scale );

      if ( subglyph->flags & ROUND_XY_TO_GRID )
      {
        TT_Face    face   = loader->face;
        TT_Driver  driver = FT_FACE_DRIVER( face );


        if ( IS_HINTED( loader->load_flags ) )
        {
          /*
           * We round the horizontal offset only if there is hinting along
           * the x axis; this corresponds to integer advance width values.
           */
          if ( driver->interpreter_version == TT_INTERPRETER_VERSION_35 )
            x = FT_PIX_ROUND( x );

          y = FT_PIX_ROUND( y );
        }
      }
    }
  }

  if ( x || y )
    FT_Outline_Translate( &current, x, y );

  return FT_Err_Ok;
}
