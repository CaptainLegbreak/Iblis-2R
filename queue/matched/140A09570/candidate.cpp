// tt_apply_mvar from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c), with
// FT_List_Iterate and tt_size_reset_iterator inlined, and its record types cut down to the fields used here.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef int FT_Error;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef FT_UInt32 FT_Tag;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned long FT_ULong;
typedef unsigned char FT_Bool;
#define NULL 0
#define FT_Err_Ok 0
#define TT_FACE_FLAG_VAR_MVAR ( 1 << 8 )

typedef struct GX_ItemVarStoreRec_
{
  unsigned char  unk0x00[0x20];

} GX_ItemVarStoreRec, *GX_ItemVarStore;

typedef struct GX_ValueRec_
{
  FT_ULong   tag;
  FT_UShort  outerIndex;
  FT_UShort  innerIndex;

  FT_Short  unmodified;  /* values are either FT_Short or FT_UShort */

} GX_ValueRec, *GX_Value;

typedef struct GX_MVarTableRec_
{
  FT_UShort  valueCount;
  unsigned char  unk0x02[6];
  GX_ItemVarStoreRec  itemStore;       /* 0x08 */
  GX_Value   values;                    /* 0x28 */

} GX_MVarTableRec, *GX_MVarTable;

typedef struct GX_BlendRec_
{
  unsigned char  unk0x00[0x60];
  GX_MVarTable  mvar_table;             /* 0x60 */

} GX_BlendRec, *GX_Blend;

typedef struct FT_ListNodeRec_*  FT_ListNode;
typedef struct FT_ListNodeRec_
{
  FT_ListNode  prev;
  FT_ListNode  next;
  void*        data;

} FT_ListNodeRec;

typedef struct FT_ListRec_
{
  FT_ListNode  head;
  FT_ListNode  tail;

} FT_ListRec, *FT_List;

typedef FT_Error  (*FT_List_Iterator)( FT_ListNode  node, void*  user );

typedef struct FT_FaceRec_
{
  unsigned char  unk0x00[0x6A];
  FT_Short  ascender;                   /* 0x6A */
  FT_Short  descender;                  /* 0x6C */
  FT_Short  height;                     /* 0x6E */
  unsigned char  unk0x70[4];
  FT_Short  underline_position;         /* 0x74 */
  FT_Short  underline_thickness;        /* 0x76 */
  unsigned char  unk0x78[0x30];
  FT_ListRec  sizes_list;               /* 0xA8 */
  unsigned char  unk0xB8[0x208 - 0xB8];

} FT_FaceRec, *FT_Face;

typedef struct TT_OS2_
{
  FT_UShort  version;                   /* 0x000 */
  unsigned char  unk0x002[0x44];
  FT_Short   sTypoAscender;             /* 0x046 */
  FT_Short   sTypoDescender;            /* 0x048 */
  FT_Short   sTypoLineGap;              /* 0x04A */
  FT_UShort  usWinAscent;               /* 0x04C */
  FT_UShort  usWinDescent;              /* 0x04E */
  unsigned char  unk0x050[0x18];
} TT_OS2;

typedef struct TT_Postscript_
{
  unsigned char  unk0x000[0x8];
  FT_Short  underlinePosition;          /* 0x008 */
  FT_Short  underlineThickness;         /* 0x00A */
  unsigned char  unk0x00C[0x14];
} TT_Postscript;

typedef struct TT_FaceRec_
{
  FT_FaceRec     root;                  /* 0x000 */
  TT_OS2         os2;                   /* 0x208 */
  TT_Postscript  postscript;            /* 0x270 */
  unsigned char  unk0x290[0x3D0 - 0x290];
  GX_Blend       blend;                 /* 0x3D0 */
  FT_UInt        variation_support;     /* 0x3D8 */

} TT_FaceRec, *TT_Face;

FT_Short* sub_0000000140A08DB0( TT_FaceRec_* face, FT_ULong mvar_tag );   // 0x0000000140A08DB0
FT_Int ft_var_get_item_delta( TT_Face face, GX_ItemVarStore itemStore, FT_UInt outerIndex, FT_UInt innerIndex );   // 0x0000000140A089D0
struct TT_SizeRec_0000000140A13D10;
FT_Error sub_0000000140A13D10( TT_SizeRec_0000000140A13D10* size, FT_Bool only_height );   // 0x0000000140A13D10

static FT_Error
tt_size_reset_iterator( FT_ListNode  node,
                        void*        user )
{
  TT_SizeRec_0000000140A13D10*  size = (TT_SizeRec_0000000140A13D10*)node->data;

  (void)user;

  sub_0000000140A13D10( size, 1 );

  return FT_Err_Ok;
}

inline FT_Error
FT_List_Iterate( FT_List           list,
                 FT_List_Iterator  iterator,
                 void*             user )
{
  FT_ListNode  cur;
  FT_Error     error = FT_Err_Ok;

  if ( !list || !iterator )
    return 6;

  cur = list->head;

  while ( cur )
  {
    FT_ListNode  next = cur->next;

    error = iterator( cur, user );
    if ( error )
      break;

    cur = next;
  }

  return error;
}

// 0x0000000140A09570
void sub_0000000140A09570( TT_Face  face )
{
    GX_Blend  blend = face->blend;
    GX_Value  value, limit;

    if ( !( face->variation_support & TT_FACE_FLAG_VAR_MVAR ) )
      return;

    value = blend->mvar_table->values;
    limit = value + blend->mvar_table->valueCount;

    for ( ; value < limit; value++ )
    {
      FT_Short*  p = sub_0000000140A08DB0( face, value->tag );

      if ( p )
        *p = (FT_Short)( value->unmodified +
                         ft_var_get_item_delta(
                           face,
                           &blend->mvar_table->itemStore,
                           value->outerIndex,
                           value->innerIndex ) );
    }

    /* adjust all derived values */
    {
      FT_Face  root = &face->root;

      if ( face->os2.version != 0xFFFFU )
      {
        if ( face->os2.sTypoAscender || face->os2.sTypoDescender )
        {
          root->ascender  = face->os2.sTypoAscender;
          root->descender = face->os2.sTypoDescender;

          root->height = root->ascender - root->descender +
                         face->os2.sTypoLineGap;
        }
        else
        {
          root->ascender  =  (FT_Short)face->os2.usWinAscent;
          root->descender = -(FT_Short)face->os2.usWinDescent;

          root->height = root->ascender - root->descender;
        }
      }

      root->underline_position  = face->postscript.underlinePosition -
                                  face->postscript.underlineThickness / 2;
      root->underline_thickness = face->postscript.underlineThickness;

      /* iterate over all FT_Size objects and call `tt_size_reset' */
      /* to propagate the metrics changes                          */
      FT_List_Iterate( &root->sizes_list,
                       tt_size_reset_iterator,
                       NULL );
    }
}
