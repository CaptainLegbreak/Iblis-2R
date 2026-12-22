// tt_cmap14_variant_chars from the published source of FreeType 2.9.1 (src/sfnt/ttcmap.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define TT_PEEK_ULONG   FT_PEEK_ULONG
#define FT_PEEK_UOFF3( p )  FT_UINT32( FT_BYTE_U32( p, 0, 16 ) | \
                                       FT_BYTE_U32( p, 1,  8 ) | \
                                       FT_BYTE_U32( p, 2,  0 ) )
#define FT_NEXT_UOFF3( buffer )                                           \
          ( (unsigned long)( buffer += 3, FT_PEEK_UOFF3( buffer - 3 ) ) )
#define TT_NEXT_UINT24  FT_NEXT_UOFF3
#define NULL  0
#define FT_NEXT_ULONG( buffer )                                           \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )
#define TT_NEXT_ULONG   FT_NEXT_ULONG
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_RENEW_ARRAY( ptr, cursz, newsz )                     \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 (FT_Long)(cursz),  \
                                                 (FT_Long)(newsz),  \
                                                 (ptr),             \
                                                 &error ) )
#define FT_QRENEW_ARRAY( ptr, curcnt, newcnt )                          \
          FT_MEM_SET_ERROR( FT_MEM_RENEW_ARRAY( ptr, curcnt, newcnt ) )
#define FT_NEXT_BYTE( buffer )         \
          ( (unsigned char)*buffer++ )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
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
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct TT_CMapRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_Byte* data;                 /* 0x018 */
  unsigned char  unk0x020[0x8];  /* 0x020 */
} TT_CMapRec, *TT_CMap;
typedef struct TT_CMap14Rec_
{
  unsigned char  unk0x000[0x2C]; /* 0x000 */
  FT_UInt32 max_results;         /* 0x02C */
  FT_UInt32* results;            /* 0x030 */
  FT_Memory memory;              /* 0x038 */
} TT_CMap14Rec, *TT_CMap14;

// memset
void* memset(void*, int, size_t);   // 0x0000000141571240

// tt_cmap14_find_variant
// 0x00000001409EB670
static __declspec(noinline) FT_Byte* sub_00000001409EB670(FT_Byte *base, FT_UInt32 variantCode)
{
  FT_UInt32  numVar = TT_PEEK_ULONG( base );
  FT_UInt32  max, min;

  min = 0;
  max = numVar;

  base += 4;

  /* binary search */
  while ( min < max )
  {
    FT_UInt32  mid    = ( min + max ) >> 1;
    FT_Byte*   p      = base + 11 * mid;
    FT_ULong   varSel = TT_NEXT_UINT24( p );

    if ( variantCode < varSel )
      max = mid;
    else if ( variantCode > varSel )
      min = mid + 1;
    else
      return p;
  }

  return NULL;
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

// tt_cmap14_ensure
// 0x00000001409EB0C0
static __declspec(noinline) FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory)
{
  FT_UInt32  old_max = cmap->max_results;
  FT_Error   error   = FT_Err_Ok;

  if ( num_results > cmap->max_results )
  {
     cmap->memory = memory;

     if ( FT_QRENEW_ARRAY( cmap->results, old_max, num_results ) )
       return error;

     cmap->max_results = num_results;
  }

  return error;
}

// tt_cmap14_get_nondef_chars
// 0x00000001409EBB70
static __declspec(noinline) FT_UInt32* sub_00000001409EBB70(TT_CMap cmap, FT_Byte *p, FT_Memory memory)
{
  TT_CMap14   cmap14 = (TT_CMap14) cmap;
  FT_UInt32   numMappings;
  FT_UInt     i;
  FT_UInt32  *ret;

  numMappings = (FT_UInt32)TT_NEXT_ULONG( p );

  if ( sub_00000001409EB0C0( cmap14, ( numMappings + 1 ), memory ) )
    return NULL;

  ret = cmap14->results;
  for ( i = 0; i < numMappings; i++ )
  {
    ret[i] = (FT_UInt32)TT_NEXT_UINT24( p );
    p += 2;
  }
  ret[i] = 0;

  return ret;
}

static __forceinline FT_UInt tt_cmap14_def_char_count(FT_Byte *p)
{
  FT_UInt32  numRanges = (FT_UInt32)TT_NEXT_ULONG( p );
  FT_UInt    tot       = 0;

  p += 3;  /* point to the first `cnt' field */
  for ( ; numRanges > 0; numRanges-- )
  {
    tot += 1 + p[0];
    p   += 4;
  }

  return tot;
}

