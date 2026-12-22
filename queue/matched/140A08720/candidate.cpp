// ft_var_load_hvvar from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftstream.c, src/base/ftutil.c),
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
#define TRUE   1
#define FT_MAKE_TAG( _x1, _x2, _x3, _x4 ) \
          (FT_Tag)                        \
          ( ( (FT_ULong)_x1 << 24 ) |     \
            ( (FT_ULong)_x2 << 16 ) |     \
            ( (FT_ULong)_x3 <<  8 ) |     \
              (FT_ULong)_x4         )
#define TTAG_VVAR  FT_MAKE_TAG( 'V', 'V', 'A', 'R' )
#define TTAG_HVAR  FT_MAKE_TAG( 'H', 'V', 'A', 'R' )
#define FT_STREAM_POS()           \
          FT_Stream_Pos( stream )
#define FT_READ_MACRO( func, type, var )        \
          ( var = (type)func( stream, &error ), \
            error != FT_Err_Ok )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_READ_USHORT( var )     FT_READ_MACRO( FT_Stream_ReadUShort, FT_UShort, var )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_STREAM_SKIP( distance )                              \
          FT_SET_ERROR( FT_Stream_Skip( stream,                 \
                                        (FT_Long)(distance) ) )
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
#define NULL  0
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_ALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_alloc( memory,          \
                                               (FT_Long)(size), \
                                               &error ) )
#define FT_MEM_NEW( ptr )                        \
          FT_MEM_ALLOC( ptr, sizeof ( *(ptr) ) )
#define FT_NEW( ptr )  FT_MEM_SET_ERROR( FT_MEM_NEW( ptr ) )
#define TT_FACE_FLAG_VAR_VADVANCE  ( 1 << 4 )
#define TT_FACE_FLAG_VAR_HADVANCE  ( 1 << 1 )

enum
{
  FT_Err_Ok = 0,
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
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Alloc_Func alloc;           /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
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
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef FT_UInt32 FT_Tag;
typedef unsigned short FT_UShort;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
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
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)( TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length );
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x2A0];     /* 0x000 */
  TT_Loader_GotoTableFunc goto_table; /* 0x2A0 */
  unsigned char  unk0x2A8[0x128];     /* 0x2A8 */
  GX_Blend blend;                     /* 0x3D0 */
  FT_UInt32 variation_support;        /* 0x3D8 */
  unsigned char  unk0x3DC[0xB4];      /* 0x3DC */
} TT_FaceRec;
typedef struct GX_ItemVarStoreRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} GX_ItemVarStoreRec, *GX_ItemVarStore;
typedef struct GX_DeltaSetIdxMapRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
} GX_DeltaSetIdxMapRec, *GX_DeltaSetIdxMap;
typedef struct GX_HVVarTableRec_
{
  GX_ItemVarStoreRec itemStore;  /* 0x000 */
  GX_DeltaSetIdxMapRec widthMap; /* 0x020 */
} GX_HVVarTableRec, *GX_HVVarTable;
typedef struct GX_BlendRec_
{
  unsigned char  unk0x000[0x40]; /* 0x000 */
  FT_Bool hvar_loaded;           /* 0x040 */
  FT_Bool hvar_checked;          /* 0x041 */
  unsigned char  unk0x042[0x6];  /* 0x042 */
  GX_HVVarTable hvar_table;      /* 0x048 */
  FT_Bool vvar_loaded;           /* 0x050 */
  FT_Bool vvar_checked;          /* 0x051 */
  unsigned char  unk0x052[0x6];  /* 0x052 */
  GX_HVVarTable vvar_table;      /* 0x058 */
  unsigned char  unk0x060[0x30]; /* 0x060 */
} GX_BlendRec;

// ft_var_load_item_variation_store
FT_Error sub_0000000140A07870(TT_Face face, FT_ULong offset, GX_ItemVarStore itemStore);   // 0x0000000140A07870
// ft_var_load_delta_set_index_mapping
FT_Error sub_0000000140A08410(TT_Face face, FT_ULong offset, GX_DeltaSetIdxMap map, GX_ItemVarStore itemStore);   // 0x0000000140A08410

