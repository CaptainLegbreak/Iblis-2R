// Round_Super_45 from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )

typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_F26Dot6;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x2C0]; /* 0x000 */
  FT_F26Dot6 period;              /* 0x2C0 */
  FT_F26Dot6 phase;               /* 0x2C4 */
  FT_F26Dot6 threshold;           /* 0x2C8 */
  unsigned char  unk0x2CC[0xBC];  /* 0x2CC */
} TT_ExecContextRec;

// 0x0000000140A0D9E0
FT_F26Dot6 sub_0000000140A0D9E0(TT_ExecContext exc, FT_F26Dot6 distance, FT_F26Dot6 compensation)
{
  FT_F26Dot6  val;

  if ( distance >= 0 )
  {
    val = ( ADD_LONG( distance,
                      exc->threshold - exc->phase + compensation ) /
              exc->period ) * exc->period;
    val = ADD_LONG( val, exc->phase );
    if ( val < 0 )
      val = exc->phase;
  }
  else
  {
    val = NEG_LONG( ( SUB_LONG( exc->threshold - exc->phase + compensation,
                                distance ) /
                        exc->period ) * exc->period );
    val = SUB_LONG( val, exc->phase );
    if ( val > 0 )
      val = -exc->phase;
  }

  return val;
}
