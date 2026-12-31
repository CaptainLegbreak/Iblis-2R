// tt_sbit_decoder_load_bitmap from the published source of FreeType 2.9.1 (src/sfnt/ttsbit.c, src/base/ftstream.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_DEBUG_INNER( exp )       (exp)
#define NULL  0
#define FT_FRAME_EXTRACT( size, bytes )                                       \
          FT_SET_ERROR(                                                       \
            FT_DEBUG_INNER( FT_Stream_ExtractFrame( stream,                   \
                                                    (FT_ULong)(size),         \
                                                    (FT_Byte**)&(bytes) ) ) )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define FT_TRACE3( varformat )  FT_TRACE( 3, varformat )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_NEXT_BYTE( buffer )         \
          ( (unsigned char)*buffer++ )
#define FALSE  0
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FRAME_RELEASE( bytes )                                         \
          FT_DEBUG_INNER( FT_Stream_ReleaseFrame( stream,                 \
                                                  (FT_Byte**)&(bytes) ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_File_Format = 3,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Invalid_Table = 8,
  FT_Err_Unimplemented_Feature = 7
};

typedef unsigned short FT_UInt16;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef struct FT_StreamRec_* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Stream_IoFunc read;         /* 0x020 */
  unsigned char  unk0x028[0x8];  /* 0x028 */
  FT_Memory memory;              /* 0x030 */
  unsigned char* cursor;         /* 0x038 */
  unsigned char* limit;          /* 0x040 */
} FT_StreamRec;
typedef struct FT_Bitmap_
{
  unsigned int rows;             /* 0x000 */
  unsigned int width;            /* 0x004 */
  int pitch;                     /* 0x008 */
  unsigned char  unk0x00C[0x4];  /* 0x00C */
  unsigned char* buffer;         /* 0x010 */
  unsigned char  unk0x018[0x10]; /* 0x018 */
} FT_Bitmap;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef struct TT_SBit_MetricsRec_
{
  FT_UShort height;      /* 0x000 */
  FT_UShort width;       /* 0x002 */
  FT_Short horiBearingX; /* 0x004 */
  FT_Short horiBearingY; /* 0x006 */
  FT_UShort horiAdvance; /* 0x008 */
  FT_Short vertBearingX; /* 0x00A */
  FT_Short vertBearingY; /* 0x00C */
  FT_UShort vertAdvance; /* 0x00E */
} TT_SBit_MetricsRec, *TT_SBit_Metrics;
typedef struct TT_SBitDecoderRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Stream stream;              /* 0x008 */
  FT_Bitmap* bitmap;             /* 0x010 */
  TT_SBit_Metrics metrics;       /* 0x018 */
  FT_Bool metrics_loaded;        /* 0x020 */
  FT_Bool bitmap_allocated;      /* 0x021 */
  FT_Byte bit_depth;             /* 0x022 */
  unsigned char  unk0x023[0x1];  /* 0x023 */
  FT_ULong ebdt_start;           /* 0x024 */
  FT_ULong ebdt_size;            /* 0x028 */
  unsigned char  unk0x02C[0x1C]; /* 0x02C */
} TT_SBitDecoderRec, *TT_SBitDecoder;
typedef FT_Error (*TT_SBitDecoder_LoadFunc)( TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* plimit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count );

// FT_Stream_EnterFrame
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// tt_sbit_decoder_alloc_bitmap
FT_Error sub_000000014097C350(TT_SBitDecoder decoder, FT_Bool metrics_only);   // 0x000000014097C350
// iblis: differs FreeType prototype; this unit spells the record types its own way
// tt_sbit_decoder_load_image
FT_Error sub_000000014097CDB0(TT_SBitDecoder decoder, FT_UInt glyph_index, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only);   // 0x000000014097CDB0

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos);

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

static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes);

static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes)
{
  FT_Error  error;

  error = sub_0000000140966AE0( stream, count );
  if ( !error )
  {
    *pbytes = (FT_Byte*)stream->cursor;

    /* equivalent to FT_Stream_ExitFrame(), with no memory block release */
    stream->cursor = NULL;
    stream->limit  = NULL;
  }

  return error;
}

