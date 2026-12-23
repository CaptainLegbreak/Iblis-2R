// cff_parse_blend with cff_parse_num and cff_blend_check_vector inlined, from the published source of FreeType 2.9.1
// (src/cff/cffparse.c, src/cff/cffload.c), with its record types cut down to the fields used here.
// It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" int memcmp(const void* pFirst, const void* pSecond, unsigned long long nSize);
#define ft_memcmp memcmp
#define NULL 0
#define TRUE 1
#define FALSE 0
#define FT_THROW( e ) FT_Err_ ## e
enum { FT_Err_Ok = 0, FT_Err_Invalid_File_Format = 3 };

typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned int FT_UInt32;
typedef signed int FT_Int32;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;

typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_BlendRec_
{
  FT_Bool    builtBV;                 /* 0x00 */
  FT_Bool    usedBV;                  /* 0x01 */
  CFF_Font   font;                    /* 0x08 */
  FT_UInt    lastVsindex;             /* 0x10 */
  FT_UInt    lenNDV;                  /* 0x14 */
  FT_Fixed*  lastNDV;                 /* 0x18 */
  FT_UInt    lenBV;                   /* 0x20 */
  FT_Int32*  BV;                      /* 0x28 */
} CFF_BlendRec, *CFF_Blend;

typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0x238];     /* 0x000 */
  CFF_BlendRec   blend;               /* 0x238 */
  FT_UInt        lenNDV;              /* 0x268 */
  FT_Fixed*      NDV;                 /* 0x270 */
} CFF_SubFontRec, *CFF_SubFont;

typedef struct CFF_PrivateRec_
{
  unsigned char  unk0x000[0x168];     /* 0x000 */
  FT_UInt        vsindex;             /* 0x168 */
  CFF_SubFont    subfont;             /* 0x170 */
} CFF_PrivateRec, *CFF_Private;

typedef struct CFF_ParserRec_
{
  void*      library;                 /* 0x00 */
  FT_Byte*   start;                   /* 0x08 */
  FT_Byte*   limit;                   /* 0x10 */
  FT_Byte*   cursor;                  /* 0x18 */
  FT_Byte**  stack;                   /* 0x20 */
  FT_Byte**  top;                     /* 0x28 */
  FT_UInt    stackSize;               /* 0x30 */
  void*      object;                  /* 0x38 */
} CFF_ParserRec, *CFF_Parser;

FT_Error sub_00000001409E08D0( CFF_SubFont subFont, CFF_Parser parser, FT_UInt numBlends );   // 0x00000001409E08D0
// iblis: differs the definition's unit cuts the same FreeType records down to other fields
FT_Error sub_00000001409E0CC0( CFF_Blend blend, FT_UInt vsindex, FT_UInt lenNDV, FT_Fixed* NDV );   // 0x00000001409E0CC0
FT_Fixed cff_parse_real( FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling );   // 0x00000001409DD4F0
int sub_00000001409DD440( const unsigned char* pData, const unsigned char* pEnd );   // 0x00000001409DD440

static FT_Bool
cff_blend_check_vector( CFF_Blend  blend,
                        FT_UInt    vsindex,
                        FT_UInt    lenNDV,
                        FT_Fixed*  NDV )
{
  if ( !blend->builtBV                                ||
       blend->lastVsindex != vsindex                  ||
       blend->lenNDV != lenNDV                        ||
       ( lenNDV                                     &&
         ft_memcmp( NDV,
                    blend->lastNDV,
                    lenNDV * sizeof ( *NDV ) ) != 0 ) )
  {
    /* need to build blend vector */
    return TRUE;
  }

  return FALSE;
}

/* read a number, either integer or real */
static FT_Long
cff_parse_num( CFF_Parser  parser,
               FT_Byte**   d )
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

// 0x00000001409DE4C0
FT_Error sub_00000001409DE4C0( CFF_Parser  parser )
{
  /* blend operator can only be used in a Private DICT */
  CFF_Private  priv = (CFF_Private)parser->object;
  CFF_SubFont  subFont;
  CFF_Blend    blend;
  FT_UInt      numBlends;
  FT_Error     error;

  if ( !priv || !priv->subfont )
  {
    error = FT_THROW( Invalid_File_Format );
    goto Exit;
  }
  subFont = priv->subfont;
  blend   = &subFont->blend;

  if ( cff_blend_check_vector( blend,
                               priv->vsindex,
                               subFont->lenNDV,
                               subFont->NDV ) )
  {
    error = sub_00000001409E0CC0( blend,
                                  priv->vsindex,
                                  subFont->lenNDV,
                                  subFont->NDV );
    if ( error )
      goto Exit;
  }

  numBlends = (FT_UInt)cff_parse_num( parser, parser->top - 1 );
  if ( numBlends > parser->stackSize )
  {
    error = FT_THROW( Invalid_File_Format );
    goto Exit;
  }

  error = sub_00000001409E08D0( subFont, parser, numBlends );

  blend->usedBV = TRUE;

Exit:
  return error;
}
