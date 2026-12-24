// psh_hint_table_init from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_DEBUG_INNER( exp )       (exp)
#define FT_FRAME_ENTER( size )                                           \
          FT_SET_ERROR(                                                  \
            FT_DEBUG_INNER( sub_00000001409D96F0( stream,                \
                                                  (FT_ULong)(size) ) ) )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_UOFF3( p )  FT_UINT32( FT_BYTE_U32( p, 0, 16 ) | \
                                       FT_BYTE_U32( p, 1,  8 ) | \
                                       FT_BYTE_U32( p, 2,  0 ) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FRAME_EXIT()                                   \
          FT_DEBUG_INNER( FT_Stream_ExitFrame( stream ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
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
typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef signed int FT_Int;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;

// The hinter's records (pshalgo.h, pshrec.h), spelled for 0x1409FF880 as that unit spells them
typedef struct Range_1409FF880
{
  int nStart;                             /* 0x00 org_pos */
  int nLength;                            /* 0x04 org_len */
  int unk0x08;                            /* 0x08 cur_pos */
  int unk0x0C;                            /* 0x0C cur_len */
  unsigned int nFlags;                    /* 0x10 flags */
  Range_1409FF880* pOverlap;              /* 0x18 parent */
  char unk0x20[8];                        /* 0x20 order */
} PSH_HintRec, *PSH_Hint;

typedef struct PSH_ZoneRec_
{
  FT_Long scale;                          /* 0x00 (FT_Fixed) */
  FT_Long delta;                          /* 0x04 (FT_Fixed) */
  FT_Long min;                            /* 0x08 (FT_Pos) */
  FT_Long max;                            /* 0x0C (FT_Pos) */
} PSH_ZoneRec, *PSH_Zone;

typedef struct PS_HintRec_
{
  FT_Int pos;                             /* 0x00 */
  FT_Int len;                             /* 0x04 */
  FT_UInt flags;                          /* 0x08 */
} PS_HintRec, *PS_Hint;

typedef struct PS_Hint_TableRec_
{
  FT_UInt num_hints;                      /* 0x00 */
  FT_UInt max_hints;                      /* 0x04 */
  PS_Hint hints;                          /* 0x08 */
} PS_Hint_TableRec, *PS_Hint_Table;

typedef struct PS_MaskRec_
{
  FT_UInt num_bits;                       /* 0x00 */
  FT_UInt max_bits;                       /* 0x04 */
  FT_Byte* bytes;                         /* 0x08 */
  FT_UInt end_point;                      /* 0x10 */
} PS_MaskRec, *PS_Mask;

typedef struct PS_Mask_TableRec_
{
  FT_UInt num_masks;                      /* 0x00 */
  FT_UInt max_masks;                      /* 0x04 */
  PS_Mask masks;                          /* 0x08 */
} PS_Mask_TableRec, *PS_Mask_Table;

typedef struct Set_1409FF880
{
  FT_UInt max_hints;                      /* 0x00 */
  FT_UInt num_hints;                      /* 0x04 */
  PSH_Hint hints;                         /* 0x08 */
  PSH_Hint* sort;                         /* 0x10 */
  PSH_Hint* sort_global;                  /* 0x18 */
  FT_UInt num_zones;                      /* 0x20 */
  PSH_Zone zones;                         /* 0x28 */
  PSH_Zone zone;                          /* 0x30 */
  PS_Mask_Table hint_masks;               /* 0x38 */
  PS_Mask_Table counter_masks;            /* 0x40 */
} PSH_Hint_TableRec, *PSH_Hint_Table;

#define FT_UNUSED( arg )  ( (arg) = (arg) )
// psh_hint_table_record
void sub_00000001409FF880(Set_1409FF880* pSet, unsigned int nIndex);   // 0x00000001409FF880
#define psh_hint_table_record sub_00000001409FF880
// memset
void* memset(void*, int, size_t);   // 0x0000000141571240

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

  /* set a given hint's activity, as given by a mask */
static void
psh_hint_table_record_mask( PSH_Hint_Table  table,
                            PS_Mask         hint_mask )
{
  FT_Int    mask = 0, val = 0;
  FT_Byte*  cursor = hint_mask->bytes;
  FT_UInt   idx, limit;


  limit = hint_mask->num_bits;

  for ( idx = 0; idx < limit; idx++ )
  {
    if ( mask == 0 )
    {
      val  = *cursor++;
      mask = 0x80;
    }

    if ( val & mask )
      psh_hint_table_record( table, idx );

    mask >>= 1;
  }
}

// 0x00000001409FF920
FT_Error sub_00000001409FF920(PSH_Hint_Table table, PS_Hint_Table hints, PS_Mask_Table hint_masks, PS_Mask_Table counter_masks, FT_Memory memory)
{
  FT_UInt   count;
  FT_Error  error;

  FT_UNUSED( counter_masks );


  count = hints->num_hints;

  /* allocate our tables */
  if ( FT_NEW_ARRAY( table->sort,  2 * count     ) ||
       FT_NEW_ARRAY( table->hints,     count     ) ||
       FT_NEW_ARRAY( table->zones, 2 * count + 1 ) )
    goto Exit;

  table->max_hints   = count;
  table->sort_global = table->sort + count;
  table->num_hints   = 0;
  table->num_zones   = 0;
  table->zone        = NULL;

  /* initialize the `table->hints' array */
  {
    PSH_Hint  write = table->hints;
    PS_Hint   read  = hints->hints;


    for ( ; count > 0; count--, write++, read++ )
    {
      write->nStart  = read->pos;
      write->nLength = read->len;
      write->nFlags  = read->flags;
    }
  }

  /* we now need to determine the initial `parent' stems; first  */
  /* activate the hints that are given by the initial hint masks */
  if ( hint_masks )
  {
    PS_Mask  mask = hint_masks->masks;


    count             = hint_masks->num_masks;
    table->hint_masks = hint_masks;

    for ( ; count > 0; count--, mask++ )
      psh_hint_table_record_mask( table, mask );
  }

  /* finally, do a linear parse in case some hints were left alone */
  if ( table->num_hints != table->max_hints )
  {
    FT_UInt  idx;


    count = table->max_hints;
    for ( idx = 0; idx < count; idx++ )
      psh_hint_table_record( table, idx );
  }

Exit:
  return error;
}
