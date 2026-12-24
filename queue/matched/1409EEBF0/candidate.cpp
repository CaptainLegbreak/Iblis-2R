// tt_face_load_strike_metrics from the published source of FreeType 2.9.1
// (src/sfnt/ttsbit.c, src/base/ftstream.c), with record types cut down to the
// fields used here.  This is FreeType's own code, not a reconstruction.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2013 by Google, Inc. (Google Author(s): Behdad Esfahbod).
// This file is part of the FreeType project, and may only be used, modified,
// and distributed under the terms of the FreeType project license.

#define FT_UNUSED( arg )  ( (void)(arg) )

typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef signed long FT_Pos;
typedef int FT_Error;
typedef unsigned __int64 FT_UInt64;

enum
{
  FT_Err_Ok = 0,
  FT_Err_Unknown_File_Format = 2,
  FT_Err_Invalid_File_Format = 3,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55
};

typedef enum TT_SbitTableType_
{
  TT_SBIT_TABLE_TYPE_NONE = 0,
  TT_SBIT_TABLE_TYPE_EBLC,
  TT_SBIT_TABLE_TYPE_CBLC,
  TT_SBIT_TABLE_TYPE_SBIX,
  TT_SBIT_TABLE_TYPE_MAX
} TT_SbitTableType;

typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef struct FT_MemoryRec_
{
  unsigned char unk0x000[0x10];
  FT_Free_Func free;                    /* 0x10 */
  unsigned char unk0x018[0x8];
} FT_MemoryRec;

struct FT_StreamRec;
typedef FT_StreamRec* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset,
                                          unsigned char* buffer, unsigned long count);
struct FT_StreamRec
{
  FT_Byte* base;                        /* 0x00 */
  FT_ULong size;                        /* 0x08 */
  FT_ULong pos;                         /* 0x0C */
  void* descriptor;                     /* 0x10 */
  void* pathname;                       /* 0x18 */
  FT_Stream_IoFunc read;                /* 0x20 */
  void* close;                          /* 0x28 */
  FT_Memory memory;                     /* 0x30 */
  FT_Byte* cursor;                      /* 0x38 */
  FT_Byte* limit;                       /* 0x40 */
};

typedef struct FT_FaceRec_
{
  unsigned char unk0x000[0x28];
  FT_Int num_fixed_sizes;               /* 0x28 */
  unsigned char unk0x02C[0x74];
  FT_Stream stream;                     /* 0xA0 */
} FT_FaceRec;

typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;                     /* 0x00 */
  FT_UShort y_ppem;                     /* 0x02 */
  FT_Fixed x_scale;                     /* 0x04 */
  FT_Fixed y_scale;                     /* 0x08 */
  FT_Pos ascender;                      /* 0x0C */
  FT_Pos descender;                     /* 0x10 */
  FT_Pos height;                        /* 0x14 */
  FT_Pos max_advance;                   /* 0x18 */
} FT_Size_Metrics;

typedef struct TT_Header_
{
  unsigned char unk0x000[0x12];
  FT_UShort Units_Per_EM;               /* 0x12 */
  unsigned char unk0x014[0x24];
} TT_Header;

typedef struct TT_HoriHeader_
{
  unsigned char unk0x000[0x4];
  FT_Short Ascender;                    /* 0x04 */
  FT_Short Descender;                   /* 0x06 */
  FT_Short Line_Gap;                    /* 0x08 */
  FT_UShort advance_Width_Max;          /* 0x0A */
  unsigned char unk0x00C[0x2C];
} TT_HoriHeader;

struct TT_FaceRec_;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                      /* 0x000 */
  unsigned char unk0x0A8[0x58];
  TT_Header header;                     /* 0x100 */
  TT_HoriHeader horizontal;             /* 0x138 */
  unsigned char unk0x170[0x2B0];
  FT_Byte* sbit_table;                  /* 0x420 */
  FT_ULong sbit_table_size;             /* 0x428 */
  TT_SbitTableType sbit_table_type;     /* 0x42C */
  FT_UInt sbit_num_strikes;             /* 0x430 */
  unsigned char unk0x434[0x4];
  FT_UInt* sbit_strike_map;             /* 0x438 */
  unsigned char unk0x440[0x48];
  FT_ULong ebdt_start;                  /* 0x488 */
  FT_ULong ebdt_size;                   /* 0x48C */
} TT_FaceRec;

