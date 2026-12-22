// cff_decoder_init from the published source of FreeType 2.9.1 (src/psaux/cffdecode.c, src/base/ftgloadr.c, src/psaux/psobjs.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2017-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define NULL  0
#define FT_SIZE( x )          ( (FT_Size)(x) )
#define FT_GLYPHLOADER_CHECK_P( _loader, _count )       \
  ( (_count) == 0                                    || \
    ( (FT_UInt)(_loader)->base.outline.n_points    +    \
      (FT_UInt)(_loader)->current.outline.n_points +    \
      (FT_UInt)(_count) ) <= (_loader)->max_points   )
#define FT_GLYPHLOADER_CHECK_C( _loader, _count )         \
  ( (_count) == 0                                      || \
    ( (FT_UInt)(_loader)->base.outline.n_contours    +    \
      (FT_UInt)(_loader)->current.outline.n_contours +    \
      (FT_UInt)(_count) ) <= (_loader)->max_contours   )
#define FT_TYPEOF( type )
#define FT_PAD_FLOOR( x, n )  ( (x) & ~FT_TYPEOF( x )( (n) - 1 ) )
#define FT_PAD_CEIL( x, n )   FT_PAD_FLOOR( (x) + (n) - 1, n )
#define SHRT_MAX 32767
#define FT_OUTLINE_POINTS_MAX    SHRT_MAX
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_RENEW_ARRAY( ptr, cursz, newsz )                     \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 (FT_Long)(cursz),  \
                                                 (FT_Long)(newsz),  \
                                                 (ptr),             \
                                                 &error ) )
#define FT_RENEW_ARRAY( ptr, curcnt, newcnt )                           \
          FT_MEM_SET_ERROR( FT_MEM_RENEW_ARRAY( ptr, curcnt, newcnt ) )
#define ft_memmove  memmove
#define FT_MEM_MOVE( dest, source, count )               \
          ft_memmove( dest, source, (FT_Offset)(count) )
#define FT_ARRAY_MOVE( dest, source, count )                     \
          FT_MEM_MOVE( dest,                                     \
                       source,                                   \
                       (FT_Offset)(count) * sizeof ( *(dest) ) )
#define FT_OUTLINE_CONTOURS_MAX  SHRT_MAX
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_GLYPHLOADER_CHECK_POINTS( _loader, _points, _contours ) \
  ( ( FT_GLYPHLOADER_CHECK_P( _loader, _points )   &&              \
      FT_GLYPHLOADER_CHECK_C( _loader, _contours ) )               \
    ? 0                                                            \
    : FT_GlyphLoader_CheckPoints( (_loader),                       \
                                  (FT_UInt)(_points),              \
                                  (FT_UInt)(_contours) ) )
#define FT_CURVE_TAG_ON            1
#define FT_CURVE_TAG_CUBIC         2

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
};
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  short n_contours;             /* 0x000 */
  short n_points;               /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Vector* points;            /* 0x008 */
  char* tags;                   /* 0x010 */
  short* contours;              /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} FT_Outline;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_Generic_
{
  void* data;                   /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
} FT_Generic;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_GlyphSlot glyph;            /* 0x078 */
  unsigned char  unk0x080[0x18]; /* 0x080 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x30]; /* 0x0A0 */
  FT_Face_Internal internal;     /* 0x0D0 */
} FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x30]; /* 0x008 */
  FT_Size_Internal internal;     /* 0x038 */
} FT_SizeRec;
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_Slot_InternalRec_* FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x48]; /* 0x010 */
  FT_Vector advance;             /* 0x058 */
  unsigned char  unk0x060[0x38]; /* 0x060 */
  FT_Outline outline;            /* 0x098 */
  FT_UInt num_subglyphs;         /* 0x0C0 */
  unsigned char  unk0x0C4[0x4];  /* 0x0C4 */
  FT_SubGlyph subglyphs;         /* 0x0C8 */
  unsigned char  unk0x0D0[0x20]; /* 0x0D0 */
  FT_Slot_Internal internal;     /* 0x0F0 */
} FT_GlyphSlotRec;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef struct FT_SubGlyphRec_  FT_SubGlyphRec;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;           /* 0x000 */
  FT_Vector* extra_points;      /* 0x028 */
  FT_Vector* extra_points2;     /* 0x030 */
  FT_UInt num_subglyphs;        /* 0x038 */
  unsigned char  unk0x03C[0x4]; /* 0x03C */
  FT_SubGlyph subglyphs;        /* 0x040 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  FT_Memory memory;             /* 0x000 */
  FT_UInt max_points;           /* 0x008 */
  FT_UInt max_contours;         /* 0x00C */
  FT_UInt max_subglyphs;        /* 0x010 */
  FT_Bool use_extra;            /* 0x014 */
  unsigned char  unk0x015[0x3]; /* 0x015 */
  FT_GlyphLoadRec base;         /* 0x018 */
  FT_GlyphLoadRec current;      /* 0x060 */
  unsigned char  unk0x0A8[0x8]; /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct FT_Face_InternalRec_  FT_Face_InternalRec;
