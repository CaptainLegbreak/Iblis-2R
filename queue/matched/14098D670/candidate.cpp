// psh_glyph_init of FreeType 2.9.1, src/pshinter/pshalgo.c, with ft_corner_is_flat of src/base/ftcalc.c (FreeType licence): the library's own text.
// iblis: lang:c
#include <stddef.h>
#include <string.h>

typedef unsigned char FT_Byte;
typedef signed char FT_Char;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef signed long FT_Pos;
typedef int FT_Error;
#define FT_Err_Ok 0
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Unknown_File_Format 0x02
#define FT_ERR_Invalid_File_Format 0x03
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Unimplemented_Feature 0x07
#define FT_ERR_Invalid_Table 0x08
#define FT_ERR_Invalid_Offset 0x09
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
#define FT_SET_ERROR( expression ) ( ( error = (expression) ) != 0 )

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_
{
    void* user;                                                             /* 0x00 */
    void* (*alloc)( FT_Memory memory, long size );                          /* 0x08 */
    void (*free)( FT_Memory memory, void* block );                          /* 0x10 */
    void* (*realloc)( FT_Memory memory, long cur_size, long new_size, void* block );   /* 0x18 */
};
typedef struct FT_StreamRec_* FT_Stream;
struct FT_StreamRec_
{
    unsigned char* base;                                                    /* 0x00 */
    unsigned long size;                                                     /* 0x08 */
    unsigned long pos;                                                      /* 0x0C */
    void* descriptor;                                                       /* 0x10 */
    void* pathname;                                                         /* 0x18 */
    unsigned long (*read)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );   /* 0x20 */
    void (*close)( FT_Stream stream );                                      /* 0x28 */
    FT_Memory memory;                                                       /* 0x30 */
    unsigned char* cursor;                                                  /* 0x38 */
    unsigned char* limit;                                                   /* 0x40 */
};

typedef struct FT_Vector_ { FT_Pos x; FT_Pos y; } FT_Vector;
typedef struct FT_Outline_
{
    short n_contours;                                                       /* 0x00 */
    short n_points;                                                         /* 0x02 */
    FT_Vector* points;                                                      /* 0x08 */
    char* tags;                                                             /* 0x10 */
    short* contours;                                                        /* 0x18 */
    int flags;                                                              /* 0x20 */
} FT_Outline;
#define FT_CURVE_TAG_ON 0x01
#define FT_ABS( a ) ( (a) < 0 ? -(a) : (a) )
#define FT_HYPOT( x, y ) ( x = FT_ABS( x ), y = FT_ABS( y ), x > y ? x + ( 3 * y >> 3 ) : y + ( 3 * x >> 3 ) )