static __forceinline FT_Error tt_sbit_decoder_load_metrics(TT_SBitDecoder decoder, FT_Byte* *pp, FT_Byte* limit, FT_Bool big)
{
  FT_Byte*         p       = *pp;
  TT_SBit_Metrics  metrics = decoder->metrics;

  if ( p + 5 > limit )
    goto Fail;

  metrics->height       = p[0];
  metrics->width        = p[1];
  metrics->horiBearingX = (FT_Char)p[2];
  metrics->horiBearingY = (FT_Char)p[3];
  metrics->horiAdvance  = p[4];

  p += 5;
  if ( big )
  {
    if ( p + 3 > limit )
      goto Fail;

    metrics->vertBearingX = (FT_Char)p[0];
    metrics->vertBearingY = (FT_Char)p[1];
    metrics->vertAdvance  = p[2];

    p += 3;
  }
  else
  {
    /* avoid uninitialized data in case there is no vertical info -- */
    metrics->vertBearingX = 0;
    metrics->vertBearingY = 0;
    metrics->vertAdvance  = 0;
  }

  decoder->metrics_loaded = 1;
  *pp = p;
  return FT_Err_Ok;

Fail:
  FT_TRACE1(( "tt_sbit_decoder_load_metrics: broken table\n" ));
  return FT_Err_Invalid_Argument;
}

static __forceinline FT_Error tt_sbit_decoder_load_byte_aligned(TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* limit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count)
{
  FT_Error    error = FT_Err_Ok;
  FT_Byte*    line;
  FT_Int      pitch, width, height, line_bits, h;
  FT_UInt     bit_height, bit_width;
  FT_Bitmap*  bitmap;

  FT_UNUSED( recurse_count );

  /* check that we can write the glyph into the bitmap */
  bitmap     = decoder->bitmap;
  bit_width  = bitmap->width;
  bit_height = bitmap->rows;
  pitch      = bitmap->pitch;
  line       = bitmap->buffer;

  width  = decoder->metrics->width;
  height = decoder->metrics->height;

  line_bits = width * decoder->bit_depth;

  if ( x_pos < 0 || (FT_UInt)( x_pos + width ) > bit_width   ||
       y_pos < 0 || (FT_UInt)( y_pos + height ) > bit_height )
  {
    FT_TRACE1(( "tt_sbit_decoder_load_byte_aligned:"
                " invalid bitmap dimensions\n" ));
    error = FT_Err_Invalid_File_Format;
    goto Exit;
  }

  if ( p + ( ( line_bits + 7 ) >> 3 ) * height > limit )
  {
    FT_TRACE1(( "tt_sbit_decoder_load_byte_aligned: broken bitmap\n" ));
    error = FT_Err_Invalid_File_Format;
    goto Exit;
  }

  /* now do the blit */
  line  += y_pos * pitch + ( x_pos >> 3 );
  x_pos &= 7;

  if ( x_pos == 0 )  /* the easy one */
  {
    for ( h = height; h > 0; h--, line += pitch )
    {
      FT_Byte*  pwrite = line;
      FT_Int    w;

      for ( w = line_bits; w >= 8; w -= 8 )
      {
        pwrite[0] = (FT_Byte)( pwrite[0] | *p++ );
        pwrite   += 1;
      }

      if ( w > 0 )
        pwrite[0] = (FT_Byte)( pwrite[0] | ( *p++ & ( 0xFF00U >> w ) ) );
    }
  }
  else  /* x_pos > 0 */
  {
    for ( h = height; h > 0; h--, line += pitch )
    {
      FT_Byte*  pwrite = line;
      FT_Int    w;
      FT_UInt   wval = 0;

      for ( w = line_bits; w >= 8; w -= 8 )
      {
        wval       = (FT_UInt)( wval | *p++ );
        pwrite[0]  = (FT_Byte)( pwrite[0] | ( wval >> x_pos ) );
        pwrite    += 1;
        wval     <<= 8;
      }

      if ( w > 0 )
        wval = (FT_UInt)( wval | ( *p++ & ( 0xFF00U >> w ) ) );

      /* all bits read and there are `x_pos + w' bits to be written */

      pwrite[0] = (FT_Byte)( pwrite[0] | ( wval >> x_pos ) );

      if ( x_pos + w > 8 )
      {
        pwrite++;
        wval     <<= 8;
        pwrite[0]  = (FT_Byte)( pwrite[0] | ( wval >> x_pos ) );
      }
    }
  }

Exit:
  if ( !error )
    FT_TRACE3(( "tt_sbit_decoder_load_byte_aligned: loaded\n" ));
  return error;
}

