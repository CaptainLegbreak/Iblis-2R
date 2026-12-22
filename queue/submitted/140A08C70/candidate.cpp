// tt_hvadvance_adjust from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef unsigned char FT_Bool;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x3C9]; /* 0x000 */
  FT_Bool doblend;                /* 0x3C9 */
  unsigned char  unk0x3CA[0x6];   /* 0x3CA */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_ItemVarDataRec_
{
  FT_UInt itemCount;             /* 0x000 */
  unsigned char  unk0x004[0x14]; /* 0x004 */
} GX_ItemVarDataRec, *GX_ItemVarData;
typedef struct GX_ItemVarStoreRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  GX_ItemVarData varData;        /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
} GX_ItemVarStoreRec, *GX_ItemVarStore;
typedef struct GX_DeltaSetIdxMapRec_
{
  FT_UInt mapCount;             /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_UInt* outerIndex;          /* 0x008 */
  FT_UInt* innerIndex;          /* 0x010 */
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
  unsigned char  unk0x042[0x2];  /* 0x042 */
  FT_Error hvar_error;           /* 0x044 */
  GX_HVVarTable hvar_table;      /* 0x048 */
  FT_Bool vvar_loaded;           /* 0x050 */
  FT_Bool vvar_checked;          /* 0x051 */
  unsigned char  unk0x052[0x2];  /* 0x052 */
  FT_Error vvar_error;           /* 0x054 */
  GX_HVVarTable vvar_table;      /* 0x058 */
  unsigned char  unk0x060[0x30]; /* 0x060 */
} GX_BlendRec;

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6
};

// ft_var_load_hvvar
FT_Error sub_0000000140A08720(TT_Face face, FT_Bool vertical);   // 0x0000000140A08720
// ft_var_get_item_delta
FT_Int ft_var_get_item_delta(TT_Face face, GX_ItemVarStore itemStore, FT_UInt outerIndex, FT_UInt innerIndex);   // 0x0000000140A089D0
// iblis: differs FreeType prototype; this unit spells the record types its own way

// 0x0000000140A08C70
FT_Error sub_0000000140A08C70(TT_Face face, FT_UInt gindex, FT_Int *avalue, FT_Bool vertical)
{
  FT_Error  error = FT_Err_Ok;
  FT_UInt   innerIndex, outerIndex;
  FT_Int    delta;

  GX_HVVarTable  table;

  if ( !face->doblend || !face->blend )
    goto Exit;

  if ( vertical )
  {
    if ( !face->blend->vvar_loaded )
    {
      /* initialize vvar table */
      face->blend->vvar_error = sub_0000000140A08720( face, 1 );
    }

    if ( !face->blend->vvar_checked )
    {
      error = face->blend->vvar_error;
      goto Exit;
    }

    table = face->blend->vvar_table;
  }
  else
  {
    if ( !face->blend->hvar_loaded )
    {
      /* initialize hvar table */
      face->blend->hvar_error = sub_0000000140A08720( face, 0 );
    }

    if ( !face->blend->hvar_checked )
    {
      error = face->blend->hvar_error;
      goto Exit;
    }

    table = face->blend->hvar_table;
  }

  /* advance width or height adjustments are always present in an */
  /* `HVAR' or `VVAR' table; no need to test for this capability  */

  if ( table->widthMap.innerIndex )
  {
    FT_UInt  idx = gindex;

    if ( idx >= table->widthMap.mapCount )
      idx = table->widthMap.mapCount - 1;

    /* trust that HVAR parser has checked indices */
    outerIndex = table->widthMap.outerIndex[idx];
    innerIndex = table->widthMap.innerIndex[idx];
  }
  else
  {
    GX_ItemVarData  varData;

    /* no widthMap data */
    outerIndex = 0;
    innerIndex = gindex;

    varData = &table->itemStore.varData[outerIndex];
    if ( gindex >= varData->itemCount )
    {
      error = FT_Err_Invalid_Argument;
      goto Exit;
    }
  }

  delta = ft_var_get_item_delta( face,
                                 &table->itemStore,
                                 outerIndex,
                                 innerIndex );

  *avalue += delta;

Exit:
  return error;
}
