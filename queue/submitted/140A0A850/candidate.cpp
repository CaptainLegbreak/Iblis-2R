// tt_set_mm_blend from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FALSE  0
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define NULL  0
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define TRUE   1
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE( x )          ( (FT_Face)(x) )
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Array_Too_Large = 0xa,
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
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x30]; /* 0x000 */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  unsigned char  unk0x008[0x90]; /* 0x008 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x1C]; /* 0x004 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2C0]; /* 0x0D8 */
  FT_Short* cvt;                  /* 0x398 */
  unsigned char  unk0x3A0[0x18];  /* 0x3A0 */
  const char* postscript_name;    /* 0x3B8 */
  unsigned char  unk0x3C0[0x8];   /* 0x3C0 */
  FT_Bool is_cff2;                /* 0x3C8 */
  FT_Bool doblend;                /* 0x3C9 */
  unsigned char  unk0x3CA[0x6];   /* 0x3CA */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;                 /* 0x000 */
  unsigned char  unk0x004[0x4];     /* 0x004 */
  FT_Fixed* coords;                 /* 0x008 */
  FT_Fixed* normalizedcoords;       /* 0x010 */
  FT_MM_Var* mmvar;                 /* 0x018 */
  unsigned char  unk0x020[0x8];     /* 0x020 */
  FT_Fixed* normalized_stylecoords; /* 0x028 */
  unsigned char  unk0x030[0x50];    /* 0x030 */
  FT_ULong* glyphoffsets;           /* 0x080 */
  unsigned char  unk0x088[0x8];     /* 0x088 */
} GX_BlendRec;

// ft_var_load_gvar
FT_Error sub_0000000140A096D0(TT_Face face);   // 0x0000000140A096D0
// ft_var_to_design
void sub_0000000140A09DF0(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Fixed* design);   // 0x0000000140A09DF0
// TT_Get_MM_Var
FT_Error sub_0000000140A09FA0(TT_Face face, FT_MM_Var* *master);   // 0x0000000140A09FA0
// tt_face_vary_cvt
FT_Error sub_0000000140A0B200(TT_Face face, FT_Stream stream);   // 0x0000000140A0B200
// tt_face_load_cvt
FT_Error sub_0000000140A14380(TT_Face face, FT_Stream stream);   // 0x0000000140A14380

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
    if ( P )
      memory->free( memory, (void*)P );
  }

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
    FT_Error error = FT_Err_Ok;
    if ( cur_count < 0 || new_count < 0 || item_size < 0 )
    {
      error = FT_Err_Invalid_Argument;
    }
    else if ( new_count == 0 || item_size == 0 )
    {
      ft_mem_free( memory, block );
      block = 0;
    }
    else if ( new_count > 2147483647 / item_size )
    {
      error = FT_Err_Array_Too_Large;
    }
    else if ( cur_count == 0 )
    {
      do { } while ( 0 );
      block = memory->alloc( memory, new_count * item_size );
      if ( block == 0 )
        error = FT_Err_Out_Of_Memory;
    }
    else
    {
      FT_Pointer block2;
      FT_Long cur_size = cur_count * item_size;
      FT_Long new_size = new_count * item_size;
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
    FT_Error error = FT_Err_Ok;
    block = ft_mem_qrealloc( memory, item_size,
                             cur_count, new_count, block, &error );
    if ( !error && new_count > cur_count )
      memset( (char*)block + cur_count * item_size, 0, (FT_Offset)(( new_count - cur_count ) * item_size) );
    *p_error = error;
    return block;
  }