static __forceinline FT_Error tt_sbit_decoder_load_bit_aligned(TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* limit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count)
{
  FT_Error    error = FT_Err_Ok;
  FT_Byte*    line;
  FT_Int      pitch, width, height, line_bits, h, nbits;
  FT_UInt     bit_height, bit_width;
  FT_Bitmap*  bitmap;
  FT_UShort   rval;

  FT_UNUSED( recurse_count );

  /* check that we can write the glyph into the bitmap */
  bitmap     = decoder->bitmap;
  bit_width  = bitmap->width;
  bit_height = bitmap->rows;
  pitch      = bitmap->pitch;
  line       = bitmap->buffer;

  width  = decoder->metrics->width;
  height = decoder->metrics->height;

  line_bits = width * decoder->bit_depth;

  if ( x_pos < 0 || (FT_UInt)( x_pos + width ) > bit_width   ||
       y_pos < 0 || (FT_UInt)( y_pos + height ) > bit_height )
  {
    FT_TRACE1(( "tt_sbit_decoder_load_bit_aligned:"
                " invalid bitmap dimensions\n" ));
    error = FT_Err_Invalid_File_Format;
    goto Exit;
  }

  if ( p + ( ( line_bits * height + 7 ) >> 3 ) > limit )
  {
    FT_TRACE1(( "tt_sbit_decoder_load_bit_aligned: broken bitmap\n" ));
    error = FT_Err_Invalid_File_Format;
    goto Exit;
  }

  if ( !line_bits || !height )
  {
    /* nothing to do */
    goto Exit;
  }

  /* now do the blit */

  /* adjust `line' to point to the first byte of the bitmap */
  line  += y_pos * pitch + ( x_pos >> 3 );
  x_pos &= 7;

  /* the higher byte of `rval' is used as a buffer */
  rval  = 0;
  nbits = 0;

  for ( h = height; h > 0; h--, line += pitch )
  {
    FT_Byte*  pwrite = line;
    FT_Int    w      = line_bits;

    /* handle initial byte (in target bitmap) specially if necessary */
    if ( x_pos )
    {
      w = ( line_bits < 8 - x_pos ) ? line_bits : 8 - x_pos;

      if ( h == height )
      {
        rval  = *p++;
        nbits = x_pos;
      }
      else if ( nbits < w )
      {
        if ( p < limit )
          rval |= *p++;
        nbits += 8 - w;
      }
      else
      {
        rval  >>= 8;
        nbits  -= w;
      }

      *pwrite++ |= ( ( rval >> nbits ) & 0xFF ) &
                   ( ~( 0xFFU << w ) << ( 8 - w - x_pos ) );
      rval     <<= 8;

      w = line_bits - w;
    }

    /* handle medial bytes */
    for ( ; w >= 8; w -= 8 )
    {
      rval      |= *p++;
      *pwrite++ |= ( rval >> nbits ) & 0xFF;

      rval <<= 8;
    }

    /* handle final byte if necessary */
    if ( w > 0 )
    {
      if ( nbits < w )
      {
        if ( p < limit )
          rval |= *p++;
        *pwrite |= ( ( rval >> nbits ) & 0xFF ) & ( 0xFF00U >> w );
        nbits   += 8 - w;

        rval <<= 8;
      }
      else
      {
        *pwrite |= ( ( rval >> nbits ) & 0xFF ) & ( 0xFF00U >> w );
        nbits   -= w;
      }
    }
  }

Exit:
  if ( !error )
    FT_TRACE3(( "tt_sbit_decoder_load_bit_aligned: loaded\n" ));
  return error;
}

