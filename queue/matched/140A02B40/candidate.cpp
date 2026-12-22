// ps_dimension_add_counter from the published source of FreeType 2.9.1 (src/pshinter/pshrec.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
#define FT_TYPEOF( type )
#define FT_PAD_FLOOR( x, n )  ( (x) & ~FT_TYPEOF( x )( (n) - 1 ) )
#define FT_PAD_CEIL( x, n )   FT_PAD_FLOOR( (x) + (n) - 1, n )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define FT_MEM_RENEW_ARRAY( ptr, cursz, newsz )                     \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 (FT_Long)(cursz),  \
                                                 (FT_Long)(newsz),  \
                                                 (ptr),             \
                                                 &error ) )
#define FT_RENEW_ARRAY( ptr, curcnt, newcnt )                           \
          FT_MEM_SET_ERROR( FT_MEM_RENEW_ARRAY( ptr, curcnt, newcnt ) )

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
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct PS_MaskRec_
{
  FT_UInt num_bits;             /* 0x000 */
  FT_UInt max_bits;             /* 0x004 */
  FT_Byte* bytes;               /* 0x008 */
  FT_UInt end_point;            /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
} PS_MaskRec, *PS_Mask;
typedef struct PS_Mask_TableRec_
{
  FT_UInt num_masks; /* 0x000 */
  FT_UInt max_masks; /* 0x004 */
  PS_Mask masks;     /* 0x008 */
} PS_Mask_TableRec, *PS_Mask_Table;
typedef struct PS_DimensionRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  PS_Mask_TableRec masks;        /* 0x010 */
  PS_Mask_TableRec counters;     /* 0x020 */
} PS_DimensionRec, *PS_Dimension;

static FT_Int ps_mask_test_bit(PS_Mask mask, FT_Int idx)
{
  if ( (FT_UInt)idx >= mask->num_bits )
    return 0;

  return mask->bytes[idx >> 3] & ( 0x80 >> ( idx & 7 ) );
}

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

static FT_Error ps_mask_table_ensure(PS_Mask_Table table, FT_UInt count, FT_Memory memory)
{
  FT_UInt   old_max = table->max_masks;
  FT_UInt   new_max = count;
  FT_Error  error   = FT_Err_Ok;

  if ( new_max > old_max )
  {
    new_max = FT_PAD_CEIL( new_max, 8 );
    if ( !FT_RENEW_ARRAY( table->masks, old_max, new_max ) )
      table->max_masks = new_max;
  }
  return error;
}

// ps_mask_table_alloc
// 0x0000000140A025D0
static __declspec(noinline) FT_Error sub_0000000140A025D0(PS_Mask_Table table, FT_Memory memory, PS_Mask *amask)
{
  FT_UInt   count;
  FT_Error  error = FT_Err_Ok;
  PS_Mask   mask  = NULL;

  count = table->num_masks;
  count++;

  if ( count > table->max_masks )
  {
    error = ps_mask_table_ensure( table, count, memory );
    if ( error )
      goto Exit;
  }

  mask             = table->masks + count - 1;
  mask->num_bits   = 0;
  mask->end_point  = 0;
  table->num_masks = count;

Exit:
  *amask = mask;
  return error;
}

// ps_mask_ensure
// 0x0000000140A02460
static __declspec(noinline) FT_Error sub_0000000140A02460(PS_Mask mask, FT_UInt count, FT_Memory memory)
{
  FT_UInt   old_max = ( mask->max_bits + 7 ) >> 3;
  FT_UInt   new_max = ( count          + 7 ) >> 3;
  FT_Error  error   = FT_Err_Ok;

  if ( new_max > old_max )
  {
    new_max = FT_PAD_CEIL( new_max, 8 );
    if ( !FT_RENEW_ARRAY( mask->bytes, old_max, new_max ) )
      mask->max_bits = new_max * 8;
  }
  return error;
}

static FT_Error ps_mask_set_bit(PS_Mask mask, FT_UInt idx, FT_Memory memory)
{
  FT_Error  error = FT_Err_Ok;
  FT_Byte*  p;

  if ( idx >= mask->num_bits )
  {
    error = sub_0000000140A02460( mask, idx + 1, memory );
    if ( error )
      goto Exit;

    mask->num_bits = idx + 1;
  }

  p    = mask->bytes + ( idx >> 3 );
  p[0] = (FT_Byte)( p[0] | ( 0x80 >> ( idx & 7 ) ) );

Exit:
  return error;
}

// 0x0000000140A02B40
FT_Error sub_0000000140A02B40(PS_Dimension dim, FT_Int hint1, FT_Int hint2, FT_Int hint3, FT_Memory memory)
{
  FT_Error  error   = FT_Err_Ok;
  FT_UInt   count   = dim->counters.num_masks;
  PS_Mask   counter = dim->counters.masks;

  /* try to find an existing counter mask that already uses */
  /* one of these stems here                                */
  for ( ; count > 0; count--, counter++ )
  {
    if ( ps_mask_test_bit( counter, hint1 ) ||
         ps_mask_test_bit( counter, hint2 ) ||
         ps_mask_test_bit( counter, hint3 ) )
      break;
  }

  /* create a new counter when needed */
  if ( count == 0 )
  {
    error = sub_0000000140A025D0( &dim->counters, memory, &counter );
    if ( error )
      goto Exit;
  }

  /* now, set the bits for our hints in the counter mask */
  if ( hint1 >= 0 )
  {
    error = ps_mask_set_bit( counter, (FT_UInt)hint1, memory );
    if ( error )
      goto Exit;
  }

  if ( hint2 >= 0 )
  {
    error = ps_mask_set_bit( counter, (FT_UInt)hint2, memory );
    if ( error )
      goto Exit;
  }

  if ( hint3 >= 0 )
  {
    error = ps_mask_set_bit( counter, (FT_UInt)hint3, memory );
    if ( error )
      goto Exit;
  }

Exit:
  return error;
}
