// TT_Load_Composite_Glyph from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/base/ftstream.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define ARGS_ARE_WORDS             0x0001
#define WE_HAVE_A_SCALE            0x0008
#define WE_HAVE_AN_XY_SCALE        0x0040
#define WE_HAVE_A_2X2              0x0080
#define ARGS_ARE_XY_VALUES         0x0002
#define FT_INT16( x )   ( (FT_Int16)(x)  )
#define FT_PEEK_SHORT( p )  FT_INT16( FT_BYTE_U16( p, 0, 8 ) | \
                                      FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_SHORT( buffer )                                   \
          ( (short)( buffer += 2, FT_PEEK_SHORT( buffer - 2 ) ) )
#define FT_NEXT_CHAR( buffer )       \
          ( (signed char)*buffer++ )
#define FT_NEXT_BYTE( buffer )         \
          ( (unsigned char)*buffer++ )
#define MORE_COMPONENTS            0x0020
#define FT_STREAM_POS()           \
          FT_Stream_Pos( stream )

typedef signed short FT_Int16;
typedef unsigned short FT_UInt16;
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x28]; /* 0x010 */
  unsigned char* cursor;         /* 0x038 */
  unsigned char* limit;          /* 0x040 */
} FT_StreamRec;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_Matrix_
{
  FT_Fixed xx, xy; /* 0x000 */
  FT_Fixed yx, yy; /* 0x008 */
} FT_Matrix;
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_SubGlyphRec_
{
  FT_Int index;                 /* 0x000 */
  FT_UShort flags;              /* 0x004 */
  unsigned char  unk0x006[0x2]; /* 0x006 */
  FT_Int arg1;                  /* 0x008 */
  FT_Int arg2;                  /* 0x00C */
  FT_Matrix transform;          /* 0x010 */
} FT_SubGlyphRec;
typedef struct FT_GlyphLoadRec_
{
  unsigned char  unk0x000[0x38]; /* 0x000 */
  FT_UInt num_subglyphs;         /* 0x038 */
  unsigned char  unk0x03C[0x4];  /* 0x03C */
  FT_SubGlyph subglyphs;         /* 0x040 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  unsigned char  unk0x000[0x60]; /* 0x000 */
  FT_GlyphLoadRec current;       /* 0x060 */
  unsigned char  unk0x0A8[0x8];  /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct TT_LoaderRec_* TT_Loader;
typedef struct TT_LoaderRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_GlyphLoader gloader;        /* 0x018 */
  unsigned char  unk0x020[0x8];  /* 0x020 */
  FT_Stream stream;              /* 0x028 */
  unsigned char  unk0x030[0xC8]; /* 0x030 */
  FT_ULong ins_pos;              /* 0x0F8 */
  unsigned char  unk0x0FC[0x24]; /* 0x0FC */
  FT_Byte* cursor;               /* 0x120 */
  FT_Byte* limit;                /* 0x128 */
  unsigned char  unk0x130[0x10]; /* 0x130 */
} TT_LoaderRec;

enum
{
  FT_Err_Invalid_Composite = 0x15
};

// FT_GlyphLoader_CheckSubGlyphs
FT_Error sub_00000001409D6040(FT_GlyphLoader loader, FT_UInt n_subs);   // 0x00000001409D6040

static __forceinline FT_ULong FT_Stream_Pos(FT_Stream stream)
{
    return stream->pos;
  }

// 0x0000000140A049F0
FT_Error sub_0000000140A049F0(TT_Loader loader)
{
  FT_Error        error;
  FT_Byte*        p       = loader->cursor;
  FT_Byte*        limit   = loader->limit;
  FT_GlyphLoader  gloader = loader->gloader;
  FT_SubGlyph     subglyph;
  FT_UInt         num_subglyphs;

  num_subglyphs = 0;

  do
  {
    FT_Fixed  xx, xy, yy, yx;
    FT_UInt   count;

    /* check that we can load a new subglyph */
    error = sub_00000001409D6040( gloader, num_subglyphs + 1 );
    if ( error )
      goto Fail;

    /* check space */
    if ( p + 4 > limit )
      goto Invalid_Composite;

    subglyph = gloader->current.subglyphs + num_subglyphs;

    subglyph->arg1 = subglyph->arg2 = 0;

    subglyph->flags = FT_NEXT_USHORT( p );
    subglyph->index = FT_NEXT_USHORT( p );

    /* check space */
    count = 2;
    if ( subglyph->flags & ARGS_ARE_WORDS )
      count += 2;
    if ( subglyph->flags & WE_HAVE_A_SCALE )
      count += 2;
    else if ( subglyph->flags & WE_HAVE_AN_XY_SCALE )
      count += 4;
    else if ( subglyph->flags & WE_HAVE_A_2X2 )
      count += 8;

    if ( p + count > limit )
      goto Invalid_Composite;

    /* read arguments */
    if ( subglyph->flags & ARGS_ARE_XY_VALUES )
    {
      if ( subglyph->flags & ARGS_ARE_WORDS )
      {
        subglyph->arg1 = FT_NEXT_SHORT( p );
        subglyph->arg2 = FT_NEXT_SHORT( p );
      }
      else
      {
        subglyph->arg1 = FT_NEXT_CHAR( p );
        subglyph->arg2 = FT_NEXT_CHAR( p );
      }
    }
    else
    {
      if ( subglyph->flags & ARGS_ARE_WORDS )
      {
        subglyph->arg1 = (FT_Int)FT_NEXT_USHORT( p );
        subglyph->arg2 = (FT_Int)FT_NEXT_USHORT( p );
      }
      else
      {
        subglyph->arg1 = (FT_Int)FT_NEXT_BYTE( p );
        subglyph->arg2 = (FT_Int)FT_NEXT_BYTE( p );
      }
    }

    /* read transform */
    xx = yy = 0x10000L;
    xy = yx = 0;

    if ( subglyph->flags & WE_HAVE_A_SCALE )
    {
      xx = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
      yy = xx;
    }
    else if ( subglyph->flags & WE_HAVE_AN_XY_SCALE )
    {
      xx = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
      yy = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
    }
    else if ( subglyph->flags & WE_HAVE_A_2X2 )
    {
      xx = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
      yx = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
      xy = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
      yy = (FT_Fixed)FT_NEXT_SHORT( p ) * 4;
    }

    subglyph->transform.xx = xx;
    subglyph->transform.xy = xy;
    subglyph->transform.yx = yx;
    subglyph->transform.yy = yy;

    num_subglyphs++;

  } while ( subglyph->flags & MORE_COMPONENTS );

  gloader->current.num_subglyphs = num_subglyphs;

  {
    FT_Stream  stream = loader->stream;

    /* we must undo the FT_FRAME_ENTER in order to point */
    /* to the composite instructions, if we find some.   */
    /* We will process them later.                       */
    /*                                                   */
    loader->ins_pos = (FT_ULong)( FT_STREAM_POS() +
                                  p - limit );
  }

  loader->cursor = p;

Fail:
  return error;

Invalid_Composite:
  error = FT_Err_Invalid_Composite;
  goto Fail;
}