// tt_cmap14_get_def_chars
// 0x00000001409EBA90
static __declspec(noinline) FT_UInt32* sub_00000001409EBA90(TT_CMap cmap, FT_Byte* p, FT_Memory memory)
{
  TT_CMap14   cmap14 = (TT_CMap14) cmap;
  FT_UInt32   numRanges;
  FT_UInt     cnt;
  FT_UInt32*  q;

  cnt       = tt_cmap14_def_char_count( p );
  numRanges = (FT_UInt32)TT_NEXT_ULONG( p );

  if ( sub_00000001409EB0C0( cmap14, ( cnt + 1 ), memory ) )
    return NULL;

  for ( q = cmap14->results; numRanges > 0; numRanges-- )
  {
    FT_UInt32  uni = (FT_UInt32)TT_NEXT_UINT24( p );

    cnt = FT_NEXT_BYTE( p ) + 1;
    do
    {
      q[0]  = uni;
      uni  += 1;
      q    += 1;

    } while ( --cnt != 0 );
  }
  q[0] = 0;

  return cmap14->results;
}

// 0x00000001409EBC30
FT_UInt32 * sub_00000001409EBC30(TT_CMap cmap, FT_Memory memory, FT_UInt32 variantSelector)
{
  FT_Byte    *p  = sub_00000001409EB670( cmap->data + 6,
                                           variantSelector );
  FT_Int      i;
  FT_ULong    defOff;
  FT_ULong    nondefOff;

  if ( !p )
    return NULL;

  defOff    = TT_NEXT_ULONG( p );
  nondefOff = TT_NEXT_ULONG( p );

  if ( defOff == 0 && nondefOff == 0 )
    return NULL;

  if ( defOff == 0 )
    return sub_00000001409EBB70( cmap, cmap->data + nondefOff,
                                       memory );
  else if ( nondefOff == 0 )
    return sub_00000001409EBA90( cmap, cmap->data + defOff,
                                    memory );
  else
  {
    /* Both a default and a non-default glyph set?  That's probably not */
    /* good font design, but the spec allows for it...                  */
    TT_CMap14  cmap14 = (TT_CMap14) cmap;
    FT_UInt32  numRanges;
    FT_UInt32  numMappings;
    FT_UInt32  duni;
    FT_UInt32  dcnt;
    FT_UInt32  nuni;
    FT_Byte*   dp;
    FT_UInt    di, ni, k;

    FT_UInt32  *ret;

    p  = cmap->data + nondefOff;
    dp = cmap->data + defOff;

    numMappings = (FT_UInt32)TT_NEXT_ULONG( p );
    dcnt        = tt_cmap14_def_char_count( dp );
    numRanges   = (FT_UInt32)TT_NEXT_ULONG( dp );

    if ( numMappings == 0 )
      return sub_00000001409EBA90( cmap, cmap->data + defOff,
                                      memory );
    if ( dcnt == 0 )
      return sub_00000001409EBB70( cmap, cmap->data + nondefOff,
                                         memory );

    if ( sub_00000001409EB0C0( cmap14, ( dcnt + numMappings + 1 ), memory ) )
      return NULL;

    ret  = cmap14->results;
    duni = (FT_UInt32)TT_NEXT_UINT24( dp );
    dcnt = FT_NEXT_BYTE( dp );
    di   = 1;
    nuni = (FT_UInt32)TT_NEXT_UINT24( p );
    p   += 2;
    ni   = 1;
    i    = 0;

    for (;;)
    {
      if ( nuni > duni + dcnt )
      {
        for ( k = 0; k <= dcnt; k++ )
          ret[i++] = duni + k;

        di++;

        if ( di > numRanges )
          break;

        duni = (FT_UInt32)TT_NEXT_UINT24( dp );
        dcnt = FT_NEXT_BYTE( dp );
      }
      else
      {
        if ( nuni < duni )
          ret[i++] = nuni;
        /* If it is within the default range then ignore it -- */
        /* that should not have happened                       */
        ni++;
        if ( ni > numMappings )
          break;

        nuni = (FT_UInt32)TT_NEXT_UINT24( p );
        p += 2;
      }
    }

    if ( ni <= numMappings )
    {
      /* If we get here then we have run out of all default ranges.   */
      /* We have read one non-default mapping which we haven't stored */
      /* and there may be others that need to be read.                */
      ret[i++] = nuni;
      while ( ni < numMappings )
      {
        ret[i++] = (FT_UInt32)TT_NEXT_UINT24( p );
        p += 2;
        ni++;
      }
    }
    else if ( di <= numRanges )
    {
      /* If we get here then we have run out of all non-default     */
      /* mappings.  We have read one default range which we haven't */
      /* stored and there may be others that need to be read.       */
      for ( k = 0; k <= dcnt; k++ )
        ret[i++] = duni + k;

      while ( di < numRanges )
      {
        duni = (FT_UInt32)TT_NEXT_UINT24( dp );
        dcnt = FT_NEXT_BYTE( dp );

        for ( k = 0; k <= dcnt; k++ )
          ret[i++] = duni + k;
        di++;
      }
    }

    ret[i] = 0;

    return ret;
  }
}
