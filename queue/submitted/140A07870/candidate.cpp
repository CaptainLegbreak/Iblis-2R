// ft_var_load_item_variation_store from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftstream.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_STREAM( x )   FT_FACE( x )->stream
#define NULL  0
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_READ_MACRO( func, type, var )        \
          ( var = (type)func( stream, &error ), \
            error != FT_Err_Ok )
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_READ_USHORT( var )     FT_READ_MACRO( FT_Stream_ReadUShort, FT_UShort, var )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE2( varformat )  FT_TRACE( 2, varformat )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_NEXT_ULONG( buffer )                                           \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )
#define FT_READ_ULONG( var )      FT_READ_MACRO( FT_Stream_ReadULong, FT_ULong, var )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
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
#define FT_READ_SHORT( var )      FT_READ_MACRO( FT_Stream_ReadUShort, FT_Short, var )
#define FT_fdot14ToFixed( x )                \
        ( (FT_Fixed)( (FT_ULong)(x) << 2 ) )
#define FT_READ_CHAR( var )       FT_READ_MACRO( FT_Stream_ReadChar, FT_Char, var )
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
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Invalid_Table = 8,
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
typedef struct FT_StreamRec_* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );
typedef struct FT_StreamRec_
{
  unsigned char* base;           /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Stream_IoFunc read;         /* 0x020 */
  unsigned char  unk0x028[0x8];  /* 0x028 */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_SizeRec_  FT_SizeRec;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x1C]; /* 0x004 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x3D0]; /* 0x000 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_ItemVarDataRec_
{
  FT_UInt itemCount;      /* 0x000 */
  FT_UInt regionIdxCount; /* 0x004 */
  FT_UInt* regionIndices; /* 0x008 */
  FT_Short* deltaSet;     /* 0x010 */
} GX_ItemVarDataRec, *GX_ItemVarData;
typedef struct GX_AxisCoordsRec_
{
  FT_Fixed startCoord; /* 0x000 */
  FT_Fixed peakCoord;  /* 0x004 */
  FT_Fixed endCoord;   /* 0x008 */
} GX_AxisCoordsRec, *GX_AxisCoords;
typedef struct GX_VarRegionRec_
{
  GX_AxisCoords axisList; /* 0x000 */
} GX_VarRegionRec, *GX_VarRegion;
typedef struct GX_ItemVarStoreRec_
{
  FT_UInt dataCount;            /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  GX_ItemVarData varData;       /* 0x008 */
  FT_UShort axisCount;          /* 0x010 */
  unsigned char  unk0x012[0x2]; /* 0x012 */
  FT_UInt regionCount;          /* 0x014 */
  GX_VarRegion varRegionList;   /* 0x018 */
} GX_ItemVarStoreRec, *GX_ItemVarStore;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x14]; /* 0x004 */
  FT_MM_Var* mmvar;              /* 0x018 */
  unsigned char  unk0x020[0x70]; /* 0x020 */
} GX_BlendRec;

// memset
void* memset(void*, int, size_t);   // 0x0000000141571240

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
  FT_Error  error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {
      FT_ERROR(( "FT_Stream_Seek:"
                 " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
                 pos, stream->size ));

      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  /* note that seeking to the first position after the file is valid */
  else if ( pos > stream->size )
  {
    FT_ERROR(( "FT_Stream_Seek:"
               " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
               pos, stream->size ));

    error = FT_Err_Invalid_Stream_Operation;
  }

  if ( !error )
    stream->pos = pos;

  return error;
}

static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
{
  FT_Byte    reads[2];
  FT_Byte*   p      = 0;
  FT_UShort  result = 0;

  FT_ASSERT( stream );

  *error = FT_Err_Ok;

  if ( stream->pos + 1 < stream->size )
  {
    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, reads, 2L ) != 2L )
        goto Fail;

      p = reads;
    }
    else
      p = stream->base + stream->pos;

    if ( p )
      result = FT_NEXT_USHORT( p );
  }
  else
    goto Fail;

  stream->pos += 2;

  return result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;
  FT_ERROR(( "FT_Stream_ReadUShort:"
             " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
             stream->pos, stream->size ));

  return 0;
}

