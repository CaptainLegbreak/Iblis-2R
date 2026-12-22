// tt_done_blend from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_MEMORY( x )   FT_FACE( x )->memory
#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x98]; /* 0x000 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef struct FT_MM_Var_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0x1C]; /* 0x004 */
} FT_MM_Var;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x3D0]; /* 0x000 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0xB8];  /* 0x3D8 */
} TT_FaceRec;
typedef struct GX_AVarCorrespondenceRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
} GX_AVarCorrespondenceRec_, *GX_AVarCorrespondence;
typedef struct GX_AVarSegmentRec_
{
  unsigned char  unk0x000[0x8];         /* 0x000 */
  GX_AVarCorrespondence correspondence; /* 0x008 */
} GX_AVarSegmentRec, *GX_AVarSegment;
typedef struct GX_ItemVarStoreRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} GX_ItemVarStoreRec, *GX_ItemVarStore;
typedef struct GX_DeltaSetIdxMapRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UInt* outerIndex;          /* 0x008 */
  FT_UInt* innerIndex;          /* 0x010 */
} GX_DeltaSetIdxMapRec, *GX_DeltaSetIdxMap;
typedef struct GX_HVVarTableRec_
{
  GX_ItemVarStoreRec itemStore;  /* 0x000 */
  GX_DeltaSetIdxMapRec widthMap; /* 0x020 */
} GX_HVVarTableRec, *GX_HVVarTable;
typedef struct GX_ValueRec_
{
  unsigned char  unk0x000[0x4]; /* 0x000 */
  FT_UShort outerIndex;         /* 0x004 */
  FT_UShort innerIndex;         /* 0x006 */
  unsigned char  unk0x008[0x4]; /* 0x008 */
} GX_ValueRec, *GX_Value;
typedef struct GX_MVarTableRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  GX_ItemVarStoreRec itemStore; /* 0x008 */
  GX_Value values;              /* 0x028 */
} GX_MVarTableRec, *GX_MVarTable;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;                 /* 0x000 */
  unsigned char  unk0x004[0x4];     /* 0x004 */
  FT_Fixed* coords;                 /* 0x008 */
  FT_Fixed* normalizedcoords;       /* 0x010 */
  FT_MM_Var* mmvar;                 /* 0x018 */
  unsigned char  unk0x020[0x8];     /* 0x020 */
  FT_Fixed* normalized_stylecoords; /* 0x028 */
  unsigned char  unk0x030[0x8];     /* 0x030 */
  GX_AVarSegment avar_segment;      /* 0x038 */
  unsigned char  unk0x040[0x8];     /* 0x040 */
  GX_HVVarTable hvar_table;         /* 0x048 */
  unsigned char  unk0x050[0x8];     /* 0x050 */
  GX_HVVarTable vvar_table;         /* 0x058 */
  GX_MVarTable mvar_table;          /* 0x060 */
  unsigned char  unk0x068[0x8];     /* 0x068 */
  FT_Fixed* tuplecoords;            /* 0x070 */
  unsigned char  unk0x078[0x8];     /* 0x078 */
  FT_ULong* glyphoffsets;           /* 0x080 */
  unsigned char  unk0x088[0x8];     /* 0x088 */
} GX_BlendRec;

// ft_var_done_item_variation_store
void sub_0000000140A0CAD0(TT_Face face, GX_ItemVarStore itemStore);   // 0x0000000140A0CAD0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
    if ( P )
      memory->free( memory, (void*)P );
  }

// 0x0000000140A0CBE0
void sub_0000000140A0CBE0(TT_Face face)
{
  FT_Memory  memory = FT_FACE_MEMORY( face );
  GX_Blend   blend  = face->blend;

  if ( blend )
  {
    FT_UInt  i, num_axes;

    /* blend->num_axis might not be set up yet */
    num_axes = blend->mmvar->num_axis;

    FT_FREE( blend->coords );
    FT_FREE( blend->normalizedcoords );
    FT_FREE( blend->normalized_stylecoords );
    FT_FREE( blend->mmvar );

    if ( blend->avar_segment )
    {
      for ( i = 0; i < num_axes; i++ )
        FT_FREE( blend->avar_segment[i].correspondence );
      FT_FREE( blend->avar_segment );
    }

    if ( blend->hvar_table )
    {
      sub_0000000140A0CAD0( face,
                                        &blend->hvar_table->itemStore );

      FT_FREE( blend->hvar_table->widthMap.innerIndex );
      FT_FREE( blend->hvar_table->widthMap.outerIndex );
      FT_FREE( blend->hvar_table );
    }

    if ( blend->vvar_table )
    {
      sub_0000000140A0CAD0( face,
                                        &blend->vvar_table->itemStore );

      FT_FREE( blend->vvar_table->widthMap.innerIndex );
      FT_FREE( blend->vvar_table->widthMap.outerIndex );
      FT_FREE( blend->vvar_table );
    }

    if ( blend->mvar_table )
    {
      sub_0000000140A0CAD0( face,
                                        &blend->mvar_table->itemStore );

      FT_FREE( blend->mvar_table->values );
      FT_FREE( blend->mvar_table );
    }

    FT_FREE( blend->tuplecoords );
    FT_FREE( blend->glyphoffsets );
    FT_FREE( blend );
  }
}
