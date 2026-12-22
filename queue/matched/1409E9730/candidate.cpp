// tt_cmap4_char_index from the published source of FreeType 2.9.1 (src/sfnt/ttcmap.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define TT_CMAP_FLAG_UNSORTED     1
#define FT_TYPEOF( type )
#define FT_PAD_FLOOR( x, n )  ( (x) & ~FT_TYPEOF( x )( (n) - 1 ) )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define TT_PEEK_USHORT  FT_PEEK_USHORT
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define TT_NEXT_USHORT  FT_NEXT_USHORT
#define FT_INT16( x )   ( (FT_Int16)(x)  )
#define FT_PEEK_SHORT( p )  FT_INT16( FT_BYTE_U16( p, 0, 8 ) | \
                                      FT_BYTE_U16( p, 1, 0 ) )
#define TT_PEEK_SHORT   FT_PEEK_SHORT

typedef signed short FT_Int16;
typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_CharMapRec_* FT_CharMap;
typedef struct FT_CharMapRec_
{
  FT_Face face;                 /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
} FT_CharMapRec;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Long num_glyphs;            /* 0x010 */
  unsigned char  unk0x014[0x74]; /* 0x014 */
  FT_CharMap charmap;            /* 0x088 */
  unsigned char  unk0x090[0x48]; /* 0x090 */
} FT_FaceRec;
typedef struct FT_CMapRec_
{
  FT_CharMapRec charmap;        /* 0x000 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
} FT_CMapRec;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x1B8]; /* 0x0D8 */
  FT_Byte* cmap_table;            /* 0x290 */
  FT_ULong cmap_size;             /* 0x298 */
  unsigned char  unk0x29C[0x1F4]; /* 0x29C */
} TT_FaceRec;
typedef struct TT_CMapRec_
{
  FT_CMapRec cmap;              /* 0x000 */
  FT_Byte* data;                /* 0x018 */
  FT_Int flags;                 /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
} TT_CMapRec, *TT_CMap;

// tt_cmap4_char_map_binary
FT_UInt sub_00000001409E9230(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next);   // 0x00000001409E9230
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static FT_UInt tt_cmap4_char_map_linear(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next)
{
  TT_Face   face  = (TT_Face)cmap->cmap.charmap.face;
  FT_Byte*  limit = face->cmap_table + face->cmap_size;

  FT_UInt    num_segs2, start, end, offset;
  FT_Int     delta;
  FT_UInt    i, num_segs;
  FT_UInt32  charcode = *pcharcode;
  FT_UInt    gindex   = 0;
  FT_Byte*   p;
  FT_Byte*   q;

  p = cmap->data + 6;
  num_segs2 = FT_PAD_FLOOR( TT_PEEK_USHORT( p ), 2 );

  num_segs = num_segs2 >> 1;

  if ( !num_segs )
    return 0;

  if ( next )
    charcode++;

  if ( charcode > 0xFFFFU )
    return 0;

  /* linear search */
  p = cmap->data + 14;               /* ends table   */
  q = cmap->data + 16 + num_segs2;   /* starts table */

  for ( i = 0; i < num_segs; i++ )
  {
    end   = TT_NEXT_USHORT( p );
    start = TT_NEXT_USHORT( q );

    if ( charcode < start )
    {
      if ( next )
        charcode = start;
      else
        break;
    }

  Again:
    if ( charcode <= end )
    {
      FT_Byte*  r;

      r       = q - 2 + num_segs2;
      delta   = TT_PEEK_SHORT( r );
      r      += num_segs2;
      offset  = TT_PEEK_USHORT( r );

      /* some fonts have an incorrect last segment; */
      /* we have to catch it                        */
      if ( i >= num_segs - 1                  &&
           start == 0xFFFFU && end == 0xFFFFU )
      {
        if ( offset && r + offset + 2 > limit )
        {
          delta  = 1;
          offset = 0;
        }
      }

      if ( offset == 0xFFFFU )
        continue;

      if ( offset )
      {
        r += offset + ( charcode - start ) * 2;

        /* if r > limit, the whole segment is invalid */
        if ( next && r > limit )
          continue;

        gindex = TT_PEEK_USHORT( r );
        if ( gindex )
        {
          gindex = (FT_UInt)( (FT_Int)gindex + delta ) & 0xFFFFU;
          if ( gindex >= (FT_UInt)face->root.num_glyphs )
            gindex = 0;
        }
      }
      else
      {
        gindex = (FT_UInt)( (FT_Int)charcode + delta ) & 0xFFFFU;

        if ( next && gindex >= (FT_UInt)face->root.num_glyphs )
        {
          /* we have an invalid glyph index; if there is an overflow, */
          /* we can adjust `charcode', otherwise the whole segment is */
          /* invalid                                                  */
          gindex = 0;

          if ( (FT_Int)charcode + delta < 0 &&
               (FT_Int)end + delta >= 0     )
            charcode = (FT_UInt)( -delta );

          else if ( (FT_Int)charcode + delta < 0x10000L &&
                    (FT_Int)end + delta >= 0x10000L     )
            charcode = (FT_UInt)( 0x10000L - delta );

          else
            continue;
        }
      }

      if ( next && !gindex )
      {
        if ( charcode >= 0xFFFFU )
          break;

        charcode++;
        goto Again;
      }

      break;
    }
  }

  if ( next )
    *pcharcode = charcode;

  return gindex;
}

// 0x00000001409E9730
FT_UInt sub_00000001409E9730(TT_CMap cmap, FT_UInt32 char_code)
{
  if ( char_code >= 0x10000UL )
    return 0;

  if ( cmap->flags & TT_CMAP_FLAG_UNSORTED )
    return tt_cmap4_char_map_linear( cmap, &char_code, 0 );
  else
    return sub_00000001409E9230( cmap, &char_code, 0 );
}