FT_Error sub_00000001409D96F0(FT_Stream stream, FT_ULong count);   // 0x00000001409D96F0

#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  do {                                   \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  } while ( 0 )
#define NEG_LONG( a ) (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )

// FT_MulDiv
// 0x00000001409D57E0
static __declspec(noinline) FT_Long sub_00000001409D57E0(FT_Long a_, FT_Long b_, FT_Long c_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

// FT_MulDiv, inlined by the compiler for the scale calculations
static __forceinline FT_Long FT_MulDiv( FT_Long a_, FT_Long b_, FT_Long c_ )
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

// FreeType FT_Stream_Seek (ftstream.c)
static __forceinline FT_Error FT_Stream_Seek( FT_Stream stream, FT_ULong pos )
{
  FT_Error error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {
      do { } while ( 0 );
      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  else if ( pos > stream->size )
  {
    do { } while ( 0 );
    error = FT_Err_Invalid_Stream_Operation;
  }
  if ( !error )
    stream->pos = pos;
  return error;
}

#define FT_SET_ERROR( expression ) ( ( error = (expression) ) != 0 )
#define FT_STREAM_SEEK( position ) FT_SET_ERROR( FT_Stream_Seek( stream, (FT_ULong)(position) ) )
#define FT_FRAME_ENTER( size ) FT_SET_ERROR( sub_00000001409D96F0( stream, (FT_ULong)(size) ) )

// FreeType FT_Stream_GetUShort (ftstream.c)
static __forceinline FT_UShort FT_Stream_GetUShort( FT_Stream stream )
{
  FT_Byte* p = stream->cursor;
  FT_UShort result = 0;

  if ( p + 1 < stream->limit )
  {
    p += 2;
    result = (FT_UShort)( ( p[-2] << 8 ) | p[-1] );
  }
  stream->cursor = p;
  return result;
}
#define FT_GET_USHORT() FT_Stream_GetUShort( stream )

// FreeType FT_Stream_ExitFrame (ftstream.c)
#define FT_MEM_FREE( ptr )                         \
          do {                                     \
            if ( stream->base )                    \
              memory->free( memory, stream->base );\
            stream->base = 0;                      \
          } while ( 0 )

static __forceinline void FT_Stream_ExitFrame( FT_Stream stream )
{
  if ( stream->read )
  {
    FT_Memory memory = stream->memory;

    FT_MEM_FREE( stream->base );
  }
  stream->cursor = 0;
  stream->limit = 0;
}
#define FT_FRAME_EXIT() FT_Stream_ExitFrame( stream )

#define FT_PEEK_ULONG( p )                                            \
          ( (FT_ULong)( ( (const FT_Byte*)(p) )[0] << 24 ) |          \
            ( (FT_ULong)( ( (const FT_Byte*)(p) )[1] << 16 ) ) |      \
            ( (FT_ULong)( ( (const FT_Byte*)(p) )[2] <<  8 ) ) |      \
              (FT_ULong)( ( (const FT_Byte*)(p) )[3] ) )
#define FT_NEXT_ULONG( p )  ( (p) += 4, FT_PEEK_ULONG( (p) - 4 ) )

// 0x00000001409EEBF0
FT_Error sub_00000001409EEBF0( TT_Face face,
                               FT_ULong strike_index,
                               FT_Size_Metrics* metrics )
{
  // we have to test for the existence of `sbit_strike_map'
  // because the function gets also used at the very beginning
  // to construct `sbit_strike_map' itself
  if ( face->sbit_strike_map )
  {
    if ( strike_index >= (FT_ULong)face->root.num_fixed_sizes )
      return FT_Err_Invalid_Argument;

    // map to real index
    strike_index = face->sbit_strike_map[strike_index];
  }
  else
  {
    if ( strike_index >= (FT_ULong)face->sbit_num_strikes )
      return FT_Err_Invalid_Argument;
  }

  switch ( (FT_UInt)face->sbit_table_type )
  {
  case TT_SBIT_TABLE_TYPE_EBLC:
  case TT_SBIT_TABLE_TYPE_CBLC:
    {
      FT_Byte*  strike;
      FT_Char   max_before_bl;
      FT_Char   min_after_bl;

      strike = face->sbit_table + 8 + strike_index * 48;

      metrics->x_ppem = (FT_UShort)strike[44];
      metrics->y_ppem = (FT_UShort)strike[45];

      metrics->ascender  = (FT_Char)strike[16] * 64;  // hori.ascender
      metrics->descender = (FT_Char)strike[17] * 64;  // hori.descender

      // Due to fuzzy wording in the EBLC documentation, we find both
      // positive and negative values for `descender'.  Additionally,
      // many fonts have both `ascender' and `descender' set to zero
      // (which is definitely wrong).  MS Windows simply ignores all
      // those values...  For these reasons we apply some heuristics
      // to get a reasonable, non-zero value for the height.
      max_before_bl = (FT_Char)strike[24];
      min_after_bl  = (FT_Char)strike[25];

      if ( metrics->descender > 0 )
      {
        // compare sign of descender with `min_after_bl'
        if ( min_after_bl < 0 )
          metrics->descender = -metrics->descender;
      }
      else if ( metrics->descender == 0 )
      {
        if ( metrics->ascender == 0 )
        {
          // sanitize buggy ascender and descender values
          if ( max_before_bl || min_after_bl )
          {
            metrics->ascender  = max_before_bl * 64;
            metrics->descender = min_after_bl * 64;
          }
          else
          {
            metrics->ascender  = metrics->y_ppem * 64;
            metrics->descender = 0;
          }
        }
      }

      metrics->height = metrics->ascender - metrics->descender;
      if ( metrics->height == 0 )
      {
        metrics->height    = metrics->y_ppem * 64;
        metrics->descender = metrics->ascender - metrics->height;
      }

      metrics->max_advance = ( (FT_Char)strike[22] + // min_origin_SB
                               strike[18] +          // max_width
                               (FT_Char)strike[23]   // min_advance_SB
                             ) * 64;

      // set the scale values (in 16.16 units) so advances
      // from the hmtx and vmtx table are scaled correctly
      metrics->x_scale = FT_MulDiv( metrics->x_ppem,
                                      64 * 0x10000,
                                      face->header.Units_Per_EM );
      metrics->y_scale = FT_MulDiv( metrics->y_ppem,
                                      64 * 0x10000,
                                      face->header.Units_Per_EM );
      return FT_Err_Ok;
    }

  case TT_SBIT_TABLE_TYPE_SBIX:
    {
      FT_Stream       stream = face->root.stream;
      FT_UInt         offset;
      FT_UShort       upem, ppem, resolution;
      TT_HoriHeader*  hori;
      FT_Pos          ppem_; // to reduce casts

      FT_Error  error;
      FT_Byte*  p;

      p      = face->sbit_table + 8 + 4 * strike_index;
      offset = FT_NEXT_ULONG( p );

      if ( offset + 4 > face->ebdt_size )
        return FT_Err_Invalid_File_Format;

      if ( FT_STREAM_SEEK( face->ebdt_start + offset ) ||
           FT_FRAME_ENTER( 4 )                         )
        return error;

      ppem       = FT_GET_USHORT();
      resolution = FT_GET_USHORT();

      FT_UNUSED( resolution ); // What to do with this?

      FT_FRAME_EXIT();

      upem = face->header.Units_Per_EM;
      hori = &face->horizontal;

      metrics->x_ppem = ppem;
      metrics->y_ppem = ppem;

      ppem_ = (FT_Pos)ppem;
      metrics->ascender =
        sub_00000001409D57E0( hori->Ascender, ppem_ * 64, upem );
      metrics->descender =
        sub_00000001409D57E0( hori->Descender, ppem_ * 64, upem );
      metrics->height =
        sub_00000001409D57E0( hori->Ascender - hori->Descender + hori->Line_Gap,
                              ppem_ * 64, upem );
      metrics->max_advance =
        sub_00000001409D57E0( hori->advance_Width_Max, ppem_ * 64, upem );

      // set the scale values (in 16.16 units) so advances
      // from the hmtx and vmtx table are scaled correctly
      metrics->x_scale = FT_MulDiv( metrics->x_ppem,
                                      64 * 0x10000,
                                      face->header.Units_Per_EM );
      metrics->y_scale = FT_MulDiv( metrics->y_ppem,
                                      64 * 0x10000,
                                      face->header.Units_Per_EM );

      return error;
    }

  default:
    return FT_Err_Unknown_File_Format;
  }
}