static __forceinline FT_Error tt_sbit_decoder_load_compound(TT_SBitDecoder decoder, FT_Byte* p, FT_Byte* limit, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count)
{
  FT_Error  error = FT_Err_Ok;
  FT_UInt   num_components, nn;

  FT_Char  horiBearingX = (FT_Char)decoder->metrics->horiBearingX;
  FT_Char  horiBearingY = (FT_Char)decoder->metrics->horiBearingY;
  FT_Byte  horiAdvance  = (FT_Byte)decoder->metrics->horiAdvance;
  FT_Char  vertBearingX = (FT_Char)decoder->metrics->vertBearingX;
  FT_Char  vertBearingY = (FT_Char)decoder->metrics->vertBearingY;
  FT_Byte  vertAdvance  = (FT_Byte)decoder->metrics->vertAdvance;

  if ( p + 2 > limit )
    goto Fail;

  num_components = FT_NEXT_USHORT( p );
  if ( p + 4 * num_components > limit )
  {
    FT_TRACE1(( "tt_sbit_decoder_load_compound: broken table\n" ));
    goto Fail;
  }

  FT_TRACE3(( "tt_sbit_decoder_load_compound: loading %d component%s\n",
              num_components,
              num_components == 1 ? "" : "s" ));

  for ( nn = 0; nn < num_components; nn++ )
  {
    FT_UInt  gindex = FT_NEXT_USHORT( p );
    FT_Byte  dx     = FT_NEXT_BYTE( p );
    FT_Byte  dy     = FT_NEXT_BYTE( p );

    /* NB: a recursive call */
    error = sub_000000014097CDB0( decoder,
                                        gindex,
                                        x_pos + dx,
                                        y_pos + dy,
                                        recurse_count + 1,
                                        /* request full bitmap image */
                                        FALSE );
    if ( error )
      break;
  }

  FT_TRACE3(( "tt_sbit_decoder_load_compound: done\n" ));

  decoder->metrics->horiBearingX = horiBearingX;
  decoder->metrics->horiBearingY = horiBearingY;
  decoder->metrics->horiAdvance  = horiAdvance;
  decoder->metrics->vertBearingX = vertBearingX;
  decoder->metrics->vertBearingY = vertBearingY;
  decoder->metrics->vertAdvance  = vertAdvance;
  decoder->metrics->width        = (FT_Byte)decoder->bitmap->width;
  decoder->metrics->height       = (FT_Byte)decoder->bitmap->rows;

Exit:
  return error;

Fail:
  error = FT_Err_Invalid_File_Format;
  goto Exit;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline void FT_Stream_ReleaseFrame(FT_Stream stream, FT_Byte** pbytes);

static __forceinline void FT_Stream_ReleaseFrame(FT_Stream stream, FT_Byte** pbytes)
{
  if ( stream && stream->read )
  {
    FT_Memory  memory = stream->memory;

    FT_FREE( *pbytes );
  }
  *pbytes = NULL;
}

// 0x000000014097CAC0
FT_Error sub_000000014097CAC0(TT_SBitDecoder decoder, FT_UInt glyph_format, FT_ULong glyph_start, FT_ULong glyph_size, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only)
{
  FT_Error   error;
  FT_Stream  stream = decoder->stream;
  FT_Byte*   p;
  FT_Byte*   p_limit;
  FT_Byte*   data;

  /* seek into the EBDT table now */
  if ( !glyph_size                                   ||
       glyph_start + glyph_size > decoder->ebdt_size )
  {
    error = FT_Err_Invalid_Argument;
    goto Exit;
  }

  if ( FT_STREAM_SEEK( decoder->ebdt_start + glyph_start ) ||
       FT_FRAME_EXTRACT( glyph_size, data )                )
    goto Exit;

  p       = data;
  p_limit = p + glyph_size;

  /* read the data, depending on the glyph format */
  switch ( glyph_format )
  {
  case 1:
  case 2:
  case 8:
  case 17:
    error = tt_sbit_decoder_load_metrics( decoder, &p, p_limit, 0 );
    break;

  case 6:
  case 7:
  case 9:
  case 18:
    error = tt_sbit_decoder_load_metrics( decoder, &p, p_limit, 1 );
    break;

  default:
    error = FT_Err_Ok;
  }

  if ( error )
    goto Fail;

  {
    TT_SBitDecoder_LoadFunc  loader;

    switch ( glyph_format )
    {
    case 1:
    case 6:
      loader = tt_sbit_decoder_load_byte_aligned;
      break;

    case 2:
    case 7:
      {
        /* Don't trust `glyph_format'.  For example, Apple's main Korean */
        /* system font, `AppleMyungJo.ttf' (version 7.0d2e6), uses glyph */
        /* format 7, but the data is format 6.  We check whether we have */
        /* an excessive number of bytes in the image: If it is equal to  */
        /* the value for a byte-aligned glyph, use the other loading     */
        /* routine.                                                      */
        /*                                                               */
        /* Note that for some (width,height) combinations, where the     */
        /* width is not a multiple of 8, the sizes for bit- and          */
        /* byte-aligned data are equal, for example (7,7) or (15,6).  We */
        /* then prefer what `glyph_format' specifies.                    */

        FT_UInt  width  = decoder->metrics->width;
        FT_UInt  height = decoder->metrics->height;

        FT_UInt  bit_size  = ( width * height + 7 ) >> 3;
        FT_UInt  byte_size = height * ( ( width + 7 ) >> 3 );

        if ( bit_size < byte_size                  &&
             byte_size == (FT_UInt)( p_limit - p ) )
          loader = tt_sbit_decoder_load_byte_aligned;
        else
          loader = tt_sbit_decoder_load_bit_aligned;
      }
      break;

    case 5:
      loader = tt_sbit_decoder_load_bit_aligned;
      break;

    case 8:
      if ( p + 1 > p_limit )
        goto Fail;

      p += 1;  /* skip padding */
      /* fall-through */

    case 9:
      loader = tt_sbit_decoder_load_compound;
      break;

    case 17: /* small metrics, PNG image data   */
    case 18: /* big metrics, PNG image data     */
    case 19: /* metrics in EBLC, PNG image data */
      error = FT_Err_Unimplemented_Feature;
      goto Fail;

    default:
      error = FT_Err_Invalid_Table;
      goto Fail;
    }

    if ( !decoder->bitmap_allocated )
    {
      error = sub_000000014097C350( decoder, metrics_only );

      if ( error )
        goto Fail;
    }

    if ( metrics_only )
      goto Fail; /* this is not an error */

    error = loader( decoder, p, p_limit, x_pos, y_pos, recurse_count );
  }

Fail:
  FT_FRAME_RELEASE( data );

Exit:
  return error;
}
