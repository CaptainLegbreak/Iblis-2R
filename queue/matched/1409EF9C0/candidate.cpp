// tt_sbit_decoder_load_image from the published source of FreeType 2.9.1 (src/sfnt/ttsbit.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_NEXT_ULONG( buffer )                                           \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define FT_TRACE3( varformat )  FT_TRACE( 3, varformat )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Composite = 0x15,
  FT_Err_Invalid_Table = 8,
  FT_Err_Missing_Bitmap = 0x9d
};

typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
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
  unsigned char  unk0x000[0x18]; /* 0x000 */
  TT_SBit_Metrics metrics;       /* 0x018 */
  FT_Bool metrics_loaded;        /* 0x020 */
  unsigned char  unk0x021[0xB];  /* 0x021 */
  FT_ULong strike_index_array;   /* 0x02C */
  FT_ULong strike_index_count;   /* 0x030 */
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Byte* eblc_base;            /* 0x038 */
  FT_Byte* eblc_limit;           /* 0x040 */
} TT_SBitDecoderRec, *TT_SBitDecoder;

// tt_sbit_decoder_load_bitmap
FT_Error sub_00000001409EF6D0(TT_SBitDecoder decoder, FT_UInt glyph_format, FT_ULong glyph_start, FT_ULong glyph_size, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only);   // 0x00000001409EF6D0

static FT_Error tt_sbit_decoder_load_metrics(TT_SBitDecoder decoder, FT_Byte* *pp, FT_Byte* limit, FT_Bool big)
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

// 0x00000001409EF9C0
FT_Error sub_00000001409EF9C0(TT_SBitDecoder decoder, FT_UInt glyph_index, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only)
{
  FT_Byte*  p          = decoder->eblc_base + decoder->strike_index_array;
  FT_Byte*  p_limit    = decoder->eblc_limit;
  FT_ULong  num_ranges = decoder->strike_index_count;
  FT_UInt   start, end, index_format, image_format;
  FT_ULong  image_start = 0, image_end = 0, image_offset;

  /* arbitrary recursion limit */
  if ( recurse_count > 100 )
  {
    FT_TRACE4(( "sub_00000001409EF9C0:"
                " recursion depth exceeded\n" ));
    goto Failure;
  }

  /* First, we find the correct strike range that applies to this */
  /* glyph index.                                                 */
  for ( ; num_ranges > 0; num_ranges-- )
  {
    start = FT_NEXT_USHORT( p );
    end   = FT_NEXT_USHORT( p );

    if ( glyph_index >= start && glyph_index <= end )
      goto FoundRange;

    p += 4;  /* ignore index offset */
  }
  goto NoBitmap;

FoundRange:
  image_offset = FT_NEXT_ULONG( p );

  /* overflow check */
  p = decoder->eblc_base + decoder->strike_index_array;
  if ( image_offset > (FT_ULong)( p_limit - p ) )
    goto Failure;

  p += image_offset;
  if ( p + 8 > p_limit )
    goto NoBitmap;

  /* now find the glyph's location and extend within the ebdt table */
  index_format = FT_NEXT_USHORT( p );
  image_format = FT_NEXT_USHORT( p );
  image_offset = FT_NEXT_ULONG ( p );

  switch ( index_format )
  {
  case 1: /* 4-byte offsets relative to `image_offset' */
    p += 4 * ( glyph_index - start );
    if ( p + 8 > p_limit )
      goto NoBitmap;

    image_start = FT_NEXT_ULONG( p );
    image_end   = FT_NEXT_ULONG( p );

    if ( image_start == image_end )  /* missing glyph */
      goto NoBitmap;
    break;

  case 2: /* big metrics, constant image size */
    {
      FT_ULong  image_size;

      if ( p + 12 > p_limit )
        goto NoBitmap;

      image_size = FT_NEXT_ULONG( p );

      if ( tt_sbit_decoder_load_metrics( decoder, &p, p_limit, 1 ) )
        goto NoBitmap;

      image_start = image_size * ( glyph_index - start );
      image_end   = image_start + image_size;
    }
    break;

  case 3: /* 2-byte offsets relative to 'image_offset' */
    p += 2 * ( glyph_index - start );
    if ( p + 4 > p_limit )
      goto NoBitmap;

    image_start = FT_NEXT_USHORT( p );
    image_end   = FT_NEXT_USHORT( p );

    if ( image_start == image_end )  /* missing glyph */
      goto NoBitmap;
    break;

  case 4: /* sparse glyph array with (glyph,offset) pairs */
    {
      FT_ULong  mm, num_glyphs;

      if ( p + 4 > p_limit )
        goto NoBitmap;

      num_glyphs = FT_NEXT_ULONG( p );

      /* overflow check for p + ( num_glyphs + 1 ) * 4 */
      if ( p + 4 > p_limit                                         ||
           num_glyphs > (FT_ULong)( ( ( p_limit - p ) >> 2 ) - 1 ) )
        goto NoBitmap;

      for ( mm = 0; mm < num_glyphs; mm++ )
      {
        FT_UInt  gindex = FT_NEXT_USHORT( p );

        if ( gindex == glyph_index )
        {
          image_start = FT_NEXT_USHORT( p );
          p          += 2;
          image_end   = FT_PEEK_USHORT( p );
          break;
        }
        p += 2;
      }

      if ( mm >= num_glyphs )
        goto NoBitmap;
    }
    break;

  case 5: /* constant metrics with sparse glyph codes */
  case 19:
    {
      FT_ULong  image_size, mm, num_glyphs;

      if ( p + 16 > p_limit )
        goto NoBitmap;

      image_size = FT_NEXT_ULONG( p );

      if ( tt_sbit_decoder_load_metrics( decoder, &p, p_limit, 1 ) )
        goto NoBitmap;

      num_glyphs = FT_NEXT_ULONG( p );

      /* overflow check for p + 2 * num_glyphs */
      if ( num_glyphs > (FT_ULong)( ( p_limit - p ) >> 1 ) )
        goto NoBitmap;

      for ( mm = 0; mm < num_glyphs; mm++ )
      {
        FT_UInt  gindex = FT_NEXT_USHORT( p );

        if ( gindex == glyph_index )
          break;
      }

      if ( mm >= num_glyphs )
        goto NoBitmap;

      image_start = image_size * mm;
      image_end   = image_start + image_size;
    }
    break;

  default:
    goto NoBitmap;
  }

  if ( image_start > image_end )
    goto NoBitmap;

  image_end  -= image_start;
  image_start = image_offset + image_start;

  FT_TRACE3(( "sub_00000001409EF9C0:"
              " found sbit (format %d) for glyph index %d\n",
              image_format, glyph_index ));

  return sub_00000001409EF6D0( decoder,
                                      image_format,
                                      image_start,
                                      image_end,
                                      x_pos,
                                      y_pos,
                                      recurse_count,
                                      metrics_only );

Failure:
  return FT_Err_Invalid_Table;

NoBitmap:
  if ( recurse_count )
  {
    FT_TRACE4(( "sub_00000001409EF9C0:"
                " missing subglyph sbit with glyph index %d\n",
                glyph_index ));
    return FT_Err_Invalid_Composite;
  }

  FT_TRACE4(( "sub_00000001409EF9C0:"
              " no sbit found for glyph index %d\n", glyph_index ));
  return FT_Err_Missing_Bitmap;
}