typedef struct FT_Slot_InternalRec_
{
  FT_GlyphLoader loader;         /* 0x000 */
  unsigned char  unk0x008[0x20]; /* 0x008 */
  void* glyph_hints;             /* 0x028 */
} FT_GlyphSlot_InternalRec;
typedef struct FT_Size_InternalRec_
{
  void* module_data;             /* 0x000 */
  unsigned char  unk0x008[0x20]; /* 0x008 */
} FT_Size_InternalRec;
typedef struct PSH_GlobalsRec_* PSH_Globals;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2D0]; /* 0x0D8 */
  FT_Generic extra;               /* 0x3A8 */
  unsigned char  unk0x3B8[0xD8];  /* 0x3B8 */
} TT_FaceRec;
typedef struct CFF_IndexRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_UInt count;                 /* 0x010 */
  unsigned char  unk0x014[0x1C]; /* 0x014 */
} CFF_IndexRec, *CFF_Index;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_FontRecDictRec_
{
  unsigned char  unk0x000[0x2C]; /* 0x000 */
  FT_Int charstring_type;        /* 0x02C */
  unsigned char  unk0x030[0x8C]; /* 0x030 */
} CFF_FontRecDictRec, *CFF_FontRecDict;
typedef struct CFF_SubFontRec_
{
  CFF_FontRecDictRec font_dict;   /* 0x000 */
  unsigned char  unk0x0BC[0x214]; /* 0x0BC */
} CFF_SubFontRec;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x10];   /* 0x000 */
  FT_Memory memory;                /* 0x010 */
  unsigned char  unk0x018[0x78];   /* 0x018 */
  CFF_IndexRec global_subrs_index; /* 0x090 */
  unsigned char  unk0x0C0[0x4F8];  /* 0x0C0 */
  FT_Byte** global_subrs;          /* 0x5B8 */
  unsigned char  unk0x5C0[0x20];   /* 0x5C0 */
  CFF_SubFontRec top_font;         /* 0x5E0 */
  unsigned char  unk0x8B0[0x890];  /* 0x8B0 */
} CFF_FontRec;
typedef struct CFF_SizeRec_
{
  FT_SizeRec root;              /* 0x000 */
  unsigned char  unk0x040[0x8]; /* 0x040 */
} CFF_SizeRec, *CFF_Size;
typedef struct CFF_GlyphSlotRec_
{
  FT_GlyphSlotRec root;          /* 0x000 */
  unsigned char  unk0x0F8[0x10]; /* 0x0F8 */
} CFF_GlyphSlotRec, *CFF_GlyphSlot;
typedef struct CFF_InternalRec_
{
  PSH_Globals topfont;            /* 0x000 */
  unsigned char  unk0x008[0x800]; /* 0x008 */
} CFF_InternalRec, *CFF_Internal;
typedef FT_Error (*CFF_Decoder_Get_Glyph_Callback)( TT_Face face, FT_UInt glyph_index, FT_Byte** pointer, FT_ULong* length );
typedef void (*CFF_Decoder_Free_Glyph_Callback)( TT_Face face, FT_Byte** pointer, FT_ULong length );
typedef struct CFF_Builder_ CFF_Builder;
typedef FT_Error (*CFF_Builder_Check_Points_Func)( CFF_Builder* builder, FT_Int count );
typedef void (*CFF_Builder_Add_Point_Func)( CFF_Builder* builder, FT_Pos x, FT_Pos y, FT_Byte flag );
typedef FT_Error (*CFF_Builder_Add_Point1_Func)( CFF_Builder* builder, FT_Pos x, FT_Pos y );
typedef FT_Error (*CFF_Builder_Start_Point_Func)( CFF_Builder* builder, FT_Pos x, FT_Pos y );
typedef void (*CFF_Builder_Close_Contour_Func)( CFF_Builder* builder );
typedef FT_Error (*CFF_Builder_Add_Contour_Func)( CFF_Builder* builder );
struct Update_1409F33E0
{
  void Apply();   // 0x00000001409F33E0
};
typedef struct CFF_Builder_FuncsRec_
{
  void (*init)( CFF_Builder* builder, TT_Face face, CFF_Size size, CFF_GlyphSlot glyph, FT_Bool hinting ); /* 0x000 */
  void (Update_1409F33E0::*done)();  /* cff_builder_done, folded with an equal function */ /* 0x008 */
  CFF_Builder_Check_Points_Func check_points;      /* 0x010 */
  CFF_Builder_Add_Point_Func add_point;            /* 0x018 */
  CFF_Builder_Add_Point1_Func add_point1;          /* 0x020 */
  CFF_Builder_Add_Contour_Func add_contour;        /* 0x028 */
  CFF_Builder_Start_Point_Func start_point;        /* 0x030 */
  CFF_Builder_Close_Contour_Func close_contour;    /* 0x038 */
} CFF_Builder_FuncsRec;
struct CFF_Builder_
{
  FT_Memory memory;              /* 0x000 */
  TT_Face face;                  /* 0x008 */
  CFF_GlyphSlot glyph;           /* 0x010 */
  FT_GlyphLoader loader;         /* 0x018 */
  FT_Outline* base;              /* 0x020 */
  FT_Outline* current;           /* 0x028 */
  FT_Pos pos_x;                  /* 0x030 */
  FT_Pos pos_y;                  /* 0x034 */
  FT_Vector left_bearing;        /* 0x038 */
  FT_Vector advance;             /* 0x040 */
  unsigned char  unk0x048[0x10]; /* 0x048 */
  FT_Bool path_begun;            /* 0x058 */
  FT_Bool load_points;           /* 0x059 */
  unsigned char  unk0x05A[0x6];  /* 0x05A */
  void* hints_funcs;             /* 0x060 */
  void* hints_globals;           /* 0x068 */
  CFF_Builder_FuncsRec funcs;    /* 0x070 */
};
typedef struct CFF_Decoder_
{
  CFF_Builder builder;                             /* 0x000 */
  CFF_Font cff;                                    /* 0x0B0 */
  unsigned char  unk0x0B8[0x344];                  /* 0x0B8 */
  FT_UInt num_globals;                             /* 0x3FC */
  unsigned char  unk0x400[0x4];                    /* 0x400 */
  FT_Int globals_bias;                             /* 0x404 */
  unsigned char  unk0x408[0x8];                    /* 0x408 */
  FT_Byte** globals;                               /* 0x410 */
  unsigned char  unk0x418[0xC];                    /* 0x418 */
  FT_Render_Mode hint_mode;                        /* 0x424 */
  unsigned char  unk0x428[0x10];                   /* 0x428 */
  CFF_Decoder_Get_Glyph_Callback get_glyph_callback; /* 0x438 */
  CFF_Decoder_Free_Glyph_Callback free_glyph_callback; /* 0x440 */
} CFF_Decoder;


