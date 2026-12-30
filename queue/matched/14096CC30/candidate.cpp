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
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
enum {
  FT_Err_Ok = 0x00,
  FT_Err_Max };
typedef struct CFF_CharsetRec_
  {
    FT_UInt format;
    FT_ULong offset;
    FT_UShort* sids;
    FT_UShort* cids;
    FT_UInt max_cid;
    FT_UInt num_glyphs;
  } CFF_CharsetRec, *CFF_Charset;
enum {
  CFF_Err_Invalid_File_Format = 0x03 + 0,
  CFF_Err_Max };
extern const FT_UShort cff_isoadobe_charset[229];   // 0x000000014157D4D0
extern const FT_UShort cff_expert_charset[166];   // 0x000000014157D6A0
extern const FT_UShort cff_expertsubset_charset[87];   // 0x000000014157D410
FT_Error cff_charset_compute_cids( CFF_Charset charset, FT_UInt num_glyphs, FT_Memory memory );   // 0x000000014096CAA0
// iblis: differs this is the library's own prototype

typedef unsigned int FT_UInt32;
#undef FT_THROW
#undef FT_SET_ERROR
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs this is the library's own prototype
#define FT_Stream_EnterFrame sub_0000000140966AE0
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

static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline void
FT_Stream_ExitFrame( FT_Stream  stream )
{
    if ( stream->read )
    {
      FT_Memory  memory = stream->memory;

      ft_mem_free( memory, stream->base );
      stream->base = NULL;
    }

    stream->cursor = 0;
    stream->limit  = 0;
}

static __forceinline FT_UShort
FT_Stream_GetUShort( FT_Stream  stream )
{
    FT_Byte*   p;
    FT_UShort  result;

    result         = 0;
    p              = stream->cursor;
    if ( p + 1 < stream->limit )
      result       = FT_NEXT_USHORT( p );
    stream->cursor = p;

    return result;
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
    if ( !error && block && new_count > cur_count )
      memset( (char*)block + cur_count * item_size, 0, (size_t)( ( new_count - cur_count ) * item_size ) );

    *p_error = error;
    return block;
}

// 0x000000014096CC30
FT_Error sub_000000014096CC30( CFF_Charset charset, FT_UInt num_glyphs, FT_Stream stream, FT_ULong base_offset, FT_ULong offset, FT_Bool invert ) {
    FT_Memory memory = stream->memory;
    FT_Error error = FT_Err_Ok;
    FT_UShort glyph_sid;
    if ( offset > 2 )
    {
      FT_UInt j;
      charset->offset = base_offset + offset;
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(charset->offset) )) ) != 0 ) ||
           ( charset->format = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      if ( ( ((charset->sids) = (ft_mem_realloc( memory, sizeof ( *(charset->sids) ), 0, (FT_Long)(num_glyphs), ((void *)0), &error ))), error != 0 ) )
        goto Exit;
      charset->sids[0] = 0;
      switch ( charset->format )
      {
      case 0:
        if ( num_glyphs > 0 )
        {
          if ( ( ( error = ((FT_Stream_EnterFrame( stream, (FT_ULong)(( num_glyphs - 1 ) * 2) ))) ) != 0 ) )
            goto Exit;
          for ( j = 1; j < num_glyphs; j++ )
            charset->sids[j] = ( (FT_UShort)FT_Stream_GetUShort( stream ) );
          (FT_Stream_ExitFrame( stream ));
        }
        break;
      case 1:
      case 2:
        {
          FT_UInt nleft;
          FT_UInt i;
          j = 1;
          while ( j < num_glyphs )
          {
            if ( ( glyph_sid = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
              goto Exit;
            if ( charset->format == 2 )
            {
              if ( ( nleft = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
                goto Exit;
            }
            else
            {
              if ( ( nleft = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
                goto Exit;
            }
            if ( glyph_sid > 0xFFFFL - nleft )
            {
              do { } while ( 0 );
              nleft = ( FT_UInt )( 0xFFFFL - glyph_sid );
            }
            for ( i = 0; j < num_glyphs && i <= nleft; i++, j++, glyph_sid++ )
              charset->sids[j] = glyph_sid;
          }
        }
        break;
      default:
        do { } while ( 0 );
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
    }
    else
    {
      charset->offset = offset;
      switch ( (FT_UInt)offset )
      {
      case 0:
        if ( num_glyphs > 229 )
        {
          do { } while ( 0 );
          error = CFF_Err_Invalid_File_Format;
          goto Exit;
        }
        if ( ( ((charset->sids) = (ft_mem_realloc( memory, sizeof ( *(charset->sids) ), 0, (FT_Long)(num_glyphs), ((void *)0), &error ))), error != 0 ) )
          goto Exit;
        memcpy( charset->sids, cff_isoadobe_charset, (FT_Offset)((FT_Offset)(num_glyphs) * sizeof ( *(charset->sids) )) );
        break;
      case 1:
        if ( num_glyphs > 166 )
        {
          do { } while ( 0 );
          error = CFF_Err_Invalid_File_Format;
          goto Exit;
        }
        if ( ( ((charset->sids) = (ft_mem_realloc( memory, sizeof ( *(charset->sids) ), 0, (FT_Long)(num_glyphs), ((void *)0), &error ))), error != 0 ) )
          goto Exit;
        memcpy( charset->sids, cff_expert_charset, (FT_Offset)((FT_Offset)(num_glyphs) * sizeof ( *(charset->sids) )) );
        break;
      case 2:
        if ( num_glyphs > 87 )
        {
          do { } while ( 0 );
          error = CFF_Err_Invalid_File_Format;
          goto Exit;
        }
        if ( ( ((charset->sids) = (ft_mem_realloc( memory, sizeof ( *(charset->sids) ), 0, (FT_Long)(num_glyphs), ((void *)0), &error ))), error != 0 ) )
          goto Exit;
        memcpy( charset->sids, cff_expertsubset_charset, (FT_Offset)((FT_Offset)(num_glyphs) * sizeof ( *(charset->sids) )) );
        break;
      default:
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
    }
    if ( invert )
      error = cff_charset_compute_cids( charset, num_glyphs, memory );
  Exit:
    if ( error )
    {
      do { ft_mem_free( memory, (charset->sids) ); (charset->sids) = ((void *)0); } while ( 0 );
      do { ft_mem_free( memory, (charset->cids) ); (charset->cids) = ((void *)0); } while ( 0 );
      charset->format = 0;
      charset->offset = 0;
      charset->sids = 0;
    }
    return error;
  }

