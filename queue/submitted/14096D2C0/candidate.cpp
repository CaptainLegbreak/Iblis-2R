// iblis: lang:c
// src/cff/cff.c of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), preprocessed and cut to what the function needs.
#define _CRT_SECURE_NO_WARNINGS
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>

typedef signed short FT_Int16;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void*
  (*FT_Alloc_Func)( FT_Memory memory,
                    long size );
typedef void
  (*FT_Free_Func)( FT_Memory memory,
                   void* block );
typedef void*
  (*FT_Realloc_Func)( FT_Memory memory,
                      long cur_size,
                      long new_size,
                      void* block );
struct FT_MemoryRec_
  {
    void* user;
    FT_Alloc_Func alloc;
    FT_Free_Func free;
    FT_Realloc_Func realloc;
  };
typedef struct FT_StreamRec_* FT_Stream;
typedef union FT_StreamDesc_
  {
    long value;
    void* pointer;
  } FT_StreamDesc;
typedef unsigned long
  (*FT_Stream_IoFunc)( FT_Stream stream,
                       unsigned long offset,
                       unsigned char* buffer,
                       unsigned long count );
typedef void
  (*FT_Stream_CloseFunc)( FT_Stream stream );
typedef struct FT_StreamRec_
  {
    unsigned char* base;
    unsigned long size;
    unsigned long pos;
    FT_StreamDesc descriptor;
    FT_StreamDesc pathname;
    FT_Stream_IoFunc read;
    FT_Stream_CloseFunc close;
    FT_Memory memory;
    unsigned char* cursor;
    unsigned char* limit;
  } FT_StreamRec;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
enum {
  FT_Err_Ok = 0x00,
  FT_Err_Max };
typedef struct CFF_VarData_
  {
    FT_UInt regionIdxCount;
    FT_UInt* regionIndices;
  } CFF_VarData;
typedef struct CFF_AxisCoords_
  {
    FT_Fixed startCoord;
    FT_Fixed peakCoord;
    FT_Fixed endCoord;
  } CFF_AxisCoords;
typedef struct CFF_VarRegion_
  {
    CFF_AxisCoords* axisList;
  } CFF_VarRegion;
typedef struct CFF_VStoreRec_
  {
    FT_UInt dataCount;
    CFF_VarData* varData;
    FT_UShort axisCount;
    FT_UInt regionCount;
    CFF_VarRegion* varRegionList;
  } CFF_VStoreRec, *CFF_VStore;
enum {
  CFF_Err_Invalid_File_Format = 0x03 + 0,
  CFF_Err_Max };
void cff_vstore_done( CFF_VStoreRec* vstore, FT_Memory memory );   // 0x000000014096D1D0
// iblis: differs this is the library's own prototype

typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt32;
#undef FT_THROW
#undef FT_SET_ERROR
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
#undef FT_NEXT_USHORT
#define FT_NEXT_USHORT( p ) ( p += 2, (FT_UShort)( ( (FT_UInt)(p)[-2] << 8 ) | (p)[-1] ) )
#undef FT_NEXT_ULONG
#define FT_NEXT_ULONG( p ) ( p += 4, ( (FT_UInt32)(p)[-4] << 24 ) | ( (FT_UInt32)(p)[-3] << 16 ) | ( (FT_UInt32)(p)[-2] << 8 ) | (p)[-1] )

static __forceinline FT_Error
FT_Stream_Seek( FT_Stream  stream,
                FT_ULong   pos )
{
    FT_Error  error = FT_Err_Ok;

    if ( stream->read )
    {
      if ( stream->read( stream, pos, 0, 0 ) )
        error = FT_THROW( Invalid_Stream_Operation );
    }
    /* note that seeking to the first position after the file is valid */
    else if ( pos > stream->size )
      error = FT_THROW( Invalid_Stream_Operation );

    if ( !error )
      stream->pos = pos;

    return error;
}

static __forceinline FT_Error
FT_Stream_Skip( FT_Stream  stream,
                FT_Long    distance )
{
    if ( distance < 0 )
      return FT_THROW( Invalid_Stream_Operation );

    return FT_Stream_Seek( stream, stream->pos + (FT_ULong)distance );
}

static __forceinline FT_UShort
FT_Stream_ReadUShort( FT_Stream  stream,
                      FT_Error*  error )
{
    FT_Byte    reads[2];
    FT_Byte*   p      = 0;
    FT_UShort  result = 0;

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
    *error = FT_THROW( Invalid_Stream_Operation );

    return 0;
}

