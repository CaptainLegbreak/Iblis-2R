// t2_hints_stems from the published source of FreeType 2.9.1 (src/pshinter/pshrec.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2001-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define FIXED_TO_INT( x )      ( FT_RoundFix( x ) >> 16 )
#define NULL  0

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_;
typedef signed long FT_Pos;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct T2_HintsRec_* T2_Hints;
typedef struct PS_DimensionRec_
{
  unsigned char  unk0x000[0x30]; /* 0x000 */
} PS_DimensionRec, *PS_Dimension;
typedef struct PS_HintsRec_
{
  FT_Memory memory;             /* 0x000 */
  FT_Error error;               /* 0x008 */
  unsigned char  unk0x00C[0xC]; /* 0x00C */
  PS_DimensionRec dimension[2]; /* 0x018 */
} PS_HintsRec, *PS_Hints;

// ps_dimension_add_t1stem
FT_Error sub_0000000140A029F0(PS_Dimension dim, FT_Int pos, FT_Int len, FT_Memory memory, FT_Int *aindex);   // 0x0000000140A029F0
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline FT_Fixed FT_RoundFix(FT_Fixed a)
{
  return ( ADD_LONG( a, 0x8000L - ( a < 0 ) ) ) & ~0xFFFFL;
}

static __forceinline void ps_hints_stem(PS_Hints hints, FT_UInt dimension, FT_Int count, FT_Long* stems)
{
  PS_Dimension  dim;

  if ( hints->error )
    return;

  /* limit "dimension" to 0..1 */
  if ( dimension > 1 )
  {
    dimension = ( dimension != 0 );
  }

  /* record the stems in the current hints/masks table */
  /* (Type 1 & 2's `hstem' or `vstem' operators)       */
  dim = &hints->dimension[dimension];

  for ( ; count > 0; count--, stems += 2 )
  {
    FT_Error   error;
    FT_Memory  memory = hints->memory;

    error = sub_0000000140A029F0( dim,
                                     (FT_Int)stems[0],
                                     (FT_Int)stems[1],
                                     memory,
                                     NULL );
    if ( error )
    {

      hints->error = error;
      return;
    }
  }
}

// 0x0000000140A03280
void sub_0000000140A03280(T2_Hints hints, FT_UInt dimension, FT_Int count, FT_Fixed* coords)
{
  FT_Pos  stems[32], y;
  FT_Int  total = count, n;

  y = 0;
  while ( total > 0 )
  {
    /* determine number of stems to write */
    count = total;
    if ( count > 16 )
      count = 16;

    /* compute integer stem positions in font units */
    for ( n = 0; n < count * 2; n++ )
    {
      y       += coords[n];
      stems[n] = FIXED_TO_INT( y );
    }

    /* compute lengths */
    for ( n = 0; n < count * 2; n += 2 )
      stems[n + 1] = stems[n + 1] - stems[n];

    /* add them to the current dimension */
    ps_hints_stem( (PS_Hints)hints, dimension, count, stems );

    total -= count;
  }
}