static __forceinline void FT_GlyphLoader_Rewind(FT_GlyphLoader loader)
{
  FT_GlyphLoad  base    = &loader->base;
  FT_GlyphLoad  current = &loader->current;

  base->outline.n_points   = 0;
  base->outline.n_contours = 0;
  base->num_subglyphs      = 0;

  *current = *base;
}

static __forceinline void cff_builder_done(CFF_Builder* builder)
{
  CFF_GlyphSlot  glyph = builder->glyph;

  if ( glyph )
    glyph->root.outline = *builder->base;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  /* Note that we now accept `item_size == 0' as a valid parameter, in
   * order to cover very weird cases where an ALLOC_MULT macro would be
   * called.
   */
  if ( cur_count < 0 || new_count < 0 || item_size < 0 )
  {
    /* may help catch/prevent nasty security issues */
    error = FT_Err_Invalid_Argument;
  }
  else if ( new_count == 0 || item_size == 0 )
  {
    ft_mem_free( memory, block );
    block = NULL;
  }
  else if ( new_count > FT_INT_MAX / item_size )
  {
    error = FT_Err_Array_Too_Large;
  }
  else if ( cur_count == 0 )
  {
    FT_ASSERT( !block );

    block = memory->alloc( memory, new_count * item_size );
    if ( block == NULL )
      error = FT_Err_Out_Of_Memory;
  }
  else
  {
    FT_Pointer  block2;
    FT_Long     cur_size = cur_count * item_size;
    FT_Long     new_size = new_count * item_size;

    block2 = memory->realloc( memory, cur_size, new_size, block );
    if ( !block2 )
      error = FT_Err_Out_Of_Memory;
    else
      block = block2;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  block = ft_mem_qrealloc( memory, item_size,
                           cur_count, new_count, block, &error );
  if ( !error && new_count > cur_count )
    FT_MEM_ZERO( (char*)block + cur_count * item_size,
                 ( new_count - cur_count ) * item_size );

  *p_error = error;
  return block;
}

static __forceinline void FT_GlyphLoader_Adjust_Points(FT_GlyphLoader loader)
{
  FT_Outline*  base    = &loader->base.outline;
  FT_Outline*  current = &loader->current.outline;

  current->points   = base->points   + base->n_points;
  current->tags     = base->tags     + base->n_points;
  current->contours = base->contours + base->n_contours;

  /* handle extra points table - if any */
  if ( loader->use_extra )
  {
    loader->current.extra_points  = loader->base.extra_points +
                                    base->n_points;

    loader->current.extra_points2 = loader->base.extra_points2 +
                                    base->n_points;
  }
}

static __forceinline void FT_GlyphLoader_Reset(FT_GlyphLoader loader)
{
  FT_Memory memory = loader->memory;

  FT_FREE( loader->base.outline.points );
  FT_FREE( loader->base.outline.tags );
  FT_FREE( loader->base.outline.contours );
  FT_FREE( loader->base.extra_points );
  FT_FREE( loader->base.subglyphs );

  loader->base.extra_points2 = NULL;

  loader->max_points    = 0;
  loader->max_contours  = 0;
  loader->max_subglyphs = 0;

  FT_GlyphLoader_Rewind( loader );
}

static __forceinline FT_Error FT_GlyphLoader_CheckPoints(FT_GlyphLoader loader, FT_UInt n_points, FT_UInt n_contours)
{
  FT_Memory    memory  = loader->memory;
  FT_Error     error   = FT_Err_Ok;
  FT_Outline*  base    = &loader->base.outline;
  FT_Outline*  current = &loader->current.outline;
  FT_Bool      adjust  = 0;

  FT_UInt      new_max, old_max;

  /* check points & tags */
  new_max = (FT_UInt)base->n_points + (FT_UInt)current->n_points +
            n_points;
  old_max = loader->max_points;

  if ( new_max > old_max )
  {
    new_max = FT_PAD_CEIL( new_max, 8 );

    if ( new_max > FT_OUTLINE_POINTS_MAX )
      return FT_Err_Array_Too_Large;

    if ( FT_RENEW_ARRAY( base->points, old_max, new_max ) ||
         FT_RENEW_ARRAY( base->tags,   old_max, new_max ) )
      goto Exit;

    if ( loader->use_extra )
    {
      if ( FT_RENEW_ARRAY( loader->base.extra_points,
                           old_max * 2, new_max * 2 ) )
        goto Exit;

      FT_ARRAY_MOVE( loader->base.extra_points + new_max,
                     loader->base.extra_points + old_max,
                     old_max );

      loader->base.extra_points2 = loader->base.extra_points + new_max;
    }

    adjust = 1;
    loader->max_points = new_max;
  }

  /* check contours */
  old_max = loader->max_contours;
  new_max = (FT_UInt)base->n_contours + (FT_UInt)current->n_contours +
            n_contours;
  if ( new_max > old_max )
  {
    new_max = FT_PAD_CEIL( new_max, 4 );

    if ( new_max > FT_OUTLINE_CONTOURS_MAX )
      return FT_Err_Array_Too_Large;

    if ( FT_RENEW_ARRAY( base->contours, old_max, new_max ) )
      goto Exit;

    adjust = 1;
    loader->max_contours = new_max;
  }

  if ( adjust )
    FT_GlyphLoader_Adjust_Points( loader );

Exit:
  if ( error )
    FT_GlyphLoader_Reset( loader );

  return error;
}

static __forceinline FT_Error cff_check_points(CFF_Builder* builder, FT_Int count)
{
  return FT_GLYPHLOADER_CHECK_POINTS( builder->loader, count, 0 );
}

static __forceinline void cff_builder_add_point(CFF_Builder* builder, FT_Pos x, FT_Pos y, FT_Byte flag)
{
  FT_Outline*  outline = builder->current;

  if ( builder->load_points )
  {
    FT_Vector*  point   = outline->points + outline->n_points;
    FT_Byte*    control = (FT_Byte*)outline->tags + outline->n_points;

    {
      /* cf2_decoder_parse_charstrings uses 16.16 coordinates */
      point->x = x >> 10;
      point->y = y >> 10;
    }
    *control = (FT_Byte)( flag ? FT_CURVE_TAG_ON : FT_CURVE_TAG_CUBIC );
  }

  outline->n_points++;
}

static __forceinline FT_Error cff_builder_add_point1(CFF_Builder* builder, FT_Pos x, FT_Pos y)
{
  FT_Error  error;

  error = cff_check_points( builder, 1 );
  if ( !error )
    cff_builder_add_point( builder, x, y, 1 );

  return error;
}

static __forceinline FT_Error cff_builder_add_contour(CFF_Builder* builder)
{
  FT_Outline*  outline = builder->current;
  FT_Error     error;

  if ( !builder->load_points )
  {
    outline->n_contours++;
    return FT_Err_Ok;
  }

  error = FT_GLYPHLOADER_CHECK_POINTS( builder->loader, 0, 1 );
  if ( !error )
  {
    if ( outline->n_contours > 0 )
      outline->contours[outline->n_contours - 1] =
        (short)( outline->n_points - 1 );

    outline->n_contours++;
  }

  return error;
}

static __forceinline FT_Error cff_builder_start_point(CFF_Builder* builder, FT_Pos x, FT_Pos y)
{
  FT_Error  error = FT_Err_Ok;

  /* test whether we are building a new contour */
  if ( !builder->path_begun )
  {
    builder->path_begun = 1;
    error = cff_builder_add_contour( builder );
    if ( !error )
      error = cff_builder_add_point1( builder, x, y );
  }

  return error;
}

static __forceinline void cff_builder_close_contour(CFF_Builder* builder)
{
  FT_Outline*  outline = builder->current;
  FT_Int       first;

  if ( !outline )
    return;

  first = outline->n_contours <= 1
          ? 0 : outline->contours[outline->n_contours - 2] + 1;

  /* We must not include the last point in the path if it */
  /* is located on the first point.                       */
  if ( outline->n_points > 1 )
  {
    FT_Vector*  p1      = outline->points + first;
    FT_Vector*  p2      = outline->points + outline->n_points - 1;
    FT_Byte*    control = (FT_Byte*)outline->tags + outline->n_points - 1;

    /* `delete' last point only if it coincides with the first    */
    /* point and if it is not a control point (which can happen). */
    if ( p1->x == p2->x && p1->y == p2->y )
      if ( *control == FT_CURVE_TAG_ON )
        outline->n_points--;
  }

  if ( outline->n_contours > 0 )
  {
    /* Don't add contours only consisting of one point, i.e., */
    /* check whether begin point and last point are the same. */
    if ( first == outline->n_points - 1 )
    {
      outline->n_contours--;
      outline->n_points--;
    }
    else
      outline->contours[outline->n_contours - 1] =
        (short)( outline->n_points - 1 );
  }
}

// cff_builder_init
void sub_00000001409F3830(CFF_Builder* builder, TT_Face face, CFF_Size size, CFF_GlyphSlot glyph, FT_Bool hinting);   // 0x00000001409F3830
// cff_check_points
FT_Error sub_00000001409F3410(CFF_Builder* builder, FT_Int count);   // 0x00000001409F3410
// iblis: differs FreeType prototype; this unit spells the record types its own way
// cff_builder_add_point
void sub_00000001409F3920(CFF_Builder* builder, FT_Pos x, FT_Pos y, FT_Byte flag);   // 0x00000001409F3920
// iblis: differs FreeType 2.9.1 declares it with these types; the ABI is the same
// cff_builder_add_point1
FT_Error sub_00000001409F3970(CFF_Builder* builder, FT_Pos x, FT_Pos y);   // 0x00000001409F3970
// iblis: differs FreeType 2.9.1 declares it with these types; the ABI is the same
// cff_builder_add_contour
FT_Error sub_00000001409F3A00(CFF_Builder* builder);   // 0x00000001409F3A00
// iblis: differs FreeType prototype; this unit spells the record types its own way
// cff_builder_start_point
FT_Error sub_00000001409F3A80(CFF_Builder* builder, FT_Pos x, FT_Pos y);   // 0x00000001409F3A80
// iblis: differs FreeType 2.9.1 declares it with these types; the ABI is the same
// cff_builder_close_contour
void sub_00000001409F3BB0(CFF_Builder* builder);   // 0x00000001409F3BB0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static const CFF_Builder_FuncsRec cff_builder_funcs =
  {
  sub_00000001409F3830,
  &Update_1409F33E0::Apply,
  sub_00000001409F3410,
  sub_00000001409F3920,
  sub_00000001409F3970,
  sub_00000001409F3A00,
  sub_00000001409F3A80,
  sub_00000001409F3BB0
  };

static __forceinline void cff_builder_init(CFF_Builder* builder, TT_Face face, CFF_Size size, CFF_GlyphSlot glyph, FT_Bool hinting)
{
  builder->path_begun  = 0;
  builder->load_points = 1;

  builder->face   = face;
  builder->glyph  = glyph;
  builder->memory = face->root.memory;

  if ( glyph )
  {
    FT_GlyphLoader  loader = glyph->root.internal->loader;

    builder->loader  = loader;
    builder->base    = &loader->base.outline;
    builder->current = &loader->current.outline;
    FT_GlyphLoader_Rewind( loader );

    builder->hints_globals = NULL;
    builder->hints_funcs   = NULL;

    if ( hinting && size )
    {
      FT_Size       ftsize   = FT_SIZE( size );
      CFF_Internal  internal = (CFF_Internal)ftsize->internal->module_data;

      if ( internal )
      {
        builder->hints_globals = (void *)internal->topfont;
        builder->hints_funcs   = glyph->root.internal->glyph_hints;
      }
    }
  }

  builder->pos_x = 0;
  builder->pos_y = 0;

  builder->left_bearing.x = 0;
  builder->left_bearing.y = 0;
  builder->advance.x      = 0;
  builder->advance.y      = 0;

  builder->funcs = cff_builder_funcs;
}

static __forceinline FT_Int cff_compute_bias(FT_Int in_charstring_type, FT_UInt num_subrs)
{
  FT_Int  result;

  if ( in_charstring_type == 1 )
    result = 0;
  else if ( num_subrs < 1240 )
    result = 107;
  else if ( num_subrs < 33900U )
    result = 1131;
  else
    result = 32768U;

  return result;
}

// 0x00000001409F4CC0
void sub_00000001409F4CC0(CFF_Decoder* decoder, TT_Face face, CFF_Size size, CFF_GlyphSlot slot, FT_Bool hinting, FT_Render_Mode hint_mode, CFF_Decoder_Get_Glyph_Callback get_callback, CFF_Decoder_Free_Glyph_Callback free_callback)
{
  CFF_Font  cff = (CFF_Font)face->extra.data;

  /* clear everything */
  FT_ZERO( decoder );

  /* initialize builder */
  cff_builder_init( &decoder->builder, face, size, slot, hinting );

  /* initialize Type2 decoder */
  decoder->cff          = cff;
  decoder->num_globals  = cff->global_subrs_index.count;
  decoder->globals      = cff->global_subrs;
  decoder->globals_bias = cff_compute_bias(
                            cff->top_font.font_dict.charstring_type,
                            decoder->num_globals );

  decoder->hint_mode = hint_mode;

  decoder->get_glyph_callback  = get_callback;
  decoder->free_glyph_callback = free_callback;
}
