// tt_face_load_sbit_image from the published source of FreeType 2.9.1 (src/sfnt/ttsbit.c, src/base/ftstream.c, src/base/ftbitmap.c, src/base/ftutil.c, src/base/ftobjs.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_NEXT_ULONG( buffer )                                           \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )
#define FT_LOAD_BITMAP_METRICS_ONLY          ( 1L << 22 )
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define FT_LOAD_COLOR                        ( 1L << 20 )
#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_GLYPH_OWN_BITMAP  0x1U

enum
{
  FT_PIXEL_MODE_BGRA = 7,
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_File_Format = 3,
  FT_Err_Invalid_Library_Handle = 0x21,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Table_Missing = 0x8e,
  FT_Err_Unknown_File_Format = 2
};

typedef unsigned int FT_UInt32;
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
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef struct FT_Bitmap_
{
  unsigned int rows;          /* 0x000 */
  unsigned int width;         /* 0x004 */
  int pitch;                  /* 0x008 */
  unsigned char* buffer;      /* 0x010 */
  unsigned short num_grays;   /* 0x018 */
  unsigned char pixel_mode;   /* 0x01A */
  unsigned char palette_mode; /* 0x01B */
  void* palette;              /* 0x020 */
} FT_Bitmap;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef struct FT_Glyph_Metrics_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} FT_Glyph_Metrics;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x28]; /* 0x0A8 */
  FT_Face_Internal internal;     /* 0x0D0 */
} FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x1C]; /* 0x000 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Size_Internal internal;     /* 0x038 */
} FT_SizeRec;
typedef struct FT_Slot_InternalRec_* FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
{
  FT_Library library;            /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x20]; /* 0x010 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  unsigned char  unk0x050[0x18]; /* 0x050 */
  FT_Bitmap bitmap;              /* 0x068 */
  unsigned char  unk0x090[0x60]; /* 0x090 */
  FT_Slot_Internal internal;     /* 0x0F0 */
} FT_GlyphSlotRec;
typedef struct FT_Face_InternalRec_  FT_Face_InternalRec;
typedef struct FT_Slot_InternalRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_UInt flags;                 /* 0x008 */
  unsigned char  unk0x00C[0x24]; /* 0x00C */
} FT_GlyphSlot_InternalRec;
typedef struct FT_Size_InternalRec_  FT_Size_InternalRec;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;               /* 0x000 */
  unsigned char  unk0x008[0x158]; /* 0x008 */
} FT_LibraryRec;
typedef struct TT_SBit_MetricsRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
} TT_SBit_MetricsRec, *TT_SBit_Metrics;
typedef struct TT_FaceRec_* TT_Face;
typedef enum TT_SbitTableType_
  {
    TT_SBIT_TABLE_TYPE_NONE = 0,
    TT_SBIT_TABLE_TYPE_EBLC,
    TT_SBIT_TABLE_TYPE_CBLC,
    TT_SBIT_TABLE_TYPE_SBIX,
    TT_SBIT_TABLE_TYPE_MAX
  } TT_SbitTableType;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                  /* 0x000 */
  unsigned char  unk0x0D8[0x348];   /* 0x0D8 */
  FT_Byte* sbit_table;              /* 0x420 */
  FT_ULong sbit_table_size;         /* 0x428 */
  TT_SbitTableType sbit_table_type; /* 0x42C */
  unsigned char  unk0x430[0x8];     /* 0x430 */
  FT_UInt* sbit_strike_map;         /* 0x438 */
  unsigned char  unk0x440[0x48];    /* 0x440 */
  FT_ULong ebdt_start;              /* 0x488 */
  FT_ULong ebdt_size;               /* 0x48C */
} TT_FaceRec;
typedef struct TT_SBitDecoderRec_
{
  TT_Face face;                /* 0x000 */
  FT_Stream stream;            /* 0x008 */
  FT_Bitmap* bitmap;           /* 0x010 */
  TT_SBit_Metrics metrics;     /* 0x018 */
  FT_Bool metrics_loaded;      /* 0x020 */
  FT_Bool bitmap_allocated;    /* 0x021 */
  FT_Byte bit_depth;           /* 0x022 */
  FT_ULong ebdt_start;         /* 0x024 */
  FT_ULong ebdt_size;          /* 0x028 */
  FT_ULong strike_index_array; /* 0x02C */
  FT_ULong strike_index_count; /* 0x030 */
  FT_Byte* eblc_base;          /* 0x038 */
  FT_Byte* eblc_limit;         /* 0x040 */
} TT_SBitDecoderRec, *TT_SBitDecoder;

// ft_glyphslot_free_bitmap
void sub_00000001409638B0(FT_GlyphSlot slot);   // 0x00000001409638B0
// tt_sbit_decoder_load_image
FT_Error sub_000000014097CDB0(TT_SBitDecoder decoder, FT_UInt glyph_index, FT_Int x_pos, FT_Int y_pos, FT_UInt recurse_count, FT_Bool metrics_only);   // 0x000000014097CDB0
// tt_face_load_sbix_image
FT_Error sub_000000014097D2C0(TT_Face face, FT_ULong strike_index, FT_UInt glyph_index, FT_Stream stream, FT_Bitmap *map, TT_SBit_MetricsRec *metrics, FT_Bool metrics_only);   // 0x000000014097D2C0
// FT_Bitmap_Convert
FT_Error sub_00000001409A1AE0(FT_Library library, const FT_Bitmap *source, FT_Bitmap *target, FT_Int alignment);   // 0x00000001409A1AE0
extern const FT_Bitmap null_bitmap;   // 0x000000014158E638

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

