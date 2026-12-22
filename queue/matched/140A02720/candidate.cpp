// ps_mask_table_merge from the published source of FreeType 2.9.1 (src/pshinter/pshrec.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memmove(void* pDest, const void* pSource, unsigned long long nSize);

#define ft_memmove  memmove
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE0( varformat )  FT_TRACE( 0, varformat )

enum
{
  FT_Err_Ok = 0
};

typedef unsigned __int64 size_t;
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

// ps_mask_ensure
FT_Error sub_0000000140A02460(PS_Mask mask, FT_UInt count, FT_Memory memory);   // 0x0000000140A02460
// memcpy
void* memcpy(void*, const void*, size_t);   // 0x00000001415714E0

static __forceinline void ps_mask_clear_bit(PS_Mask mask, FT_UInt idx)
{
  FT_Byte*  p;

  if ( idx >= mask->num_bits )
    return;

  p    = mask->bytes + ( idx >> 3 );
  p[0] = (FT_Byte)( p[0] & ~( 0x80 >> ( idx & 7 ) ) );
}

// 0x0000000140A02720
FT_Error sub_0000000140A02720(PS_Mask_Table table, FT_UInt index1, FT_UInt index2, FT_Memory memory)
{
  FT_Error  error = FT_Err_Ok;

  /* swap index1 and index2 so that index1 < index2 */
  if ( index1 > index2 )
  {
    FT_UInt  temp;

    temp   = index1;
    index1 = index2;
    index2 = temp;
  }

  if ( index1 < index2 && index2 < table->num_masks )
  {
    /* we need to merge the bitsets of index1 and index2 with a */
    /* simple union                                             */
    PS_Mask  mask1  = table->masks + index1;
    PS_Mask  mask2  = table->masks + index2;
    FT_UInt  count1 = mask1->num_bits;
    FT_UInt  count2 = mask2->num_bits;
    FT_Int   delta;

    if ( count2 > 0 )
    {
      FT_UInt   pos;
      FT_Byte*  read;
      FT_Byte*  write;

      /* if "count2" is greater than "count1", we need to grow the */
      /* first bitset, and clear the highest bits                  */
      if ( count2 > count1 )
      {
        error = sub_0000000140A02460( mask1, count2, memory );
        if ( error )
          goto Exit;

        for ( pos = count1; pos < count2; pos++ )
          ps_mask_clear_bit( mask1, pos );
      }

      /* merge (unite) the bitsets */
      read  = mask2->bytes;
      write = mask1->bytes;
      pos   = ( count2 + 7 ) >> 3;

      for ( ; pos > 0; pos-- )
      {
        write[0] = (FT_Byte)( write[0] | read[0] );
        write++;
        read++;
      }
    }

    /* Now, remove "mask2" from the list.  We need to keep the masks */
    /* sorted in order of importance, so move table elements.        */
    mask2->num_bits  = 0;
    mask2->end_point = 0;

    /* number of masks to move */
    delta = (FT_Int)( table->num_masks - 1 - index2 );
    if ( delta > 0 )
    {
      /* move to end of table for reuse */
      PS_MaskRec  dummy = *mask2;

      ft_memmove( mask2,
                  mask2 + 1,
                  (FT_UInt)delta * sizeof ( PS_MaskRec ) );

      mask2[delta] = dummy;
    }

    table->num_masks--;
  }
  else
    FT_TRACE0(( "sub_0000000140A02720: ignoring invalid indices (%d,%d)\n",
                index1, index2 ));

Exit:
  return error;
}
