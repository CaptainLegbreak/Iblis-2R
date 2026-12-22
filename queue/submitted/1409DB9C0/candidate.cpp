// cff_get_advances from the published source of FreeType 2.9.1 (src/cff/cffdrivr.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_FACE_FLAG_SFNT              ( 1L <<  3 )
#define FT_IS_SFNT( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SFNT )
#define FT_LOAD_VERTICAL_LAYOUT              ( 1L << 4 )
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
#define FT_IS_VARIATION( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_VARIATION )
#define TT_FACE_FLAG_VAR_VADVANCE  ( 1 << 4 )
#define TT_FACE_FLAG_VAR_HADVANCE  ( 1 << 1 )
#define FT_LOAD_ADVANCE_ONLY                 ( 1L << 8 )
#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define NULL  0

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x6C]; /* 0x00C */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x50]; /* 0x088 */
} FT_FaceRec;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x38]; /* 0x008 */
} FT_SizeRec;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x40]; /* 0x010 */
  FT_Fixed linearHoriAdvance;    /* 0x050 */
  FT_Fixed linearVertAdvance;    /* 0x054 */
  unsigned char  unk0x058[0xA0]; /* 0x058 */
} FT_GlyphSlotRec;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x22]; /* 0x000 */
  FT_UShort number_Of_HMetrics;  /* 0x022 */
  unsigned char  unk0x024[0x14]; /* 0x024 */
} TT_HoriHeader;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x138]; /* 0x000 */
  TT_HoriHeader horizontal;       /* 0x138 */
  unsigned char  unk0x170[0x20];  /* 0x170 */
  FT_Bool vertical_info;          /* 0x190 */
  unsigned char  unk0x191[0x13F]; /* 0x191 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0x100]; /* 0x2D8 */
  FT_UInt32 variation_support;    /* 0x3D8 */
  unsigned char  unk0x3DC[0xB4];  /* 0x3DC */
} TT_FaceRec;
typedef struct CFF_SizeRec_
{
  unsigned char  unk0x000[0x48]; /* 0x000 */
} CFF_SizeRec, *CFF_Size;
typedef struct CFF_GlyphSlotRec_
{
  unsigned char  unk0x000[0x108]; /* 0x000 */
} CFF_GlyphSlotRec, *CFF_GlyphSlot;
typedef void (*TT_Get_Metrics_Func)( TT_Face face, FT_Bool vertical, FT_UInt gindex, FT_Short* abearing, FT_UShort* aadvance );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0xE0];   /* 0x000 */
  TT_Get_Metrics_Func get_metrics; /* 0x0E0 */
  unsigned char  unk0x0E8[0x10];   /* 0x0E8 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Face_Handle = 0x23,
  FT_Err_Invalid_Slot_Handle = 0x25,
  FT_Err_Unimplemented_Feature = 7
};

// cff_slot_load
FT_Error sub_00000001409DC900(CFF_GlyphSlot glyph, CFF_Size size, FT_UInt glyph_index, FT_Int32 load_flags);   // 0x00000001409DC900
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static FT_Error cff_glyph_load(FT_GlyphSlot cffslot, FT_Size cffsize, FT_UInt glyph_index, FT_Int32 load_flags)
{
  FT_Error       error;
  CFF_GlyphSlot  slot = (CFF_GlyphSlot)cffslot;
  CFF_Size       size = (CFF_Size)cffsize;

  if ( !slot )
    return FT_Err_Invalid_Slot_Handle;

  /* check whether we want a scaled outline or bitmap */
  if ( !size )
    load_flags |= FT_LOAD_NO_SCALE | FT_LOAD_NO_HINTING;

  /* reset the size object if necessary */
  if ( load_flags & FT_LOAD_NO_SCALE )
    size = NULL;

  if ( size )
  {
    /* these two objects must have the same parent */
    if ( cffsize->face != cffslot->face )
      return FT_Err_Invalid_Face_Handle;
  }

  /* now load the glyph outline if necessary */
  error = sub_00000001409DC900( slot, size, glyph_index, load_flags );

  /* force drop-out mode to 2 - irrelevant now */
  /* slot->outline.dropout_mode = 2; */

  return error;
}

// 0x00000001409DB9C0
FT_Error sub_00000001409DB9C0(FT_Face face, FT_UInt start, FT_UInt count, FT_Int32 flags, FT_Fixed* advances)
{
  FT_UInt       nn;
  FT_Error      error = FT_Err_Ok;
  FT_GlyphSlot  slot  = face->glyph;

  if ( FT_IS_SFNT( face ) )
  {
    /* OpenType 1.7 mandates that the data from `hmtx' table be used; */
    /* it is no longer necessary that those values are identical to   */
    /* the values in the `CFF' table                                  */

    TT_Face   ttface = (TT_Face)face;
    FT_Short  dummy;

    if ( flags & FT_LOAD_VERTICAL_LAYOUT )
    {
      /* no fast retrieval for blended MM fonts without VVAR table */
      if ( ( FT_IS_NAMED_INSTANCE( face ) || FT_IS_VARIATION( face ) ) &&
           !( ttface->variation_support & TT_FACE_FLAG_VAR_VADVANCE )  )
        return FT_Err_Unimplemented_Feature;

      /* check whether we have data from the `vmtx' table at all; */
      /* otherwise we extract the info from the CFF glyphstrings  */
      /* (instead of synthesizing a global value using the `OS/2' */
      /* table)                                                   */
      if ( !ttface->vertical_info )
        goto Missing_Table;

      for ( nn = 0; nn < count; nn++ )
      {
        FT_UShort  ah;

        ( (SFNT_Service)ttface->sfnt )->get_metrics( ttface,
                                                     1,
                                                     start + nn,
                                                     &dummy,
                                                     &ah );

        advances[nn] = ah;
      }
    }
    else
    {
      /* no fast retrieval for blended MM fonts without HVAR table */
      if ( ( FT_IS_NAMED_INSTANCE( face ) || FT_IS_VARIATION( face ) ) &&
           !( ttface->variation_support & TT_FACE_FLAG_VAR_HADVANCE )  )
        return FT_Err_Unimplemented_Feature;

      /* check whether we have data from the `hmtx' table at all */
      if ( !ttface->horizontal.number_Of_HMetrics )
        goto Missing_Table;

      for ( nn = 0; nn < count; nn++ )
      {
        FT_UShort  aw;

        ( (SFNT_Service)ttface->sfnt )->get_metrics( ttface,
                                                     0,
                                                     start + nn,
                                                     &dummy,
                                                     &aw );

        advances[nn] = aw;
      }
    }

    return error;
  }

Missing_Table:
  flags |= (FT_UInt32)FT_LOAD_ADVANCE_ONLY;

  for ( nn = 0; nn < count; nn++ )
  {
    error = cff_glyph_load( slot, face->size, start + nn, flags );
    if ( error )
      break;

    advances[nn] = ( flags & FT_LOAD_VERTICAL_LAYOUT )
                   ? slot->linearVertAdvance
                   : slot->linearHoriAdvance;
  }

  return error;
}
