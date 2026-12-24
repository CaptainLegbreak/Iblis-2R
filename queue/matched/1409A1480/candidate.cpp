// tt_face_load_loca from the published source of FreeType 2.9.1 (src/truetype/ttpload.c, src/base/ftstream.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_MAKE_TAG( _x1, _x2, _x3, _x4 ) \
          (FT_Tag)                        \
          ( ( (FT_ULong)_x1 << 24 ) |     \
            ( (FT_ULong)_x2 << 16 ) |     \
            ( (FT_ULong)_x3 <<  8 ) |     \
              (FT_ULong)_x4         )
#define TTAG_glyf  FT_MAKE_TAG( 'g', 'l', 'y', 'f' )
#define TTAG_loca  FT_MAKE_TAG( 'l', 'o', 'c', 'a' )
#define FT_ERROR_BASE( x )    ( (x) & 0xFF )
#define FT_ERR_EQ( x, e )                                        \
          ( FT_ERROR_BASE( x ) == FT_ERROR_BASE( FT_ERR( e ) ) )
#define FT_ERR( e )  FT_Err_ ## e
#define FT_THROW( e )  FT_ERR( e )
#define FT_STREAM_POS()  FT_Stream_Pos( stream )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_DEBUG_INNER( exp )       (exp)
#define NULL  0
#define FT_FRAME_EXTRACT( size, bytes )                                       \
          FT_SET_ERROR(                                                       \
            FT_DEBUG_INNER( FT_Stream_ExtractFrame( stream,                   \
                                                    (FT_ULong)(size),         \
                                                    (FT_Byte**)&(bytes) ) ) )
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
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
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
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_File_Format = 3,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Table_Missing = 0x8e,
  FT_Err_Locations_Missing = 0x90
};

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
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
typedef unsigned char FT_Byte;
typedef FT_UInt32 FT_Tag;
typedef unsigned int FT_UInt;
typedef signed int FT_Int;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned char FT_Bool;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct TT_TableRec_
{
  FT_ULong Tag;                       /* 0x000 */
  FT_ULong CheckSum;                  /* 0x004 */
  FT_ULong Offset;                    /* 0x008 */
  FT_ULong Length;                    /* 0x00C */
} TT_TableRec, *TT_Table;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)( TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length );
// TT_FaceRec, with root (FT_FaceRec) and header (TT_Header) cut down to num_glyphs and Index_To_Loc_Format
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x10];      /* 0x000 */
  FT_Long root_num_glyphs;            /* 0x010 root.num_glyphs */
  unsigned char  unk0x014[0xE0];      /* 0x014 */
  FT_UShort num_tables;               /* 0x0F4 */
  unsigned char  unk0x0F6[0x2];       /* 0x0F6 */
  TT_Table dir_tables;                /* 0x0F8 */
  unsigned char  unk0x100[0x32];      /* 0x100 */
  FT_Short header_Index_To_Loc_Format; /* 0x132 header.Index_To_Loc_Format */
  unsigned char  unk0x134[0x16C];     /* 0x134 */
  TT_Loader_GotoTableFunc goto_table; /* 0x2A0 */
  unsigned char  unk0x2A8[0x118];     /* 0x2A8 */
  FT_ULong glyf_len;                  /* 0x3C0 */
  FT_ULong glyf_offset;               /* 0x3C4 */
  unsigned char  unk0x3C8[0x2C];      /* 0x3C8 */
  FT_ULong num_locations;             /* 0x3F4 */
  FT_Byte* glyph_locations;           /* 0x3F8 */
} TT_FaceRec;

// FT_Stream_EnterFrame
FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0
// iblis: differs FreeType prototype; this unit spells the record types its own way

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

static __forceinline FT_ULong FT_Stream_Pos(FT_Stream stream)
{
  return stream->pos;
}

// 0x00000001409A1480
FT_Error sub_00000001409A1480(TT_Face face, FT_Stream stream)
{
  FT_Error  error;
  FT_ULong  table_len;
  FT_Int    shift;


  /* we need the size of the `glyf' table for malformed `loca' tables */
  error = face->goto_table( face, TTAG_glyf, stream, &face->glyf_len );

  /* it is possible that a font doesn't have a glyf table at all */
  /* or its size is zero                                         */
  if ( FT_ERR_EQ( error, Table_Missing ) )
  {
    face->glyf_len    = 0;
    face->glyf_offset = 0;
  }
  else if ( error )
    goto Exit;
  else
  {
    face->glyf_offset = FT_STREAM_POS();
  }

  error = face->goto_table( face, TTAG_loca, stream, &table_len );
  if ( error )
  {
    error = FT_THROW( Locations_Missing );
    goto Exit;
  }

  if ( face->header_Index_To_Loc_Format != 0 )
  {
    shift = 2;

    if ( table_len >= 0x40000L )
    {
      table_len = 0x3FFFFL;
    }
    face->num_locations = table_len >> shift;
  }
  else
  {
    shift = 1;

    if ( table_len >= 0x20000L )
    {
      table_len = 0x1FFFFL;
    }
    face->num_locations = table_len >> shift;
  }

  if ( face->num_locations != (FT_ULong)face->root_num_glyphs + 1 )
  {
    /* we only handle the case where `maxp' gives a larger value */
    if ( face->num_locations <= (FT_ULong)face->root_num_glyphs )
    {
      FT_ULong  new_loca_len =
                  ( (FT_ULong)face->root_num_glyphs + 1 ) << shift;

      TT_Table  entry = face->dir_tables;
      TT_Table  limit = entry + face->num_tables;

      FT_Long  pos   = (FT_Long)FT_STREAM_POS();
      FT_Long  dist  = 0x7FFFFFFFL;
      FT_Bool  found = 0;


      /* compute the distance to next table in font file */
      for ( ; entry < limit; entry++ )
      {
        FT_Long  diff = (FT_Long)entry->Offset - pos;


        if ( diff > 0 && diff < dist )
        {
          dist  = diff;
          found = 1;
        }
      }

      if ( !found )
      {
        /* `loca' is the last table */
        dist = (FT_Long)stream->size - pos;
      }

      if ( new_loca_len <= (FT_ULong)dist )
      {
        face->num_locations = (FT_ULong)face->root_num_glyphs + 1;
        table_len           = new_loca_len;
      }
      else
      {
        face->root_num_glyphs = face->num_locations
                                  ? (FT_Long)face->num_locations - 1 : 0;
      }
    }
  }

  /*
   * Extract the frame.  We don't need to decompress it since
   * we are able to parse it directly.
   */
  if ( FT_FRAME_EXTRACT( table_len, face->glyph_locations ) )
    goto Exit;

Exit:
  return error;
}