static __forceinline FT_ULong
FT_Stream_ReadULong( FT_Stream  stream,
                     FT_Error*  error )
{
    FT_Byte   reads[4];
    FT_Byte*  p      = 0;
    FT_ULong  result = 0;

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
    *error = FT_THROW( Invalid_Stream_Operation );

    return 0;
}

static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline FT_ULong
FT_Stream_Pos( FT_Stream  stream )
{
    return stream->pos;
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

// 0x000000014096D2C0
FT_Error sub_000000014096D2C0( CFF_VStoreRec* vstore, FT_Stream stream, FT_ULong base_offset, FT_ULong offset ) {
    FT_Memory memory = stream->memory;
    FT_Error error = CFF_Err_Invalid_File_Format;
    FT_ULong* dataOffsetArray = ((void *)0);
    FT_UInt i, j;
    if ( offset )
    {
      FT_UInt vsOffset;
      FT_UInt format;
      FT_ULong regionListOffset;
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(base_offset + offset) )) ) != 0 ) ||
           ( ( error = (FT_Stream_Skip( stream, (FT_Long)(2) )) ) != 0 ) )
        goto Exit;
      vsOffset = FT_Stream_Pos( stream );
      if ( ( format = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      if ( format != 1 )
      {
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
      if ( ( regionListOffset = (FT_ULong)FT_Stream_ReadULong( stream, &error ), error != FT_Err_Ok ) ||
           ( vstore->dataCount = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      if ( ( ((dataOffsetArray) = (ft_mem_realloc( memory, sizeof ( *(dataOffsetArray) ), 0, (FT_Long)(vstore->dataCount), ((void *)0), &error ))), error != 0 ) )
        goto Exit;
      for ( i = 0; i < vstore->dataCount; i++ )
      {
        if ( ( dataOffsetArray[i] = (FT_ULong)FT_Stream_ReadULong( stream, &error ), error != FT_Err_Ok ) )
          goto Exit;
      }
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(vsOffset + regionListOffset) )) ) != 0 ) ||
           ( vstore->axisCount = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) ||
           ( vstore->regionCount = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      if ( ( ((vstore->varRegionList) = (ft_mem_realloc( memory, sizeof ( *(vstore->varRegionList) ), 0, (FT_Long)(vstore->regionCount), ((void *)0), &error ))), error != 0 ) )
        goto Exit;
      for ( i = 0; i < vstore->regionCount; i++ )
      {
        CFF_VarRegion* region = &vstore->varRegionList[i];
        if ( ( ((region->axisList) = (ft_mem_realloc( memory, sizeof ( *(region->axisList) ), 0, (FT_Long)(vstore->axisCount), ((void *)0), &error ))), error != 0 ) )
          goto Exit;
        for ( j = 0; j < vstore->axisCount; j++ )
        {
          CFF_AxisCoords* axis = &region->axisList[j];
          FT_Int16 start14, peak14, end14;
          if ( ( start14 = (FT_Short)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) ||
               ( peak14 = (FT_Short)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) ||
               ( end14 = (FT_Short)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
            goto Exit;
          axis->startCoord = ( (FT_Fixed)( (FT_ULong)(start14) << 2 ) );
          axis->peakCoord = ( (FT_Fixed)( (FT_ULong)(peak14) << 2 ) );
          axis->endCoord = ( (FT_Fixed)( (FT_ULong)(end14) << 2 ) );
        }
      }
      if ( ( ((vstore->varData) = (ft_mem_realloc( memory, sizeof ( *(vstore->varData) ), 0, (FT_Long)(vstore->dataCount), ((void *)0), &error ))), error != 0 ) )
        goto Exit;
      for ( i = 0; i < vstore->dataCount; i++ )
      {
        CFF_VarData* data = &vstore->varData[i];
        if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(vsOffset + dataOffsetArray[i]) )) ) != 0 ) )
          goto Exit;
        if ( ( ( error = (FT_Stream_Skip( stream, (FT_Long)(4) )) ) != 0 ) )
          goto Exit;
        if ( ( data->regionIdxCount = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
          goto Exit;
        if ( ( ((data->regionIndices) = (ft_mem_realloc( memory, sizeof ( *(data->regionIndices) ), 0, (FT_Long)(data->regionIdxCount), ((void *)0), &error ))), error != 0 ) )
          goto Exit;
        for ( j = 0; j < data->regionIdxCount; j++ )
        {
          if ( ( data->regionIndices[j] = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
            goto Exit;
        }
      }
    }
    error = FT_Err_Ok;
  Exit:
    do { ft_mem_free( memory, (dataOffsetArray) ); (dataOffsetArray) = ((void *)0); } while ( 0 );
    if ( error )
      cff_vstore_done( vstore, memory );
    return error;
  }

