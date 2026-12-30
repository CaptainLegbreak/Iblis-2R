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
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef size_t FT_Offset;
enum {
  FT_Err_Ok = 0x00,
  FT_Err_Max };
typedef struct CFF_EncodingRec_
  {
    FT_UInt format;
    FT_ULong offset;
    FT_UInt count;
    FT_UShort sids [256];
    FT_UShort codes[256];
  } CFF_EncodingRec, *CFF_Encoding;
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
extern const FT_UShort cff_standard_encoding[256];   // 0x000000014157CE40
extern const FT_UShort cff_expert_encoding[256];   // 0x000000014157D090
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

static __forceinline FT_UInt
cff_charset_cid_to_gindex( CFF_Charset  charset,
                           FT_UInt      cid )
{
    FT_UInt  result = 0;

    if ( cid <= charset->max_cid )
      result = charset->cids[cid];

    return result;
}

// 0x000000014096E5A0
FT_Error sub_000000014096E5A0( CFF_Encoding encoding, CFF_Charset charset, FT_UInt num_glyphs, FT_Stream stream, FT_ULong base_offset, FT_ULong offset ) {
    FT_Error error = FT_Err_Ok;
    FT_UInt count;
    FT_UInt j;
    FT_UShort glyph_sid;
    FT_UInt glyph_code;
    if ( !charset->sids )
    {
      error = CFF_Err_Invalid_File_Format;
      goto Exit;
    }
    for ( j = 0; j < 256; j++ )
    {
      encoding->sids [j] = 0;
      encoding->codes[j] = 0;
    }
    if ( offset > 1 )
    {
      encoding->offset = base_offset + offset;
      if ( ( ( error = (FT_Stream_Seek( stream, (FT_ULong)(encoding->offset) )) ) != 0 ) ||
           ( encoding->format = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) ||
           ( count = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
        goto Exit;
      switch ( encoding->format & 0x7F )
      {
      case 0:
        {
          FT_Byte* p;
          encoding->count = count + 1;
          if ( ( ( error = ((FT_Stream_EnterFrame( stream, (FT_ULong)(count) ))) ) != 0 ) )
            goto Exit;
          p = (FT_Byte*)stream->cursor;
          for ( j = 1; j <= count; j++ )
          {
            glyph_code = *p++;
            if ( j < num_glyphs )
            {
              encoding->codes[glyph_code] = (FT_UShort)j;
              encoding->sids[glyph_code] = charset->sids[j];
            }
          }
          (FT_Stream_ExitFrame( stream ));
        }
        break;
      case 1:
        {
          FT_UInt nleft;
          FT_UInt i = 1;
          FT_UInt k;
          encoding->count = 0;
          for ( j = 0; j < count; j++, i += nleft )
          {
            if ( ( glyph_code = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
              goto Exit;
            if ( ( nleft = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
              goto Exit;
            nleft++;
            if ( (FT_UInt)nleft > encoding->count )
              encoding->count = nleft;
            for ( k = i; k < nleft + i; k++, glyph_code++ )
            {
              if ( k < num_glyphs && glyph_code < 256 )
              {
                encoding->codes[glyph_code] = (FT_UShort)k;
                encoding->sids[glyph_code] = charset->sids[k];
              }
            }
          }
          if ( encoding->count > 256 )
            encoding->count = 256;
        }
        break;
      default:
        do { } while ( 0 );
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
      if ( encoding->format & 0x80 )
      {
        FT_UInt gindex;
        if ( ( count = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
          goto Exit;
        for ( j = 0; j < count; j++ )
        {
          if ( ( glyph_code = (FT_Byte)FT_Stream_ReadChar( stream, &error ), error != FT_Err_Ok ) )
            goto Exit;
          if ( ( glyph_sid = (FT_UShort)FT_Stream_ReadUShort( stream, &error ), error != FT_Err_Ok ) )
            goto Exit;
          encoding->sids[glyph_code] = glyph_sid;
          for ( gindex = 0; gindex < num_glyphs; gindex++ )
          {
            if ( charset->sids[gindex] == glyph_sid )
            {
              encoding->codes[glyph_code] = (FT_UShort)gindex;
              break;
            }
          }
        }
      }
    }
    else
    {
      switch ( (FT_UInt)offset )
      {
      case 0:
        memcpy( encoding->sids, cff_standard_encoding, (FT_Offset)((FT_Offset)(256) * sizeof ( *(encoding->sids) )) );
        goto Populate;
      case 1:
        memcpy( encoding->sids, cff_expert_encoding, (FT_Offset)((FT_Offset)(256) * sizeof ( *(encoding->sids) )) );
      Populate:
        encoding->count = 0;
        error = cff_charset_compute_cids( charset, num_glyphs,
                                          stream->memory );
        if ( error )
          goto Exit;
        for ( j = 0; j < 256; j++ )
        {
          FT_UInt sid = encoding->sids[j];
          FT_UInt gid = 0;
          if ( sid )
            gid = cff_charset_cid_to_gindex( charset, sid );
          if ( gid != 0 )
          {
            encoding->codes[j] = (FT_UShort)gid;
            encoding->count = j + 1;
          }
          else
          {
            encoding->codes[j] = 0;
            encoding->sids [j] = 0;
          }
        }
        break;
      default:
        do { } while ( 0 );
        error = CFF_Err_Invalid_File_Format;
        goto Exit;
      }
    }
  Exit:
    return error;
  }

