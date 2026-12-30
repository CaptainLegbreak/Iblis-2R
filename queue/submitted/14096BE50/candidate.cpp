// iblis: lang:c
// cff_index_init of FreeType 2.9.1, src/cff/cffload.c (FreeType License, Copyright David Turner, Robert Wilhelm, Werner
// Lemberg and contributors), with the library's small functions as they were inlined.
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

FT_Error sub_0000000140966A60(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x0000000140966A60
// iblis: differs this is the library's own prototype
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs this is the library's own prototype
#define FT_Stream_ReadAt sub_0000000140966A60
#define FT_Stream_EnterFrame sub_0000000140966AE0
#define FT_NEXT_USHORT( p ) ( p += 2, (FT_UShort)( ( (FT_UInt)(p)[-2] << 8 ) | (p)[-1] ) )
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

static __forceinline FT_Char
FT_Stream_ReadChar( FT_Stream  stream,
                    FT_Error*  error )
{
    FT_Byte  result = 0;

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
    *error = FT_THROW( Invalid_Stream_Operation );

    return 0;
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

static __forceinline FT_Error
FT_Stream_ExtractFrame( FT_Stream  stream,
                        FT_ULong   count,
                        FT_Byte**  pbytes )
{
    FT_Error  error;

    error = FT_Stream_EnterFrame( stream, count );
    if ( !error )
    {
      *pbytes = (FT_Byte*)stream->cursor;

      /* equivalent to FT_Stream_ExitFrame(), with no memory block release */
      stream->cursor = 0;
      stream->limit  = 0;
    }

    return error;
}

static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}
#define FT_FREE( ptr ) do { ft_mem_free( memory, (ptr) ); (ptr) = NULL; } while ( 0 )

typedef struct CFF_IndexRec_
{
    FT_Stream stream;                       /* 0x00 */
    FT_ULong start;                         /* 0x08 */
    FT_UInt hdr_size;                       /* 0x0C */
    FT_UInt count;                          /* 0x10 */
    FT_Byte off_size;                       /* 0x14 */
    FT_ULong data_offset;                   /* 0x18 */
    FT_ULong data_size;                     /* 0x1C */
    FT_ULong* offsets;                      /* 0x20 */
    FT_Byte* bytes;                         /* 0x28 */
} CFF_IndexRec, *CFF_Index;

  /* read an offset from the index's stream current position */
static __forceinline FT_ULong
cff_index_read_offset( CFF_Index  idx,
                       FT_Error  *errorp )
{
    FT_Error   error;
    FT_Stream  stream = idx->stream;
    FT_Byte    tmp[4];
    FT_ULong   result = 0;

    if ( !FT_SET_ERROR( FT_Stream_ReadAt( stream, stream->pos, tmp, idx->off_size ) ) )
    {
      FT_Int  nn;

      for ( nn = 0; nn < idx->off_size; nn++ )
        result = ( result << 8 ) | tmp[nn];
    }

    *errorp = error;
    return result;
}

// 0x000000014096BE50
FT_Error sub_000000014096BE50( CFF_Index  idx,
                               FT_Stream  stream,
                               FT_Bool    load,
                               FT_Bool    cff2 )
{
    FT_Error   error;
    FT_Memory  memory = stream->memory;
    FT_UInt    count;

    memset( idx, 0, sizeof ( *idx ) );

    idx->stream = stream;
    idx->start  = stream->pos;

    if ( cff2 )
    {
      if ( count = (FT_ULong)FT_Stream_ReadULong( stream, &error ), error != FT_Err_Ok )
        goto Exit;
      idx->hdr_size = 5;
    }
    else
    {
      if ( count = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok )
        goto Exit;
      idx->hdr_size = 3;
    }

    if ( count > 0 )
    {
      FT_Byte   offsize;
      FT_ULong  size;

      /* there is at least one element; read the offset size,           */
      /* then access the offset table to compute the index's total size */
      if ( offsize = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok )
        goto Exit;

      if ( offsize < 1 || offsize > 4 )
      {
        error = FT_THROW( Invalid_Table );
        goto Exit;
      }

      idx->count    = count;
      idx->off_size = offsize;
      size          = (FT_ULong)( count + 1 ) * offsize;

      idx->data_offset = idx->start + idx->hdr_size + size;

      if ( FT_SET_ERROR( FT_Stream_Skip( stream, (FT_Long)( size - offsize ) ) ) )
        goto Exit;

      size = cff_index_read_offset( idx, &error );
      if ( error )
        goto Exit;

      if ( size == 0 )
      {
        error = FT_THROW( Invalid_Table );
        goto Exit;
      }

      idx->data_size = --size;

      if ( load )
      {
        /* for loads, fill in the data */
        if ( FT_SET_ERROR( FT_Stream_ExtractFrame( stream, size, &idx->bytes ) ) )
          goto Exit;
      }
      else
      {
        /* skip the data */
        if ( FT_SET_ERROR( FT_Stream_Skip( stream, (FT_Long)size ) ) )
          goto Exit;
      }
    }

  Exit:
    if ( error )
      FT_FREE( idx->offsets );

    return error;
}