static __forceinline FT_Error tt_sbit_decoder_init(TT_SBitDecoder decoder, TT_Face face, FT_ULong strike_index, TT_SBit_MetricsRec* metrics)
{
  FT_Error   error  = FT_Err_Table_Missing;
  FT_Stream  stream = face->root.stream;

  strike_index = face->sbit_strike_map[strike_index];

  if ( !face->ebdt_size )
    goto Exit;
  if ( FT_STREAM_SEEK( face->ebdt_start ) )
    goto Exit;

  decoder->face    = face;
  decoder->stream  = stream;
  decoder->bitmap  = &face->root.glyph->bitmap;
  decoder->metrics = metrics;

  decoder->metrics_loaded   = 0;
  decoder->bitmap_allocated = 0;

  decoder->ebdt_start = face->ebdt_start;
  decoder->ebdt_size  = face->ebdt_size;

  decoder->eblc_base  = face->sbit_table;
  decoder->eblc_limit = face->sbit_table + face->sbit_table_size;

  /* now find the strike corresponding to the index */
  {
    FT_Byte*  p;

    if ( 8 + 48 * strike_index + 3 * 4 + 34 + 1 > face->sbit_table_size )
    {
      error = FT_Err_Invalid_File_Format;
      goto Exit;
    }

    p = decoder->eblc_base + 8 + 48 * strike_index;

    decoder->strike_index_array = FT_NEXT_ULONG( p );
    p                          += 4;
    decoder->strike_index_count = FT_NEXT_ULONG( p );
    p                          += 34;
    decoder->bit_depth          = *p;

    /* decoder->strike_index_array +                               */
    /*   8 * decoder->strike_index_count > face->sbit_table_size ? */
    if ( decoder->strike_index_array > face->sbit_table_size           ||
         decoder->strike_index_count >
           ( face->sbit_table_size - decoder->strike_index_array ) / 8 )
      error = FT_Err_Invalid_File_Format;
  }

Exit:
  return error;
}

static __forceinline void tt_sbit_decoder_done(TT_SBitDecoder decoder)
{
  FT_UNUSED( decoder );
}

static __forceinline void FT_Bitmap_Init(FT_Bitmap *abitmap)
{
  if ( abitmap )
    *abitmap = null_bitmap;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Error FT_Bitmap_Done(FT_Library library, FT_Bitmap *bitmap)
{
  FT_Memory  memory;

  if ( !library )
    return FT_Err_Invalid_Library_Handle;

  if ( !bitmap )
    return FT_Err_Invalid_Argument;

  memory = library->memory;

  FT_FREE( bitmap->buffer );
  *bitmap = null_bitmap;

  return FT_Err_Ok;
}

static __forceinline void ft_glyphslot_set_bitmap(FT_GlyphSlot slot, FT_Byte* const& buffer)
{
  sub_00000001409638B0( slot );

  slot->bitmap.buffer = buffer;

  FT_ASSERT( (slot->internal->flags & FT_GLYPH_OWN_BITMAP) == 0 );
}

// 0x000000014097D610
FT_Error sub_000000014097D610(TT_Face face, FT_ULong strike_index, FT_UInt glyph_index, FT_UInt load_flags, FT_Stream stream, FT_Bitmap *map, TT_SBit_MetricsRec *metrics)
{
  FT_Error  error = FT_Err_Ok;

  switch ( (FT_UInt)face->sbit_table_type )
  {
  case TT_SBIT_TABLE_TYPE_EBLC:
  case TT_SBIT_TABLE_TYPE_CBLC:
    {
      TT_SBitDecoderRec  decoder[1];

      error = tt_sbit_decoder_init( decoder, face, strike_index, metrics );
      if ( !error )
      {
        error = sub_000000014097CDB0(
                  decoder,
                  glyph_index,
                  0,
                  0,
                  0,
                  ( load_flags & FT_LOAD_BITMAP_METRICS_ONLY ) != 0 );
        tt_sbit_decoder_done( decoder );
      }
    }
    break;

  case TT_SBIT_TABLE_TYPE_SBIX:
    error = sub_000000014097D2C0(
              face,
              strike_index,
              glyph_index,
              stream,
              nullptr,
              metrics,
              0 );
    break;

  default:
    error = FT_Err_Unknown_File_Format;
    break;
  }

  /* Flatten color bitmaps if color was not requested. */
  if ( !error                                        &&
       !( load_flags & FT_LOAD_COLOR )               &&
       !( load_flags & FT_LOAD_BITMAP_METRICS_ONLY ) &&
       map->pixel_mode == FT_PIXEL_MODE_BGRA         )
  {
    FT_Bitmap   new_map;
    FT_Library  library = face->root.glyph->library;
    FT_Bitmap_Init( &new_map );

    /* Convert to 8bit grayscale. */
    error = sub_00000001409A1AE0( library, map, &new_map, 0 );
    if ( error )
      FT_Bitmap_Done( library, &new_map );
    else
    {
      map->pixel_mode = new_map.pixel_mode;
      map->pitch      = new_map.pitch;
      map->num_grays  = new_map.num_grays;

      ft_glyphslot_set_bitmap( face->root.glyph, new_map.buffer );
      face->root.glyph->internal->flags |= FT_GLYPH_OWN_BITMAP;
    }
  }

  return error;
}