// 0x0000000140A0A850
FT_Error sub_0000000140A0A850(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Bool set_design_coords)
{
  FT_Error    error = FT_Err_Ok;
  GX_Blend    blend;
  FT_MM_Var*  mmvar;
  FT_UInt     i;

  FT_Bool     all_design_coords = FALSE;

  FT_Memory   memory = face->root.memory;

  enum
  {
    mcvt_retain,
    mcvt_modify,
    mcvt_load

  } manageCvt;

  face->doblend = FALSE;

  if ( !face->blend )
  {
    if ( FT_SET_ERROR( sub_0000000140A09FA0( face, NULL ) ) )
      goto Exit;
  }

  blend = face->blend;
  mmvar = blend->mmvar;

  if ( num_coords > mmvar->num_axis )
  {
    num_coords = mmvar->num_axis;
  }

  for ( i = 0; i < num_coords; i++ )
  {
    if ( coords[i] < -0x00010000L || coords[i] > 0x00010000L )
    {
      error = FT_Err_Invalid_Argument;
      goto Exit;
    }
  }

  if ( !face->is_cff2 && !blend->glyphoffsets )
    if ( FT_SET_ERROR( sub_0000000140A096D0( face ) ) )
      goto Exit;

  if ( !blend->coords )
  {
    if ( FT_NEW_ARRAY( blend->coords, mmvar->num_axis ) )
      goto Exit;

    /* the first time we have to compute all design coordinates */
    all_design_coords = TRUE;
  }

  if ( !blend->normalizedcoords )
  {
    if ( FT_NEW_ARRAY( blend->normalizedcoords, mmvar->num_axis ) )
      goto Exit;

    manageCvt = mcvt_modify;

    /* If we have not set the blend coordinates before this, then the  */
    /* cvt table will still be what we read from the `cvt ' table and  */
    /* we don't need to reload it.  We may need to change it though... */
  }
  else
  {
    FT_Bool    have_diff = 0;
    FT_UInt    j;
    FT_Fixed*  c;
    FT_Fixed*  n;

    manageCvt = mcvt_retain;

    for ( i = 0; i < num_coords; i++ )
    {
      if ( blend->normalizedcoords[i] != coords[i] )
      {
        manageCvt = mcvt_load;
        have_diff = 1;
        break;
      }
    }

    if ( FT_IS_NAMED_INSTANCE( FT_FACE( face ) ) )
    {
      FT_UInt  idx = (FT_UInt)face->root.face_index >> 16;

      c = blend->normalizedcoords + i;
      n = blend->normalized_stylecoords + idx * mmvar->num_axis + i;
      for ( j = i; j < mmvar->num_axis; j++, n++, c++ )
        if ( *c != *n )
          have_diff = 1;
    }
    else
    {
      c = blend->normalizedcoords + i;
      for ( j = i; j < mmvar->num_axis; j++, c++ )
        if ( *c != 0 )
          have_diff = 1;
    }

    /* return value -1 indicates `no change' */
    if ( !have_diff )
      return -1;

    for ( ; i < mmvar->num_axis; i++ )
    {
      if ( blend->normalizedcoords[i] != 0 )
      {
        manageCvt = mcvt_load;
        break;
      }
    }

    /* If we don't change the blend coords then we don't need to do  */
    /* anything to the cvt table.  It will be correct.  Otherwise we */
    /* no longer have the original cvt (it was modified when we set  */
    /* the blend last time), so we must reload and then modify it.   */
  }

  blend->num_axis = mmvar->num_axis;
  FT_MEM_COPY( blend->normalizedcoords,
               coords,
               num_coords * sizeof ( FT_Fixed ) );

  if ( set_design_coords )
    sub_0000000140A09DF0( face,
                      all_design_coords ? blend->num_axis : num_coords,
                      blend->normalizedcoords,
                      blend->coords );

  face->doblend = TRUE;

  if ( face->cvt )
  {
    switch ( manageCvt )
    {
    case mcvt_load:
      /* The cvt table has been loaded already; every time we change the */
      /* blend we may need to reload and remodify the cvt table.         */
      FT_FREE( face->cvt );
      face->cvt = NULL;

      error = sub_0000000140A14380( face, face->root.stream );
      break;

    case mcvt_modify:
      /* The original cvt table is in memory.  All we need to do is */
      /* apply the `cvar' table (if any).                           */
      error = sub_0000000140A0B200( face, face->root.stream );
      break;

    case mcvt_retain:
      /* The cvt table is correct for this set of coordinates. */
      break;
    }
  }

  /* enforce recomputation of the PostScript name; */
  FT_FREE( face->postscript_name );
  face->postscript_name = NULL;

Exit:
  return error;
}
