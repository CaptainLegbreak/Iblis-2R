// tt_face_get_metrics from the published source of FreeType 2.9.1 (src/sfnt/ttmtx.c, src/base/ftstream.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2006-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_READ_MACRO( func, type, var )        \
          ( var = (type)func( stream, &error ), \
            error != FT_Err_Ok )
#define FT_READ_USHORT( var )     FT_READ_MACRO( FT_Stream_ReadUShort, FT_UShort, var )
#define FT_READ_SHORT( var )      FT_READ_MACRO( FT_Stream_ReadUShort, FT_Short, var )
#define FT_FACE( x )          ( (FT_Face)(x) )

typedef unsigned short FT_UInt16;
typedef struct FT_StreamRec_* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );
typedef struct FT_StreamRec_
{
  unsigned char* base;           /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Stream_IoFunc read;         /* 0x020 */
  unsigned char  unk0x028[0x20]; /* 0x028 */
} FT_StreamRec;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x18]; /* 0x088 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_SizeRec_  FT_SizeRec;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x22]; /* 0x000 */
  FT_UShort number_Of_HMetrics;  /* 0x022 */
  unsigned char  unk0x024[0x14]; /* 0x024 */
} TT_HoriHeader;
typedef struct TT_VertHeader_
{
  unsigned char  unk0x000[0x38]; /* 0x000 */
} TT_VertHeader;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x60];  /* 0x0D8 */
  TT_HoriHeader horizontal;       /* 0x138 */
  unsigned char  unk0x170[0x28];  /* 0x170 */
  TT_VertHeader vertical;         /* 0x198 */
  unsigned char  unk0x1D0[0x118]; /* 0x1D0 */
  void* var;                      /* 0x2E8 */
  unsigned char  unk0x2F0[0xFC];  /* 0x2F0 */
  FT_ULong horz_metrics_size;     /* 0x3EC */
  FT_ULong vert_metrics_size;     /* 0x3F0 */
  unsigned char  unk0x3F4[0x8C];  /* 0x3F4 */
  FT_ULong horz_metrics_offset;   /* 0x480 */
  FT_ULong vert_metrics_offset;   /* 0x484 */
  unsigned char  unk0x488[0x8];   /* 0x488 */
} TT_FaceRec;
typedef FT_Error (*FT_HAdvance_Adjust_Func)( FT_Face face, FT_UInt gindex, FT_Int *avalue );
typedef FT_Error (*FT_LSB_Adjust_Func)( FT_Face face, FT_UInt gindex, FT_Int *avalue );
typedef FT_Error (*FT_VAdvance_Adjust_Func)( FT_Face face, FT_UInt gindex, FT_Int *avalue );
typedef FT_Error (*FT_TSB_Adjust_Func)( FT_Face face, FT_UInt gindex, FT_Int *avalue );
typedef struct FT_Service_MetricsVariationsRec_ const * FT_Service_MetricsVariations ;
struct FT_Service_MetricsVariationsRec_
{
  FT_HAdvance_Adjust_Func hadvance_adjust; /* 0x000 */
  FT_LSB_Adjust_Func lsb_adjust;           /* 0x008 */
  unsigned char  unk0x010[0x8];            /* 0x010 */
  FT_VAdvance_Adjust_Func vadvance_adjust; /* 0x018 */
  FT_TSB_Adjust_Func tsb_adjust;           /* 0x020 */
  unsigned char  unk0x028[0x18];           /* 0x028 */
};

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Stream_Operation = 0x55
};

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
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

static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
{
    FT_Byte reads[2];
    FT_Byte* p = 0;
    FT_UShort result = 0;
    do { } while ( 0 );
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
        result = ( (unsigned short)( p += 2, ( (FT_UInt16)(( ( (FT_UInt16)(( ((const FT_Byte*)(p - 2))[(0)] )) ) << (8) ) | ( ( (FT_UInt16)(( ((const FT_Byte*)(p - 2))[(1)] )) ) << (0) )) ) ) );
    }
    else
      goto Fail;
    stream->pos += 2;
    return result;
  Fail:
    *error = FT_Err_Invalid_Stream_Operation;
    do { } while ( 0 );
    return 0;
  }

// 0x00000001409EDB00
void sub_00000001409EDB00(TT_Face face, FT_Bool vertical, FT_UInt gindex, FT_Short *abearing, FT_UShort *aadvance)
{
  FT_Error        error;
  FT_Stream       stream = face->root.stream;
  TT_HoriHeader*  header;
  FT_ULong        table_pos, table_size, table_end;
  FT_UShort       k;

  FT_Service_MetricsVariations  var =
    (FT_Service_MetricsVariations)face->var;

  if ( vertical )
  {
    void*  v = &face->vertical;

    header     = (TT_HoriHeader*)v;
    table_pos  = face->vert_metrics_offset;
    table_size = face->vert_metrics_size;
  }
  else
  {
    header     = &face->horizontal;
    table_pos  = face->horz_metrics_offset;
    table_size = face->horz_metrics_size;
  }

  table_end = table_pos + table_size;

  k = header->number_Of_HMetrics;

  if ( k > 0 )
  {
    if ( gindex < (FT_UInt)k )
    {
      table_pos += 4 * gindex;
      if ( table_pos + 4 > table_end )
        goto NoData;

      if ( FT_STREAM_SEEK( table_pos ) ||
           FT_READ_USHORT( *aadvance ) ||
           FT_READ_SHORT( *abearing )  )
        goto NoData;
    }
    else
    {
      table_pos += 4 * ( k - 1 );
      if ( table_pos + 4 > table_end )
        goto NoData;

      if ( FT_STREAM_SEEK( table_pos ) ||
           FT_READ_USHORT( *aadvance ) )
        goto NoData;

      table_pos += 4 + 2 * ( gindex - k );
      if ( table_pos + 2 > table_end )
        *abearing = 0;
      else
      {
        if ( !FT_STREAM_SEEK( table_pos ) )
          (void)FT_READ_SHORT( *abearing );
      }
    }
  }
  else
  {
  NoData:
    *abearing = 0;
    *aadvance = 0;
  }

  if ( var )
  {
    FT_Face  f = FT_FACE( face );
    FT_Int   a = (FT_Int)*aadvance;
    FT_Int   b = (FT_Int)*abearing;

    if ( vertical )
    {
      if ( var->vadvance_adjust )
        var->vadvance_adjust( f, gindex, &a );
      if ( var->tsb_adjust )
        var->tsb_adjust( f, gindex, &b );
    }
    else
    {
      if ( var->hadvance_adjust )
        var->hadvance_adjust( f, gindex, &a );
      if ( var->lsb_adjust )
        var->lsb_adjust( f, gindex, &b );
    }

    *aadvance = (FT_UShort)a;
    *abearing = (FT_Short)b;
  }
}