static __forceinline FT_ULong FT_Stream_ReadULong(FT_Stream stream, FT_Error* error)
{
  FT_Byte   reads[4];
  FT_Byte*  p      = 0;
  FT_ULong  result = 0;

  FT_ASSERT( stream );

  *error = FT_Err_Ok;

  if ( stream->pos + 3 < stream->size )
  {
    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, reads, 4L ) != 4L )
        goto Fail;

      p = reads;
    }
    else
      p = stream->base + stream->pos;

    if ( p )
      result = FT_NEXT_ULONG( p );
  }
  else
    goto Fail;

  stream->pos += 4;

  return result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;
  FT_ERROR(( "FT_Stream_ReadULong:"
             " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
             stream->pos, stream->size ));

  return 0;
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

static __forceinline FT_Char FT_Stream_ReadChar(FT_Stream stream, FT_Error* error)
{
  FT_Byte  result = 0;

  FT_ASSERT( stream );

  *error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, stream->pos, &result, 1L ) != 1L )
      goto Fail;
  }
  else
  {
    if ( stream->pos < stream->size )
      result = stream->base[stream->pos];
    else
      goto Fail;
  }
  stream->pos++;

  return (FT_Char)result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;
  FT_ERROR(( "FT_Stream_ReadChar:"
             " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
             stream->pos, stream->size ));

  return 0;
}

