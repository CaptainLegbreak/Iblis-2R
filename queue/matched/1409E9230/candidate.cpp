// tt_cmap4_char_map_binary from the published source of FreeType 2.9.1 (src/sfnt/ttcmap.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_TYPEOF( type )
#define FT_PAD_FLOOR( x, n )  ( (x) & ~FT_TYPEOF( x )( (n) - 1 ) )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define TT_PEEK_USHORT  FT_PEEK_USHORT
#define FT_INT16( x )   ( (FT_Int16)(x)  )
#define FT_PEEK_SHORT( p )  FT_INT16( FT_BYTE_U16( p, 0, 8 ) | \
                                      FT_BYTE_U16( p, 1, 0 ) )
#define TT_PEEK_SHORT   FT_PEEK_SHORT
#define TT_CMAP_FLAG_OVERLAPPING  2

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
typedef struct TT_CMap4Rec_
{
  TT_CMapRec cmap;               /* 0x000 */
  FT_UInt32 cur_charcode;        /* 0x028 */
  FT_UInt cur_gindex;            /* 0x02C */
  unsigned char  unk0x030[0x20]; /* 0x030 */
} TT_CMap4Rec, *TT_CMap4;

// tt_cmap4_set_range
FT_Int sub_00000001409E8BF0(TT_CMap4 cmap, FT_UInt range_index);   // 0x00000001409E8BF0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// tt_cmap4_next
void sub_00000001409E8D20(TT_CMap4 cmap);   // 0x00000001409E8D20
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

// 0x00000001409E9230
FT_UInt sub_00000001409E9230(TT_CMap cmap, FT_UInt32* pcharcode, FT_Bool next)
{
  TT_Face   face  = (TT_Face)cmap->cmap.charmap.face;
  FT_Byte*  limit = face->cmap_table + face->cmap_size;

  FT_UInt   num_segs2, start, end, offset;
  FT_Int    delta;
  FT_UInt   max, min, mid, num_segs;
  FT_UInt   charcode = (FT_UInt)*pcharcode;
  FT_UInt   gindex   = 0;
  FT_Byte*  p;

  p = cmap->data + 6;
  num_segs2 = FT_PAD_FLOOR( TT_PEEK_USHORT( p ), 2 );

  if ( !num_segs2 )
    return 0;

  num_segs = num_segs2 >> 1;

  /* make compiler happy */
  mid = num_segs;
  end = 0xFFFFU;

  if ( next )
    charcode++;

  min = 0;
  max = num_segs;

  /* binary search */
  while ( min < max )
  {
    mid    = ( min + max ) >> 1;
    p      = cmap->data + 14 + mid * 2;
    end    = TT_PEEK_USHORT( p );
    p     += 2 + num_segs2;
    start  = TT_PEEK_USHORT( p );

    if ( charcode < start )
      max = mid;
    else if ( charcode > end )
      min = mid + 1;
    else
    {
      p     += num_segs2;
      delta  = TT_PEEK_SHORT( p );
      p     += num_segs2;
      offset = TT_PEEK_USHORT( p );

      /* some fonts have an incorrect last segment; */
      /* we have to catch it                        */
      if ( mid >= num_segs - 1                &&
           start == 0xFFFFU && end == 0xFFFFU )
      {
        if ( offset && p + offset + 2 > limit )
        {
          delta  = 1;
          offset = 0;
        }
      }

      /* search the first segment containing `charcode' */
      if ( cmap->flags & TT_CMAP_FLAG_OVERLAPPING )
      {
        FT_UInt  i;

        /* call the current segment `max' */
        max = mid;

        if ( offset == 0xFFFFU )
          mid = max + 1;

        /* search in segments before the current segment */
        for ( i = max; i > 0; i-- )
        {
          FT_UInt   prev_end;
          FT_Byte*  old_p;

          old_p    = p;
          p        = cmap->data + 14 + ( i - 1 ) * 2;
          prev_end = TT_PEEK_USHORT( p );

          if ( charcode > prev_end )
          {
            p = old_p;
            break;
          }

          end    = prev_end;
          p     += 2 + num_segs2;
          start  = TT_PEEK_USHORT( p );
          p     += num_segs2;
          delta  = TT_PEEK_SHORT( p );
          p     += num_segs2;
          offset = TT_PEEK_USHORT( p );

          if ( offset != 0xFFFFU )
            mid = i - 1;
        }

        /* no luck */
        if ( mid == max + 1 )
        {
          if ( i != max )
          {
            p      = cmap->data + 14 + max * 2;
            end    = TT_PEEK_USHORT( p );
            p     += 2 + num_segs2;
            start  = TT_PEEK_USHORT( p );
            p     += num_segs2;
            delta  = TT_PEEK_SHORT( p );
            p     += num_segs2;
            offset = TT_PEEK_USHORT( p );
          }

          mid = max;

          /* search in segments after the current segment */
          for ( i = max + 1; i < num_segs; i++ )
          {
            FT_UInt  next_end, next_start;

            p          = cmap->data + 14 + i * 2;
            next_end   = TT_PEEK_USHORT( p );
            p         += 2 + num_segs2;
            next_start = TT_PEEK_USHORT( p );

            if ( charcode < next_start )
              break;

            end    = next_end;
            start  = next_start;
            p     += num_segs2;
            delta  = TT_PEEK_SHORT( p );
            p     += num_segs2;
            offset = TT_PEEK_USHORT( p );

            if ( offset != 0xFFFFU )
              mid = i;
          }
          i--;

          /* still no luck */
          if ( mid == max )
          {
            mid = i;

            break;
          }
        }

        /* end, start, delta, and offset are for the i'th segment */
        if ( mid != i )
        {
          p      = cmap->data + 14 + mid * 2;
          end    = TT_PEEK_USHORT( p );
          p     += 2 + num_segs2;
          start  = TT_PEEK_USHORT( p );
          p     += num_segs2;
          delta  = TT_PEEK_SHORT( p );
          p     += num_segs2;
          offset = TT_PEEK_USHORT( p );
        }
      }
      else
      {
        if ( offset == 0xFFFFU )
          break;
      }

      if ( offset )
      {
        p += offset + ( charcode - start ) * 2;

        /* if p > limit, the whole segment is invalid */
        if ( next && p > limit )
          break;

        gindex = TT_PEEK_USHORT( p );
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
        }
      }

      break;
    }
  }

  if ( next )
  {
    TT_CMap4  cmap4 = (TT_CMap4)cmap;

    /* if `charcode' is not in any segment, then `mid' is */
    /* the segment nearest to `charcode'                  */

    if ( charcode > end )
    {
      mid++;
      if ( mid == num_segs )
        return 0;
    }

    if ( sub_00000001409E8BF0( cmap4, mid ) )
    {
      if ( gindex )
        *pcharcode = charcode;
    }
    else
    {
      cmap4->cur_charcode = charcode;

      if ( gindex )
        cmap4->cur_gindex = gindex;
      else
      {
        cmap4->cur_charcode = charcode;
        sub_00000001409E8D20( cmap4 );
        gindex = cmap4->cur_gindex;
      }

      if ( gindex )
        *pcharcode = cmap4->cur_charcode;
    }
  }

  return gindex;
}
