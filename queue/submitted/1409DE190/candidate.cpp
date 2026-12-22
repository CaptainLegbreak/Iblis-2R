// cff_parse_multiple_master from the published source of FreeType 2.9.1 (src/cff/cffparse.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define NULL  0

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_File_Format = 3,
  FT_Err_Stack_Underflow = 0xa1
};

typedef unsigned int FT_UInt32;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed long FT_Long;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct CFF_FontRecDictRec_
{
  unsigned char  unk0x000[0xB0]; /* 0x000 */
  FT_UShort num_designs;         /* 0x0B0 */
  FT_UShort num_axes;            /* 0x0B2 */
  unsigned char  unk0x0B4[0x8];  /* 0x0B4 */
} CFF_FontRecDictRec, *CFF_FontRecDict;
typedef struct CFF_ParserRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Byte* limit;                /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
  FT_Byte** stack;               /* 0x020 */
  FT_Byte** top;                 /* 0x028 */
  unsigned char  unk0x030[0x8];  /* 0x030 */
  void* object;                  /* 0x038 */
  FT_UShort num_designs;         /* 0x040 */
  FT_UShort num_axes;            /* 0x042 */
  unsigned char  unk0x044[0x4];  /* 0x044 */
} CFF_ParserRec, *CFF_Parser;

// cff_parse_integer
FT_Long sub_00000001409DD440(FT_Byte* start, FT_Byte* limit);   // 0x00000001409DD440
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// cff_parse_real
FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x00000001409DD4F0
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

static __forceinline FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
  if ( **d == 30 )
  {
    /* binary-coded decimal is truncated to integer */
    return cff_parse_real( *d, parser->limit, 0, NULL ) >> 16;
  }

  else if ( **d == 255 )
  {
    /* 16.16 fixed point is used internally for CFF2 blend results. */
    /* Since these are trusted values, a limit check is not needed. */

    /* After the 255, 4 bytes give the number.                 */
    /* The blend value is converted to integer, with rounding; */
    /* due to the right-shift we don't need the lowest byte.   */
    return (FT_Short)(
             ( ( ( (FT_UInt32)*( d[0] + 1 ) << 16 ) |
                 ( (FT_UInt32)*( d[0] + 2 ) <<  8 ) |
                   (FT_UInt32)*( d[0] + 3 )         ) + 0x80U ) >> 8 );
  }

  else
    return sub_00000001409DD440( *d, parser->limit );
}

// 0x00000001409DE190
FT_Error sub_00000001409DE190(CFF_Parser parser)
{
  CFF_FontRecDict  dict = (CFF_FontRecDict)parser->object;
  FT_Error         error;

  error = FT_Err_Stack_Underflow;

  /* currently, we handle only the first argument */
  if ( parser->top >= parser->stack + 5 )
  {
    FT_Long  num_designs = cff_parse_num( parser, parser->stack );

    if ( num_designs > 16 || num_designs < 2 )
    {
      error = FT_Err_Invalid_File_Format;
    }
    else
    {
      dict->num_designs   = (FT_UShort)num_designs;
      dict->num_axes      = (FT_UShort)( parser->top - parser->stack - 4 );

      parser->num_designs = dict->num_designs;
      parser->num_axes    = dict->num_axes;

      error = FT_Err_Ok;
    }
  }

  return error;
}
