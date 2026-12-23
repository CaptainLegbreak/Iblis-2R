// ps_mask_table_done from the published source of FreeType 2.9.1 (src/pshinter/pshrec.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

typedef struct Allocator_140A02130* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct Allocator_140A02130
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef struct PS_MaskRec_
{
  FT_UInt num_bits;             /* 0x000 */
  FT_UInt max_bits;             /* 0x004 */
  FT_Byte* bytes;               /* 0x008 */
  FT_UInt end_point;            /* 0x010 */
  unsigned char  unk0x014[0x4]; /* 0x014 */
} PS_MaskRec, *PS_Mask;
typedef struct Block_140A02130
{
  FT_UInt num_masks; /* 0x000 */
  FT_UInt max_masks; /* 0x004 */
  PS_Mask masks;     /* 0x008 */
} PS_Mask_TableRec, *PS_Mask_Table;

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
    if ( P )
      memory->free( memory, (void*)P );
  }

static void ps_mask_done(PS_Mask mask, FT_Memory memory)
{
  FT_FREE( mask->bytes );
  mask->num_bits  = 0;
  mask->max_bits  = 0;
  mask->end_point = 0;
}

// 0x0000000140A02540
void sub_0000000140A02540(PS_Mask_Table table, FT_Memory memory)
{
  FT_UInt  count = table->max_masks;
  PS_Mask  mask  = table->masks;

  for ( ; count > 0; count--, mask++ )
    ps_mask_done( mask, memory );

  FT_FREE( table->masks );
  table->num_masks = 0;
  table->max_masks = 0;
}