static __forceinline FT_ULong FT_Stream_Pos(FT_Stream stream)
{
  return stream->pos;
}

static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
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
  *error = FT_Err_Invalid_Stream_Operation;

  return 0;
}

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
  FT_Error  error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {

      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  /* note that seeking to the first position after the file is valid */
  else if ( pos > stream->size )
  {

    error = FT_Err_Invalid_Stream_Operation;
  }

  if ( !error )
    stream->pos = pos;

  return error;
}

static __forceinline FT_Error FT_Stream_Skip(FT_Stream stream, FT_Long distance)
{
  if ( distance < 0 )
    return FT_Err_Invalid_Stream_Operation;

  return FT_Stream_Seek( stream, stream->pos + (FT_ULong)distance );
}

static __forceinline FT_ULong FT_Stream_ReadULong(FT_Stream stream, FT_Error* error)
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
  *error = FT_Err_Invalid_Stream_Operation;

  return 0;
}

static __forceinline FT_Pointer ft_mem_qalloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error = FT_Err_Ok;
  FT_Pointer  block = NULL;

  if ( size > 0 )
  {
    block = memory->alloc( memory, size );
    if ( !block )
      error = FT_Err_Out_Of_Memory;
  }
  else if ( size < 0 )
  {
    /* may help catch/prevent security issues */
    error = FT_Err_Invalid_Argument;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

// 0x0000000140A08720
FT_Error sub_0000000140A08720(TT_Face face, FT_Bool vertical)
{
  FT_Stream  stream = FT_FACE_STREAM( face );
  FT_Memory  memory = stream->memory;

  GX_Blend  blend = face->blend;

  GX_HVVarTable  table;

  FT_Error   error;
  FT_UShort  majorVersion;
  FT_ULong   table_len;
  FT_ULong   table_offset;
  FT_ULong   store_offset;
  FT_ULong   widthMap_offset;

  if ( vertical )
  {
    blend->vvar_loaded = TRUE;

    error = face->goto_table( face, TTAG_VVAR, stream, &table_len );
  }
  else
  {
    blend->hvar_loaded = TRUE;

    error = face->goto_table( face, TTAG_HVAR, stream, &table_len );
  }

  if ( error )
  {
    goto Exit;
  }

  table_offset = FT_STREAM_POS();

  /* skip minor version */
  if ( FT_READ_USHORT( majorVersion ) ||
       FT_STREAM_SKIP( 2 )            )
    goto Exit;

  if ( majorVersion != 1 )
  {
    error = FT_Err_Invalid_Table;
    goto Exit;
  }

  if ( FT_READ_ULONG( store_offset )    ||
       FT_READ_ULONG( widthMap_offset ) )
    goto Exit;

  if ( vertical )
  {
    if ( FT_NEW( blend->vvar_table ) )
      goto Exit;
    table = blend->vvar_table;
  }
  else
  {
    if ( FT_NEW( blend->hvar_table ) )
      goto Exit;
    table = blend->hvar_table;
  }

  error = sub_0000000140A07870(
            face,
            table_offset + store_offset,
            &table->itemStore );
  if ( error )
    goto Exit;

  if ( widthMap_offset )
  {
    error = sub_0000000140A08410(
              face,
              table_offset + widthMap_offset,
              &table->widthMap,
              &table->itemStore );
    if ( error )
      goto Exit;
  }

  error = FT_Err_Ok;

Exit:
  if ( !error )
  {
    if ( vertical )
    {
      blend->vvar_checked = TRUE;

      /* FreeType doesn't provide functions to quickly retrieve    */
      /* TSB, BSB, or VORG values; we thus don't have to implement */
      /* support for those three item variation stores.            */

      face->variation_support |= TT_FACE_FLAG_VAR_VADVANCE;
    }
    else
    {
      blend->hvar_checked = TRUE;

      /* FreeType doesn't provide functions to quickly retrieve */
      /* LSB or RSB values; we thus don't have to implement     */
      /* support for those two item variation stores.           */

      face->variation_support |= TT_FACE_FLAG_VAR_HADVANCE;
    }
  }

  return error;
}
