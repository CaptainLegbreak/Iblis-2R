// psh_hint_table_activate_mask from the published source of FreeType 2.9.1 (src/pshinter/pshalgo.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define PSH_HINT_ACTIVE  4U
#define psh_hint_deactivate( x )  (x)->flags &= ~PSH_HINT_ACTIVE
#define psh_hint_is_active( x )  ( ( (x)->flags & PSH_HINT_ACTIVE ) != 0 )
#define psh_hint_activate( x )    (x)->flags |=  PSH_HINT_ACTIVE
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE0( varformat )  FT_TRACE( 0, varformat )

typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef struct PS_MaskRec_
{
  FT_UInt num_bits;             /* 0x000 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Byte* bytes;               /* 0x008 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
} PS_MaskRec, *PS_Mask;
typedef struct PSH_HintRec_* PSH_Hint;
typedef struct PSH_HintRec_
{
  FT_Int org_pos;               /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
  FT_UInt flags;                /* 0x010 */
  unsigned char  unk0x014[0xC]; /* 0x014 */
  FT_Int order;                 /* 0x020 */
  unsigned char  unk0x024[0x4]; /* 0x024 */
} PSH_HintRec;
typedef struct PSH_Hint_TableRec_
{
  FT_UInt max_hints;             /* 0x000 */
  FT_UInt num_hints;             /* 0x004 */
  PSH_Hint hints;                /* 0x008 */
  PSH_Hint* sort;                /* 0x010 */
  unsigned char  unk0x018[0x30]; /* 0x018 */
} PSH_Hint_TableRec, *PSH_Hint_Table;

static __forceinline void psh_hint_table_deactivate(PSH_Hint_Table table)
{
  FT_UInt   count = table->max_hints;
  PSH_Hint  hint  = table->hints;

  for ( ; count > 0; count--, hint++ )
  {
    psh_hint_deactivate( hint );
    hint->order = -1;
  }
}

// 0x00000001409FFB70
void sub_00000001409FFB70(PSH_Hint_Table table, PS_Mask hint_mask)
{
  FT_Int    mask = 0, val = 0;
  FT_Byte*  cursor = hint_mask->bytes;
  FT_UInt   idx, limit, count;

  limit = hint_mask->num_bits;
  count = 0;

  psh_hint_table_deactivate( table );

  for ( idx = 0; idx < limit; idx++ )
  {
    if ( mask == 0 )
    {
      val  = *cursor++;
      mask = 0x80;
    }

    if ( val & mask )
    {
      PSH_Hint  hint = &table->hints[idx];

      if ( !psh_hint_is_active( hint ) )
      {
        FT_UInt     count2;

        count2 = 0;

        if ( count2 == 0 )
        {
          psh_hint_activate( hint );
          if ( count < table->max_hints )
            table->sort[count++] = hint;
          else
            FT_TRACE0(( "psh_hint_tableactivate_mask:"
                        " too many active hints\n" ));
        }
      }
    }

    mask >>= 1;
  }
  table->num_hints = count;

  /* now, sort the hints; they are guaranteed to not overlap */
  /* so we can compare their "org_pos" field directly        */
  {
    FT_Int     i1, i2;
    PSH_Hint   hint1, hint2;
    PSH_Hint*  sort = table->sort;

    /* a simple bubble sort will do, since in 99% of cases, the hints */
    /* will be already sorted -- and the sort will be linear          */
    for ( i1 = 1; i1 < (FT_Int)count; i1++ )
    {
      hint1 = sort[i1];
      for ( i2 = i1 - 1; i2 >= 0; i2-- )
      {
        hint2 = sort[i2];

        if ( hint2->org_pos < hint1->org_pos )
          break;

        sort[i2 + 1] = hint2;
        sort[i2]     = hint1;
      }
    }
  }
}
