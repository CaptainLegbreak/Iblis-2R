// iblis: lang:c
// t1_hints_stem of FreeType 2.9.1, src/pshinter/pshrec.c (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and
// contributors), with its ps_hints_stem as it was inlined.
#include <stddef.h>
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;
typedef struct FT_MemoryRec_* FT_Memory;

typedef struct PS_DimensionRec_ { void* aTables[6]; } PS_DimensionRec, *PS_Dimension;
typedef struct PS_HintsRec_
{
    FT_Memory memory;                       /* 0x00 */
    FT_Error error;                         /* 0x08 */
    unsigned int magic;                     /* 0x0C */
    int hint_type;                          /* 0x10 */
    PS_DimensionRec dimension[2];           /* 0x18 */
} PS_HintsRec, *PS_Hints;

#define FT_RoundFix( a ) (FT_Long)( ( (FT_ULong)(a) + 0x8000UL - ( (a) < 0 ) ) & ~0xFFFFUL )
#define FIXED_TO_INT( x ) ( FT_RoundFix( x ) >> 16 )

FT_Error sub_000000014098FDE0(PS_Dimension dim, FT_Int pos, FT_Int len, FT_Memory memory, FT_Int* aindex);   // 0x000000014098FDE0
#define ps_dimension_add_t1stem sub_000000014098FDE0

static __forceinline void
ps_hints_stem( PS_Hints  hints,
               FT_UInt   dimension,
               FT_Int    count,
               FT_Long*  stems )
{
    if ( hints->error )
      return;

    /* limit "dimension" to 0..1 */
    if ( dimension > 1 )
      dimension = ( dimension != 0 );

    {
      PS_Dimension  dim = &hints->dimension[dimension];

      for ( ; count > 0; count--, stems += 2 )
      {
        FT_Error   error;
        FT_Memory  memory = hints->memory;

        error = ps_dimension_add_t1stem( dim, (FT_Int)stems[0], (FT_Int)stems[1], memory, NULL );
        if ( error )
        {
          hints->error = error;
          return;
        }
      }
    }
}

// 0x00000001409905C0
void sub_00000001409905C0( PS_Hints   hints,
                      FT_UInt    dimension,
                      FT_Fixed*  coords )
{
    FT_Long  stems[2];

    stems[0] = FIXED_TO_INT( coords[0] );
    stems[1] = FIXED_TO_INT( coords[1] );

    ps_hints_stem( hints, dimension, 1, stems );
}