/* the hinter's records (pshrec.h, pshglob.h, pshalgo.h) */
typedef struct PS_Hint_TableRec_
{
    FT_UInt num_hints;                                                      /* 0x00 */
    FT_UInt max_hints;                                                      /* 0x04 */
    void* hints;                                                            /* 0x08 */
} PS_Hint_TableRec, *PS_Hint_Table;
typedef struct PS_Mask_TableRec_
{
    FT_UInt num_masks;                                                      /* 0x00 */
    FT_UInt max_masks;                                                      /* 0x04 */
    void* masks;                                                            /* 0x08 */
} PS_Mask_TableRec, *PS_Mask_Table;
typedef struct PS_DimensionRec_
{
    PS_Hint_TableRec hints;                                                 /* 0x00 */
    PS_Mask_TableRec masks;                                                 /* 0x10 */
    PS_Mask_TableRec counters;                                              /* 0x20 */
} PS_DimensionRec, *PS_Dimension;
typedef struct PS_HintsRec_
{
    FT_Memory memory;                                                       /* 0x00 */
    FT_Error error;                                                         /* 0x08 */
    FT_UInt32 magic;                                                        /* 0x0C */
    int hint_type;                                                          /* 0x10 */
    PS_DimensionRec dimension[2];                                           /* 0x18 */
} PS_HintsRec, *PS_Hints;
typedef struct PSH_GlobalsRec_
{
    FT_Memory memory;                                                       /* 0x00 */
} PSH_GlobalsRec, *PSH_Globals;
typedef struct PSH_Hint_TableRec_
{
    FT_UInt max_hints;                                                      /* 0x00 */
    FT_UInt num_hints;                                                      /* 0x04 */
    void* hints;                                                            /* 0x08 */
    void* sort;                                                             /* 0x10 */
    void* sort_global;                                                      /* 0x18 */
    FT_UInt num_zones;                                                      /* 0x20 */
    void* zones;                                                            /* 0x28 */
    void* zone;                                                             /* 0x30 */
    PS_Mask_Table hint_masks;                                               /* 0x38 */
    PS_Mask_Table counter_masks;                                            /* 0x40 */
} PSH_Hint_TableRec, *PSH_Hint_Table;
typedef struct PSH_PointRec_* PSH_Point;
typedef struct PSH_ContourRec_* PSH_Contour;
enum { PSH_DIR_NONE = 4, PSH_DIR_UP = -1, PSH_DIR_DOWN = 1, PSH_DIR_LEFT = -2, PSH_DIR_RIGHT = 2 };
#define PSH_POINT_OFF 1U
#define PSH_POINT_SMOOTH 2U
typedef struct PSH_PointRec_
{
    PSH_Point prev;                                                         /* 0x00 */
    PSH_Point next;                                                         /* 0x08 */
    PSH_Contour contour;                                                    /* 0x10 */
    FT_UInt flags;                                                          /* 0x18 */
    FT_UInt flags2;                                                         /* 0x1C */
    FT_Char dir_in;                                                         /* 0x20 */
    FT_Char dir_out;                                                        /* 0x21 */
    void* hint;                                                             /* 0x28 */
    FT_Pos org_u;                                                           /* 0x30 */
    FT_Pos org_v;                                                           /* 0x34 */
    FT_Pos cur_u;                                                           /* 0x38 */
} PSH_PointRec;
typedef struct PSH_ContourRec_
{
    PSH_Point start;                                                        /* 0x00 */
    FT_UInt count;                                                          /* 0x08 */
} PSH_ContourRec;
typedef struct PSH_GlyphRec_
{
    FT_UInt num_points;                                                     /* 0x00 */
    FT_UInt num_contours;                                                   /* 0x04 */
    PSH_Point points;                                                       /* 0x08 */
    PSH_Contour contours;                                                   /* 0x10 */
    FT_Memory memory;                                                       /* 0x18 */
    FT_Outline* outline;                                                    /* 0x20 */
    PSH_Globals globals;                                                    /* 0x28 */
    PSH_Hint_TableRec hint_tables[2];                                       /* 0x30 */
    FT_Bool vertical;                                                       /* 0xC0 */
    FT_Int major_dir;                                                       /* 0xC4 */
    FT_Int minor_dir;                                                       /* 0xC8 */
    FT_Bool do_horz_hints;                                                  /* 0xCC */
    FT_Bool do_vert_hints;                                                  /* 0xCD */
    FT_Bool do_horz_snapping;                                               /* 0xCE */
    FT_Bool do_vert_snapping;                                               /* 0xCF */
    FT_Bool do_stem_adjust;                                                 /* 0xD0 */
} PSH_GlyphRec, *PSH_Glyph;
void psh_glyph_compute_inflections( PSH_Glyph glyph );   // 0x000000014098D4C0
FT_Error psh_hint_table_init( PSH_Hint_Table table, PS_Hint_Table hints, PS_Mask_Table hint_masks, PS_Mask_Table counter_masks, FT_Memory memory );   // 0x000000014098CD10
static __forceinline void
ft_mem_free( FT_Memory memory, const void *P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline void*
ft_mem_qrealloc( FT_Memory  memory,
                 FT_Long    item_size,
                 FT_Long    cur_count,
                 FT_Long    new_count,
                 void*      block,
                 FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;

    if ( cur_count < 0 || new_count < 0 || item_size < 0 )
    {
      /* may help catch/prevent nasty security issues */
      error = FT_THROW( Invalid_Argument );
    }
    else if ( new_count == 0 || item_size == 0 )
    {
      ft_mem_free( memory, block );
      block = NULL;
    }
    else if ( new_count > 0x7FFFFFFF / item_size )
    {
      error = FT_THROW( Array_Too_Large );
    }
    else if ( cur_count == 0 )
    {
      block = memory->alloc( memory, new_count * item_size );
      if ( block == NULL )
        error = FT_THROW( Out_Of_Memory );
    }
    else
    {
      void*    block2;
      FT_Long  cur_size = cur_count * item_size;
      FT_Long  new_size = new_count * item_size;

      block2 = memory->realloc( memory, cur_size, new_size, block );
      if ( !block2 )
        error = FT_THROW( Out_Of_Memory );
      else
        block = block2;
    }

    *p_error = error;
    return block;
}

static __forceinline void*
ft_mem_realloc( FT_Memory  memory,
                FT_Long    item_size,
                FT_Long    cur_count,
                FT_Long    new_count,
                void*      block,
                FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;

    block = ft_mem_qrealloc( memory, item_size, cur_count, new_count, block, &error );
    if ( !error && new_count > cur_count )
      memset( (char*)block + cur_count * item_size, 0, (size_t)( ( new_count - cur_count ) * item_size ) );

    *p_error = error;
    return block;
}

#define FT_NEW_ARRAY( ptr, count ) ( ( ptr ) = ft_mem_realloc( memory, sizeof ( *( ptr ) ), 0, (FT_Long)( count ), NULL, &error ), error != 0 )

/* ftcalc.c */
static __forceinline FT_Int
ft_corner_is_flat( FT_Pos  in_x,
                   FT_Pos  in_y,
                   FT_Pos  out_x,
                   FT_Pos  out_y )
{
    FT_Pos  ax = in_x + out_x;
    FT_Pos  ay = in_y + out_y;

    FT_Pos  d_in, d_out, d_hypot;


    /* The idea of this function is to compare the length of the */
    /* hypotenuse with the `in' and `out' length.  The `corner'  */
    /* represented by `in' and `out' is flat if the hypotenuse's */
    /* length isn't too large.                                   */
    /*                                                           */
    /* This approach has the advantage that the angle between    */
    /* `in' and `out' is not checked.  In case one of the two    */
    /* vectors is `dominant', this is, much larger than the      */
    /* other vector, we thus always have a flat corner.          */
    /*                                                           */
    /*                hypotenuse                                 */
    /*       x---------------------------x                       */
    /*        \                      /                           */
    /*         \                /                                */
    /*      in  \          /  out                                */
    /*           \    /                                          */
    /*            o                                              */
    /*              Point                                        */

    d_in    = FT_HYPOT( in_x, in_y );
    d_out   = FT_HYPOT( out_x, out_y );
    d_hypot = FT_HYPOT( ax, ay );

    /* now do a simple length comparison: */
    /*                                    */
    /*   d_in + d_out < 17/16 d_hypot     */

    return ( d_in + d_out - d_hypot ) < ( d_hypot >> 4 );
}

/* compute direction */
static __forceinline int
psh_compute_dir( FT_Pos  dx,
                 FT_Pos  dy )
{
    FT_Pos  ax, ay;
    int     result = PSH_DIR_NONE;


    ax = FT_ABS( dx );
    ay = FT_ABS( dy );

    if ( ay * 12 < ax )
    {
      /* |dy| <<< |dx|  means a near-horizontal segment */
      result = ( dx >= 0 ) ? PSH_DIR_RIGHT : PSH_DIR_LEFT;
    }
    else if ( ax * 12 < ay )
    {
      /* |dx| <<< |dy|  means a near-vertical segment */
      result = ( dy >= 0 ) ? PSH_DIR_UP : PSH_DIR_DOWN;
    }

    return result;
}

/* load outline point coordinates into hinter glyph */
static __forceinline void
psh_glyph_load_points( PSH_Glyph  glyph,
                       FT_Int     dimension )
{
    FT_Vector*  vec   = glyph->outline->points;
    PSH_Point   point = glyph->points;
    FT_UInt     count = glyph->num_points;


    for ( ; count > 0; count--, point++, vec++ )
    {
      point->flags2 = 0;
      point->hint   = NULL;
      if ( dimension == 0 )
      {
        point->org_u = vec->x;
        point->org_v = vec->y;
      }
      else
      {
        point->org_u = vec->y;
        point->org_v = vec->x;
      }
    }
}

// 0x000000014098D670
FT_Error sub_000000014098D670( PSH_Glyph    glyph,
                               FT_Outline*  outline,
                               PS_Hints     ps_hints,
                               PSH_Globals  globals )
{
    FT_Error   error;
    FT_Memory  memory;


    /* clear all fields */
    memset( glyph, 0, sizeof ( *glyph ) );

    memory = glyph->memory = globals->memory;

    /* allocate and setup points + contours arrays */
    if ( FT_NEW_ARRAY( glyph->points,   outline->n_points   ) ||
         FT_NEW_ARRAY( glyph->contours, outline->n_contours ) )
      goto Exit;

    glyph->num_points   = (FT_UInt)outline->n_points;
    glyph->num_contours = (FT_UInt)outline->n_contours;

    {
      FT_UInt      first = 0, next, n;
      PSH_Point    points  = glyph->points;
      PSH_Contour  contour = glyph->contours;


      for ( n = 0; n < glyph->num_contours; n++ )
      {
        FT_UInt    count;
        PSH_Point  point;


        next  = (FT_UInt)outline->contours[n] + 1;
        count = next - first;

        contour->start = points + first;
        contour->count = count;

        if ( count > 0 )
        {
          point = points + first;

          point->prev    = points + next - 1;
          point->contour = contour;

          for ( ; count > 1; count-- )
          {
            point[0].next = point + 1;
            point[1].prev = point;
            point++;
            point->contour = contour;
          }
          point->next = points + first;
        }

        contour++;
        first = next;
      }
    }

    {
      PSH_Point   points = glyph->points;
      PSH_Point   point  = points;
      FT_Vector*  vec    = outline->points;
      FT_UInt     n;


      for ( n = 0; n < glyph->num_points; n++, point++ )
      {
        FT_Int  n_prev = (FT_Int)( point->prev - points );
        FT_Int  n_next = (FT_Int)( point->next - points );
        FT_Pos  dxi, dyi, dxo, dyo;


        if ( !( outline->tags[n] & FT_CURVE_TAG_ON ) )
          point->flags = PSH_POINT_OFF;

        dxi = vec[n].x - vec[n_prev].x;
        dyi = vec[n].y - vec[n_prev].y;

        point->dir_in = (FT_Char)psh_compute_dir( dxi, dyi );

        dxo = vec[n_next].x - vec[n].x;
        dyo = vec[n_next].y - vec[n].y;

        point->dir_out = (FT_Char)psh_compute_dir( dxo, dyo );

        /* detect smooth points */
        if ( point->flags & PSH_POINT_OFF )
          point->flags |= PSH_POINT_SMOOTH;

        else if ( point->dir_in == point->dir_out )
        {
          if ( point->dir_out != PSH_DIR_NONE           ||
               ft_corner_is_flat( dxi, dyi, dxo, dyo ) )
            point->flags |= PSH_POINT_SMOOTH;
        }
      }
    }

    glyph->outline = outline;
    glyph->globals = globals;

    psh_glyph_load_points( glyph, 0 );
    psh_glyph_compute_inflections( glyph );

    /* now deal with hints tables */
    /* NULL for the fourth argument: the published source passes &ps_hints->dimension[n].counters, which psh_hint_table_init does */
    /* not read (FT_UNUSED), and link-time code generation dropped it before the calls were scheduled                            */
    error = psh_hint_table_init( &glyph->hint_tables [0],
                                 &ps_hints->dimension[0].hints,
                                 &ps_hints->dimension[0].masks,
                                 NULL,
                                 memory );
    if ( error )
      goto Exit;

    error = psh_hint_table_init( &glyph->hint_tables [1],
                                 &ps_hints->dimension[1].hints,
                                 &ps_hints->dimension[1].masks,
                                 NULL,
                                 memory );
    if ( error )
      goto Exit;

  Exit:
    return error;
}