// 0x0000000140A07870
FT_Error sub_0000000140A07870(TT_Face face, FT_ULong offset, GX_ItemVarStore itemStore)
{
  FT_Stream  stream = FT_FACE_STREAM( face );
  FT_Memory  memory = stream->memory;

  FT_Error   error;
  FT_UShort  format;
  FT_ULong   region_offset;
  FT_UInt    i, j, k;
  FT_UInt    shortDeltaCount;

  GX_Blend        blend = face->blend;
  GX_ItemVarData  varData;

  FT_ULong*  dataOffsetArray = NULL;

  if ( FT_STREAM_SEEK( offset ) ||
       FT_READ_USHORT( format ) )
    goto Exit;

  if ( format != 1 )
  {
    FT_TRACE2(( "sub_0000000140A07870: bad store format %d\n",
                format ));
    error = FT_Err_Invalid_Table;
    goto Exit;
  }

  /* read top level fields */
  if ( FT_READ_ULONG( region_offset )         ||
       FT_READ_USHORT( itemStore->dataCount ) )
    goto Exit;

  /* we need at least one entry in `itemStore->varData' */
  if ( !itemStore->dataCount )
  {
    FT_TRACE2(( "sub_0000000140A07870: missing varData\n" ));
    error = FT_Err_Invalid_Table;
    goto Exit;
  }

  /* make temporary copy of item variation data offsets; */
  /* we will parse region list first, then come back     */
  if ( FT_NEW_ARRAY( dataOffsetArray, itemStore->dataCount ) )
    goto Exit;

  for ( i = 0; i < itemStore->dataCount; i++ )
  {
    if ( FT_READ_ULONG( dataOffsetArray[i] ) )
      goto Exit;
  }

  /* parse array of region records (region list) */
  if ( FT_STREAM_SEEK( offset + region_offset ) )
    goto Exit;

  if ( FT_READ_USHORT( itemStore->axisCount )   ||
       FT_READ_USHORT( itemStore->regionCount ) )
    goto Exit;

  if ( itemStore->axisCount != (FT_Long)blend->mmvar->num_axis )
  {
    FT_TRACE2(( "sub_0000000140A07870:"
                " number of axes in item variation store\n"
                "                                 "
                " and `fvar' table are different\n" ));
    error = FT_Err_Invalid_Table;
    goto Exit;
  }

  if ( FT_NEW_ARRAY( itemStore->varRegionList, itemStore->regionCount ) )
    goto Exit;

  for ( i = 0; i < itemStore->regionCount; i++ )
  {
    GX_AxisCoords  axisCoords;

    if ( FT_NEW_ARRAY( itemStore->varRegionList[i].axisList,
                       itemStore->axisCount ) )
      goto Exit;

    axisCoords = itemStore->varRegionList[i].axisList;

    for ( j = 0; j < itemStore->axisCount; j++ )
    {
      FT_Short  start, peak, end;

      if ( FT_READ_SHORT( start ) ||
           FT_READ_SHORT( peak )  ||
           FT_READ_SHORT( end )   )
        goto Exit;

      axisCoords[j].startCoord = FT_fdot14ToFixed( start );
      axisCoords[j].peakCoord  = FT_fdot14ToFixed( peak );
      axisCoords[j].endCoord   = FT_fdot14ToFixed( end );
    }
  }

  /* end of region list parse */

  /* use dataOffsetArray now to parse varData items */
  if ( FT_NEW_ARRAY( itemStore->varData, itemStore->dataCount ) )
    goto Exit;

  for ( i = 0; i < itemStore->dataCount; i++ )
  {
    varData = &itemStore->varData[i];

    if ( FT_STREAM_SEEK( offset + dataOffsetArray[i] ) )
      goto Exit;

    if ( FT_READ_USHORT( varData->itemCount )      ||
         FT_READ_USHORT( shortDeltaCount )         ||
         FT_READ_USHORT( varData->regionIdxCount ) )
      goto Exit;

    /* check some data consistency */
    if ( shortDeltaCount > varData->regionIdxCount )
    {
      FT_TRACE2(( "bad short count %d or region count %d\n",
                  shortDeltaCount,
                  varData->regionIdxCount ));
      error = FT_Err_Invalid_Table;
      goto Exit;
    }

    if ( varData->regionIdxCount > itemStore->regionCount )
    {
      FT_TRACE2(( "inconsistent regionCount %d in varData[%d]\n",
                  varData->regionIdxCount,
                  i ));
      error = FT_Err_Invalid_Table;
      goto Exit;
    }

    /* parse region indices */
    if ( FT_NEW_ARRAY( varData->regionIndices,
                       varData->regionIdxCount ) )
      goto Exit;

    for ( j = 0; j < varData->regionIdxCount; j++ )
    {
      if ( FT_READ_USHORT( varData->regionIndices[j] ) )
        goto Exit;

      if ( varData->regionIndices[j] >= itemStore->regionCount )
      {
        FT_TRACE2(( "bad region index %d\n",
                    varData->regionIndices[j] ));
        error = FT_Err_Invalid_Table;
        goto Exit;
      }
    }

    /* Parse delta set.                                                */
    /*                                                                 */
    /* On input, deltas are (shortDeltaCount + regionIdxCount) bytes   */
    /* each; on output, deltas are expanded to `regionIdxCount' shorts */
    /* each.                                                           */
    if ( FT_NEW_ARRAY( varData->deltaSet,
                       varData->regionIdxCount * varData->itemCount ) )
      goto Exit;

    /* the delta set is stored as a 2-dimensional array of shorts; */
    /* sign-extend signed bytes to signed shorts                   */
    for ( j = 0; j < varData->itemCount * varData->regionIdxCount; )
    {
      for ( k = 0; k < shortDeltaCount; k++, j++ )
      {
        /* read the short deltas */
        FT_Short  delta;

        if ( FT_READ_SHORT( delta ) )
          goto Exit;

        varData->deltaSet[j] = delta;
      }

      for ( ; k < varData->regionIdxCount; k++, j++ )
      {
        /* read the (signed) byte deltas */
        FT_Char  delta;

        if ( FT_READ_CHAR( delta ) )
          goto Exit;

        varData->deltaSet[j] = delta;
      }
    }
  }

Exit:
  FT_FREE( dataOffsetArray );

  return error;
}
