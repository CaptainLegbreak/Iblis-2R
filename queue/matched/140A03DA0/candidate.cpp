// tt_get_advances from the published source of FreeType 2.9.1 (src/truetype/ttdriver.c, src/truetype/ttgload.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_LOAD_VERTICAL_LAYOUT              ( 1L << 4 )
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
#define FT_IS_VARIATION( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_VARIATION )
#define TT_FACE_FLAG_VAR_VADVANCE  ( 1 << 4 )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define TT_FACE_FLAG_VAR_HADVANCE  ( 1 << 1 )

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0xCC]; /* 0x00C */
} FT_FaceRec;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  unsigned char  unk0x008[0x30]; /* 0x008 */
} TT_HoriHeader;
typedef struct TT_OS2_
{
  FT_UShort version;             /* 0x000 */
  unsigned char  unk0x002[0x44]; /* 0x002 */
  FT_Short sTypoAscender;        /* 0x046 */
  FT_Short sTypoDescender;       /* 0x048 */
  unsigned char  unk0x04A[0x1E]; /* 0x04A */
} TT_OS2;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x138]; /* 0x000 */
  TT_HoriHeader horizontal;       /* 0x138 */
  unsigned char  unk0x170[0x20];  /* 0x170 */
  FT_Bool vertical_info;          /* 0x190 */
  unsigned char  unk0x191[0x77];  /* 0x191 */
  TT_OS2 os2;                     /* 0x208 */
  unsigned char  unk0x270[0x60];  /* 0x270 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0x100]; /* 0x2D8 */
  FT_UInt32 variation_support;    /* 0x3D8 */
  unsigned char  unk0x3DC[0xB4];  /* 0x3DC */
} TT_FaceRec;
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
  FT_Err_Unimplemented_Feature = 7
};

static void TT_Get_VMetrics(TT_Face face, FT_UInt idx, FT_Pos yMax, FT_Short* tsb, FT_UShort* ah)
{
  if ( face->vertical_info )
    ( (SFNT_Service)face->sfnt )->get_metrics( face, 1, idx, tsb, ah );

  else if ( face->os2.version != 0xFFFFU )
  {
    *tsb = (FT_Short)( face->os2.sTypoAscender - yMax );
    *ah  = (FT_UShort)FT_ABS( face->os2.sTypoAscender -
                              face->os2.sTypoDescender );
  }

  else
  {
    *tsb = (FT_Short)( face->horizontal.Ascender - yMax );
    *ah  = (FT_UShort)FT_ABS( face->horizontal.Ascender -
                              face->horizontal.Descender );
  }

}

static void TT_Get_HMetrics(TT_Face face, FT_UInt idx, FT_Short* lsb, FT_UShort* aw)
{
  ( (SFNT_Service)face->sfnt )->get_metrics( face, 0, idx, lsb, aw );

}

// 0x0000000140A03DA0
FT_Error sub_0000000140A03DA0(FT_Face ttface, FT_UInt start, FT_UInt count, FT_Int32 flags, FT_Fixed *advances)
{
  FT_UInt  nn;
  TT_Face  face = (TT_Face)ttface;

  /* XXX: TODO: check for sbits */

  if ( flags & FT_LOAD_VERTICAL_LAYOUT )
  {
    /* no fast retrieval for blended MM fonts without VVAR table */
    if ( ( FT_IS_NAMED_INSTANCE( ttface ) || FT_IS_VARIATION( ttface ) ) &&
         !( face->variation_support & TT_FACE_FLAG_VAR_VADVANCE )        )
      return FT_Err_Unimplemented_Feature;

    for ( nn = 0; nn < count; nn++ )
    {
      FT_Short   tsb;
      FT_UShort  ah;

      /* since we don't need `tsb', we use zero for `yMax' parameter */
      TT_Get_VMetrics( face, start + nn, 0, &tsb, &ah );
      advances[nn] = ah;
    }
  }
  else
  {
    /* no fast retrieval for blended MM fonts without HVAR table */
    if ( ( FT_IS_NAMED_INSTANCE( ttface ) || FT_IS_VARIATION( ttface ) ) &&
         !( face->variation_support & TT_FACE_FLAG_VAR_HADVANCE )        )
      return FT_Err_Unimplemented_Feature;

    for ( nn = 0; nn < count; nn++ )
    {
      FT_Short   lsb;
      FT_UShort  aw;

      TT_Get_HMetrics( face, start + nn, &lsb, &aw );
      advances[nn] = aw;
    }
  }

  return FT_Err_Ok;
}
