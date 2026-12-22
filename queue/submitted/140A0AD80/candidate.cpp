// TT_Set_Var_Design from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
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
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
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
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x8C]; /* 0x00C */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef struct FT_Var_Axis_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_Fixed def;                  /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
} FT_Var_Axis;
typedef struct FT_Var_Named_Style_
{
  FT_Fixed* coords;             /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
} FT_Var_Named_Style;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;               /* 0x000 */
  unsigned char  unk0x004[0xC];   /* 0x004 */
  FT_Var_Axis* axis;              /* 0x010 */
  FT_Var_Named_Style* namedstyle; /* 0x018 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2F8]; /* 0x0D8 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Fixed* coords;              /* 0x008 */
  FT_Fixed* normalizedcoords;    /* 0x010 */
  FT_MM_Var* mmvar;              /* 0x018 */
  unsigned char  unk0x020[0x10]; /* 0x020 */
  FT_Bool avar_loaded;           /* 0x030 */
  unsigned char  unk0x031[0x5F]; /* 0x031 */
} GX_BlendRec;

// ft_var_load_avar
void sub_0000000140A07560(TT_Face face);   // 0x0000000140A07560
// ft_var_to_normalized
void sub_0000000140A09BB0(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Fixed* normalized);   // 0x0000000140A09BB0
// TT_Get_MM_Var
FT_Error sub_0000000140A09FA0(TT_Face face, FT_MM_Var* *master);   // 0x0000000140A09FA0
// tt_set_mm_blend
FT_Error sub_0000000140A0A850(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Bool set_design_coords);   // 0x0000000140A0A850
// iblis: differs FreeType prototype; this unit spells the record types its own way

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

// 0x0000000140A0AD80
FT_Error sub_0000000140A0AD80(TT_Face face, FT_UInt num_coords, FT_Fixed* coords)
{
  FT_Error    error  = FT_Err_Ok;
  GX_Blend    blend;
  FT_MM_Var*  mmvar;
  FT_UInt     i;
  FT_Memory   memory = face->root.memory;

  FT_Fixed*  c;
  FT_Fixed*  n;
  FT_Fixed*  normalized = NULL;

  FT_Bool  have_diff = 0;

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

  if ( !blend->coords )
  {
    if ( FT_NEW_ARRAY( blend->coords, mmvar->num_axis ) )
      goto Exit;
  }

  c = blend->coords;
  n = coords;
  for ( i = 0; i < num_coords; i++, n++, c++ )
  {
    if ( *c != *n )
    {
      *c        = *n;
      have_diff = 1;
    }
  }

  if ( FT_IS_NAMED_INSTANCE( FT_FACE( face ) ) )
  {
    FT_UInt              instance_index;
    FT_Var_Named_Style*  named_style;

    instance_index = (FT_UInt)face->root.face_index >> 16;
    named_style    = mmvar->namedstyle + instance_index - 1;

    n = named_style->coords + num_coords;
    for ( ; i < mmvar->num_axis; i++, n++, c++ )
    {
      if ( *c != *n )
      {
        *c        = *n;
        have_diff = 1;
      }
    }
  }
  else
  {
    FT_Var_Axis*  a;

    a = mmvar->axis + num_coords;
    for ( ; i < mmvar->num_axis; i++, a++, c++ )
    {
      if ( *c != a->def )
      {
        *c        = a->def;
        have_diff = 1;
      }
    }
  }

  /* return value -1 indicates `no change';                      */
  /* we can exit early if `normalizedcoords' is already computed */
  if ( blend->normalizedcoords && !have_diff )
    return -1;

  if ( FT_NEW_ARRAY( normalized, mmvar->num_axis ) )
    goto Exit;

  if ( !face->blend->avar_loaded )
    sub_0000000140A07560( face );

  sub_0000000140A09BB0( face, num_coords, blend->coords, normalized );

  error = sub_0000000140A0A850( face, mmvar->num_axis, normalized, 0 );
  if ( error )
    goto Exit;

  if ( num_coords )
    face->root.face_flags |= FT_FACE_FLAG_VARIATION;
  else
    face->root.face_flags &= ~FT_FACE_FLAG_VARIATION;

Exit:
  FT_FREE( normalized );
  return error;
}
