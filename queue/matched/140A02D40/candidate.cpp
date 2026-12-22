// ps_dimension_end from the published source of FreeType 2.9.1 (src/pshinter/pshrec.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef int FT_Error;
typedef struct PS_MaskRec_
{
  FT_UInt num_bits;             /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Byte* bytes;               /* 0x008 */
  FT_UInt end_point;            /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
} PS_MaskRec, *PS_Mask;
typedef struct PS_Mask_TableRec_
{
  FT_UInt num_masks;            /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  PS_Mask masks;                /* 0x008 */
} PS_Mask_TableRec, *PS_Mask_Table;
typedef struct PS_DimensionRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  PS_Mask_TableRec masks;        /* 0x010 */
  PS_Mask_TableRec counters;     /* 0x020 */
} PS_DimensionRec, *PS_Dimension;

enum
{
  FT_Err_Ok = 0
};

// ps_mask_table_merge
FT_Error sub_0000000140A02720(PS_Mask_Table table, FT_UInt index1, FT_UInt index2, FT_Memory memory);   // 0x0000000140A02720

static void ps_dimension_end_mask(PS_Dimension dim, FT_UInt end_point)
{
  FT_UInt  count = dim->masks.num_masks;

  if ( count > 0 )
  {
    PS_Mask  mask = dim->masks.masks + count - 1;

    mask->end_point = end_point;
  }
}

static FT_Int ps_mask_table_test_intersect(PS_Mask_Table table, FT_UInt index1, FT_UInt index2)
{
  PS_Mask   mask1  = table->masks + index1;
  PS_Mask   mask2  = table->masks + index2;
  FT_Byte*  p1     = mask1->bytes;
  FT_Byte*  p2     = mask2->bytes;
  FT_UInt   count1 = mask1->num_bits;
  FT_UInt   count2 = mask2->num_bits;
  FT_UInt   count;

  count = FT_MIN( count1, count2 );
  for ( ; count >= 8; count -= 8 )
  {
    if ( p1[0] & p2[0] )
      return 1;

    p1++;
    p2++;
  }

  if ( count == 0 )
    return 0;

  return ( p1[0] & p2[0] ) & ~( 0xFF >> count );
}

static FT_Error ps_mask_table_merge_all(PS_Mask_Table table, FT_Memory memory)
{
  FT_Int    index1, index2;
  FT_Error  error = FT_Err_Ok;

  /* both loops go down to 0, thus FT_Int for index1 and index2 */
  for ( index1 = (FT_Int)table->num_masks - 1; index1 > 0; index1-- )
  {
    for ( index2 = index1 - 1; index2 >= 0; index2-- )
    {
      if ( ps_mask_table_test_intersect( table,
                                         (FT_UInt)index1,
                                         (FT_UInt)index2 ) )
      {
        error = sub_0000000140A02720( table,
                                     (FT_UInt)index2,
                                     (FT_UInt)index1,
                                     memory );
        if ( error )
          goto Exit;

        break;
      }
    }
  }

Exit:
  return error;
}

// 0x0000000140A02D40
FT_Error sub_0000000140A02D40(PS_Dimension dim, FT_UInt end_point, FT_Memory memory)
{
  /* end hint mask table */
  ps_dimension_end_mask( dim, end_point );

  /* merge all counter masks into independent "paths" */
  return ps_mask_table_merge_all( &dim->counters, memory );
}
