// TT_Get_MM_Blend from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define NULL  0

typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x1C]; /* 0x004 */
} FT_MM_Var;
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
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Fixed* coords;              /* 0x008 */
  FT_Fixed* normalizedcoords;    /* 0x010 */
  unsigned char  unk0x018[0x78]; /* 0x018 */
} GX_BlendRec;

enum
{
  FT_Err_Ok = 0
};

// TT_Get_MM_Var
FT_Error sub_0000000140A09FA0(TT_Face face, FT_MM_Var* *master);   // 0x0000000140A09FA0
// tt_set_mm_blend
FT_Error sub_0000000140A0A850(TT_Face face, FT_UInt num_coords, FT_Fixed* coords, FT_Bool set_design_coords);   // 0x0000000140A0A850
// iblis: differs FreeType prototype; this unit spells the record types its own way

// 0x0000000140A0AC90
FT_Error sub_0000000140A0AC90(TT_Face face, FT_UInt num_coords, FT_Fixed* coords)
{
  FT_Error  error = FT_Err_Ok;
  GX_Blend  blend;
  FT_UInt   i, nc;

  if ( !face->blend )
  {
    if ( FT_SET_ERROR( sub_0000000140A09FA0( face, NULL ) ) )
      return error;
  }

  blend = face->blend;

  if ( !blend->coords )
  {
    /* select default instance coordinates */
    /* if no instance is selected yet      */
    if ( FT_SET_ERROR( sub_0000000140A0A850( face, 0, NULL, 1 ) ) )
      return error;
  }

  nc = num_coords;
  if ( num_coords > blend->num_axis )
  {
    nc = blend->num_axis;
  }

  if ( face->doblend )
  {
    for ( i = 0; i < nc; i++ )
      coords[i] = blend->normalizedcoords[i];
  }
  else
  {
    for ( i = 0; i < nc; i++ )
      coords[i] = 0;
  }

  for ( ; i < num_coords; i++ )
    coords[i] = 0;

  return FT_Err_Ok;
}
