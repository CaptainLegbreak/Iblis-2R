// SetSuperRound from the published source of FreeType 2.9.1 (src/truetype/ttinterp.c), with its record types cut down
// to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef signed int FT_Int;
typedef signed long FT_Long;
typedef signed short FT_F2Dot14;
typedef signed long FT_F26Dot6;
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x2C0]; /* 0x000 */
  FT_F26Dot6 period;              /* 0x2C0 */
  FT_F26Dot6 phase;               /* 0x2C4 */
  FT_F26Dot6 threshold;           /* 0x2C8 */
}* TT_ExecContext;

// 0x0000000140A0DA40
  void sub_0000000140A0DA40( TT_ExecContext  exc, FT_F2Dot14  GridPeriod, FT_Long  selector )
  {
    switch ( (FT_Int)( selector & 0xC0 ) )
    {
      case 0:
        exc->period = GridPeriod / 2;
        break;

      case 0x40:
        exc->period = GridPeriod;
        break;

      case 0x80:
        exc->period = GridPeriod * 2;
        break;

      /* This opcode is reserved, but... */
      case 0xC0:
        exc->period = GridPeriod;
        break;
    }

    switch ( (FT_Int)( selector & 0x30 ) )
    {
    case 0:
      exc->phase = 0;
      break;

    case 0x10:
      exc->phase = exc->period / 4;
      break;

    case 0x20:
      exc->phase = exc->period / 2;
      break;

    case 0x30:
      exc->phase = exc->period * 3 / 4;
      break;
    }

    if ( ( selector & 0x0F ) == 0 )
      exc->threshold = exc->period - 1;
    else
      exc->threshold = ( (FT_Int)( selector & 0x0F ) - 4 ) * exc->period / 8;

    /* convert to F26Dot6 format */
    exc->period    >>= 8;
    exc->phase     >>= 8;
    exc->threshold >>= 8;
  }
