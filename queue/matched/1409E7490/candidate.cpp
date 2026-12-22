// sfnt_load_face from the published source of FreeType 2.9.1 (src/sfnt/sfobjs.c, src/sfnt/ttload.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FALSE  0
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define FT_MAKE_TAG( _x1, _x2, _x3, _x4 ) \
          (FT_Tag)                        \
          ( ( (FT_ULong)_x1 << 24 ) |     \
            ( (FT_ULong)_x2 << 16 ) |     \
            ( (FT_ULong)_x3 <<  8 ) |     \
              (FT_ULong)_x4         )
#define FT_PARAM_TAG_IGNORE_TYPOGRAPHIC_FAMILY \
          FT_MAKE_TAG( 'i', 'g', 'p', 'f' )
#define TRUE   1
#define FT_PARAM_TAG_IGNORE_TYPOGRAPHIC_SUBFAMILY \
          FT_MAKE_TAG( 'i', 'g', 'p', 's' )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE2( varformat )  FT_TRACE( 2, varformat )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define NULL  0
#define TTAG_glyf  FT_MAKE_TAG( 'g', 'l', 'y', 'f' )
#define TTAG_CFF   FT_MAKE_TAG( 'C', 'F', 'F', ' ' )
#define TTAG_CFF2  FT_MAKE_TAG( 'C', 'F', 'F', '2' )
#define TTAG_sbix  FT_MAKE_TAG( 's', 'b', 'i', 'x' )
#define FT_TRACE3( varformat )  FT_TRACE( 3, varformat )
#define FT_ERR_EQ( x, e )                                        \
          ( FT_ERROR_BASE( x ) == FT_ERROR_BASE( FT_Err_##e ) )
#define FT_ERROR_BASE( x )    ( (x) & 0xFF )
#define LOAD_( x )                                          \
  do                                                        \
  {                                                         \
    FT_TRACE2(( "`" #x "' " ));                             \
    FT_TRACE3(( "-->\n" ));                                 \
                                                            \
    error = sfnt->load_ ## x( face, stream );               \
                                                            \
    FT_TRACE2(( "%s\n", ( !error )                          \
                        ? "loaded"                          \
                        : FT_ERR_EQ( error, Table_Missing ) \
                          ? "missing"                       \
                          : "failed to load" ));            \
    FT_TRACE3(( "\n" ));                                    \
  } while ( 0 )
#define TTAG_CBLC  FT_MAKE_TAG( 'C', 'B', 'L', 'C' )
#define TTAG_CBDT  FT_MAKE_TAG( 'C', 'B', 'D', 'T' )
#define LOADM_( x, vertical )                               \
  do                                                        \
  {                                                         \
    FT_TRACE2(( "`%s" #x "' ",                              \
                vertical ? "vertical " : "" ));             \
    FT_TRACE3(( "-->\n" ));                                 \
                                                            \
    error = sfnt->load_ ## x( face, stream, vertical );     \
                                                            \
    FT_TRACE2(( "%s\n", ( !error )                          \
                        ? "loaded"                          \
                        : FT_ERR_EQ( error, Table_Missing ) \
                          ? "missing"                       \
                          : "failed to load" ));            \
    FT_TRACE3(( "\n" ));                                    \
  } while ( 0 )
#define TTAG_true  FT_MAKE_TAG( 't', 'r', 'u', 'e' )
#define FT_ERR_NEQ( x, e )                                       \
          ( FT_ERROR_BASE( x ) != FT_ERROR_BASE( FT_Err_##e ) )
#define TT_NAME_ID_TYPOGRAPHIC_FAMILY     16
#define TT_NAME_ID_FONT_FAMILY            1
#define TT_NAME_ID_TYPOGRAPHIC_SUBFAMILY  17
#define TT_NAME_ID_FONT_SUBFAMILY         2
#define TT_NAME_ID_WWS_FAMILY             21
#define TT_NAME_ID_WWS_SUBFAMILY          22
#define GET_NAME( id, field )                                   \
  do                                                            \
  {                                                             \
    error = sub_00000001409E5C90( face, TT_NAME_ID_ ## id, field ); \
    if ( error )                                                \
      goto Exit;                                                \
  } while ( 0 )
#define FT_FACE_FLAG_COLOR             ( 1L << 14 )
#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_FACE_FLAG_SFNT              ( 1L <<  3 )
#define FT_FACE_FLAG_HORIZONTAL        ( 1L <<  4 )
#define FT_FACE_FLAG_GLYPH_NAMES       ( 1L <<  9 )
#define FT_FACE_FLAG_FIXED_WIDTH       ( 1L <<  2 )
#define FT_FACE_FLAG_VERTICAL          ( 1L <<  5 )
#define TT_FACE_HAS_KERNING( face )  ( (face)->kern_avail_bits != 0 )
#define FT_FACE_FLAG_KERNING           ( 1L <<  6 )
#define TT_FACE_FLAG_VAR_FVAR  ( 1 << 0 )
#define TTAG_gvar  FT_MAKE_TAG( 'g', 'v', 'a', 'r' )
#define FT_FACE_FLAG_MULTIPLE_MASTERS  ( 1L <<  8 )
#define FT_STYLE_FLAG_ITALIC  ( 1 << 0 )
#define FT_STYLE_FLAG_BOLD    ( 1 << 1 )
#define TT_PLATFORM_ISO            2
#define TT_PLATFORM_APPLE_UNICODE  0
#define TT_PLATFORM_MACINTOSH      1
#define TT_MAC_ID_ROMAN                 0
#define TT_PLATFORM_MICROSOFT      3
#define TT_MS_ID_SYMBOL_CS    0
#define TT_MS_ID_UCS_4       10
#define TT_MS_ID_UNICODE_CS   1
#define TT_MS_ID_SJIS         2
#define TT_MS_ID_PRC          3
#define TT_MS_ID_BIG_5        4
#define TT_MS_ID_WANSUNG      5
#define TT_MS_ID_JOHAB        6
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define FT_MEM_RENEW_ARRAY( ptr, cursz, newsz )                     \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 (FT_Long)(cursz),  \
                                                 (FT_Long)(newsz),  \
                                                 (ptr),             \
                                                 &error ) )
#define FT_RENEW_ARRAY( ptr, curcnt, newcnt )                           \
          FT_MEM_SET_ERROR( FT_MEM_RENEW_ARRAY( ptr, curcnt, newcnt ) )
#define FT_FACE_FLAG_FIXED_SIZES       ( 1L <<  1 )
#define FT_HAS_FIXED_SIZES( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_FIXED_SIZES )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Hmtx_Table_Missing = 0x93,
  FT_Err_Horiz_Header_Missing = 0x8f,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Table = 8,
  FT_Err_No_Unicode_Glyph_Name = 0xa3,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Table_Missing = 0x8e
};

typedef unsigned __int64 size_t;
typedef unsigned int FT_UInt32;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
};
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned char  unk0x00C[0x24]; /* 0x00C */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef signed long FT_Pos;
typedef struct FT_BBox_
{
  FT_Pos xMin, yMin; /* 0x000 */
  FT_Pos xMax, yMax; /* 0x008 */
} FT_BBox;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
typedef FT_UInt32 FT_Tag;
typedef char FT_String;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_Bitmap_Size_
{
  FT_Short height; /* 0x000 */
  FT_Short width;  /* 0x002 */
  FT_Pos size;     /* 0x004 */
  FT_Pos x_ppem;   /* 0x008 */
  FT_Pos y_ppem;   /* 0x00C */
} FT_Bitmap_Size;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_CharMapRec_* FT_CharMap;
typedef enum FT_Encoding_
  {
    FT_ENCODING_NONE = ( ( (FT_UInt32)(0) << 24 ) | ( (FT_UInt32)(0) << 16 ) | ( (FT_UInt32)(0) << 8 ) | (FT_UInt32)(0) ),
    FT_ENCODING_MS_SYMBOL = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('y') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('b') ),
    FT_ENCODING_UNICODE = ( ( (FT_UInt32)('u') << 24 ) | ( (FT_UInt32)('n') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('c') ),
    FT_ENCODING_SJIS = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('j') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_PRC = ( ( (FT_UInt32)('g') << 24 ) | ( (FT_UInt32)('b') << 16 ) | ( (FT_UInt32)(' ') << 8 ) | (FT_UInt32)(' ') ),
    FT_ENCODING_BIG5 = ( ( (FT_UInt32)('b') << 24 ) | ( (FT_UInt32)('i') << 16 ) | ( (FT_UInt32)('g') << 8 ) | (FT_UInt32)('5') ),
    FT_ENCODING_WANSUNG = ( ( (FT_UInt32)('w') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('n') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_JOHAB = ( ( (FT_UInt32)('j') << 24 ) | ( (FT_UInt32)('o') << 16 ) | ( (FT_UInt32)('h') << 8 ) | (FT_UInt32)('a') ),
    FT_ENCODING_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_SJIS = FT_ENCODING_SJIS,
    FT_ENCODING_MS_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_BIG5 = FT_ENCODING_BIG5,
    FT_ENCODING_MS_WANSUNG = FT_ENCODING_WANSUNG,
    FT_ENCODING_MS_JOHAB = FT_ENCODING_JOHAB,
    FT_ENCODING_ADOBE_STANDARD = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('O') << 8 ) | (FT_UInt32)('B') ),
    FT_ENCODING_ADOBE_EXPERT = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('E') ),
    FT_ENCODING_ADOBE_CUSTOM = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('C') ),
    FT_ENCODING_ADOBE_LATIN_1 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('1') ),
    FT_ENCODING_OLD_LATIN_2 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('2') ),
    FT_ENCODING_APPLE_ROMAN = ( ( (FT_UInt32)('a') << 24 ) | ( (FT_UInt32)('r') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('n') )
  } FT_Encoding;
typedef struct FT_CharMapRec_
{
  FT_Face face;          /* 0x000 */
  FT_Encoding encoding;  /* 0x008 */
  FT_UShort platform_id; /* 0x00C */
  FT_UShort encoding_id; /* 0x00E */
} FT_CharMapRec;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];    /* 0x000 */
  FT_Long face_flags;              /* 0x008 */
  FT_Long style_flags;             /* 0x00C */
  FT_Long num_glyphs;              /* 0x010 */
  unsigned char  unk0x014[0x4];    /* 0x014 */
  FT_String* family_name;          /* 0x018 */
  FT_String* style_name;           /* 0x020 */
  FT_Int num_fixed_sizes;          /* 0x028 */
  unsigned char  unk0x02C[0x4];    /* 0x02C */
  FT_Bitmap_Size* available_sizes; /* 0x030 */
  FT_Int num_charmaps;             /* 0x038 */
  unsigned char  unk0x03C[0x4];    /* 0x03C */
  FT_CharMap* charmaps;            /* 0x040 */
  unsigned char  unk0x048[0x10];   /* 0x048 */
  FT_BBox bbox;                    /* 0x058 */
  FT_UShort units_per_EM;          /* 0x068 */
  FT_Short ascender;               /* 0x06A */
  FT_Short descender;              /* 0x06C */
  FT_Short height;                 /* 0x06E */
  FT_Short max_advance_width;      /* 0x070 */
  FT_Short max_advance_height;     /* 0x072 */
  FT_Short underline_position;     /* 0x074 */
  FT_Short underline_thickness;    /* 0x076 */
  unsigned char  unk0x078[0x8];    /* 0x078 */
  FT_Size size;                    /* 0x080 */
  unsigned char  unk0x088[0x10];   /* 0x088 */
  FT_Memory memory;                /* 0x098 */
  FT_Stream stream;                /* 0x0A0 */
  unsigned char  unk0x0A8[0x30];   /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  FT_UShort x_ppem;             /* 0x000 */
  FT_UShort y_ppem;             /* 0x002 */
  unsigned char  unk0x004[0x8]; /* 0x004 */
  FT_Pos ascender;              /* 0x00C */
  FT_Pos descender;             /* 0x010 */
  FT_Pos height;                /* 0x014 */
  unsigned char  unk0x018[0x4]; /* 0x018 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x38]; /* 0x008 */
} FT_SizeRec;
typedef struct FT_Parameter_
{
  FT_ULong tag;                 /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
} FT_Parameter;
typedef struct FT_CMapRec_* FT_CMap;
typedef const struct FT_CMap_ClassRec_* FT_CMap_Class;
typedef struct FT_CMapRec_  FT_CMapRec;
typedef struct FT_CMap_ClassRec_
{
  FT_ULong size;                 /* 0x000 */
  unsigned char  unk0x004[0x4C]; /* 0x004 */
} FT_CMap_ClassRec;
typedef struct TT_Header_
{
  unsigned char  unk0x000[0x12]; /* 0x000 */
  FT_UShort Units_Per_EM;        /* 0x012 */
  unsigned char  unk0x014[0x10]; /* 0x014 */
  FT_Short xMin;                 /* 0x024 */
  FT_Short yMin;                 /* 0x026 */
  FT_Short xMax;                 /* 0x028 */
  FT_Short yMax;                 /* 0x02A */
  FT_UShort Mac_Style;           /* 0x02C */
  unsigned char  unk0x02E[0xA];  /* 0x02E */
} TT_Header;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  FT_Short Line_Gap;             /* 0x008 */
  FT_UShort advance_Width_Max;   /* 0x00A */
  unsigned char  unk0x00C[0x2C]; /* 0x00C */
} TT_HoriHeader;
typedef struct TT_VertHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  FT_Short Line_Gap;             /* 0x008 */
  FT_UShort advance_Height_Max;  /* 0x00A */
  unsigned char  unk0x00C[0x2C]; /* 0x00C */
} TT_VertHeader;
typedef struct TT_OS2_
{
  FT_UShort version;             /* 0x000 */
  FT_Short xAvgCharWidth;        /* 0x002 */
  unsigned char  unk0x004[0x3C]; /* 0x004 */
  FT_UShort fsSelection;         /* 0x040 */
  unsigned char  unk0x042[0x4];  /* 0x042 */
  FT_Short sTypoAscender;        /* 0x046 */
  FT_Short sTypoDescender;       /* 0x048 */
  FT_Short sTypoLineGap;         /* 0x04A */
  FT_UShort usWinAscent;         /* 0x04C */
  FT_UShort usWinDescent;        /* 0x04E */
  unsigned char  unk0x050[0x18]; /* 0x050 */
} TT_OS2;
typedef struct TT_Postscript_
{
  FT_Fixed FormatType;           /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Short underlinePosition;    /* 0x008 */
  FT_Short underlineThickness;   /* 0x00A */
  FT_ULong isFixedPitch;         /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
} TT_Postscript;
typedef struct TT_MaxProfile_
{
  FT_Fixed version;              /* 0x000 */
  FT_UShort numGlyphs;           /* 0x004 */
  unsigned char  unk0x006[0x1A]; /* 0x006 */
} TT_MaxProfile;
typedef struct TT_TableRec_
{
  FT_ULong Tag;                 /* 0x000 */
  unsigned char  unk0x004[0x8]; /* 0x004 */
  FT_ULong Length;              /* 0x00C */
} TT_TableRec, *TT_Table;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Loader_GotoTableFunc)( TT_Face face, FT_ULong tag, FT_Stream stream, FT_ULong* length );
typedef enum TT_SbitTableType_
  {
    TT_SBIT_TABLE_TYPE_NONE = 0,
    TT_SBIT_TABLE_TYPE_EBLC,
    TT_SBIT_TABLE_TYPE_CBLC,
    TT_SBIT_TABLE_TYPE_SBIX,
    TT_SBIT_TABLE_TYPE_MAX
  } TT_SbitTableType;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                    /* 0x000 */
  unsigned char  unk0x0D8[0x18];      /* 0x0D8 */
  FT_ULong format_tag;                /* 0x0F0 */
  FT_UShort num_tables;               /* 0x0F4 */
  unsigned char  unk0x0F6[0x2];       /* 0x0F6 */
  TT_Table dir_tables;                /* 0x0F8 */
  TT_Header header;                   /* 0x100 */
  TT_HoriHeader horizontal;           /* 0x138 */
  TT_MaxProfile max_profile;          /* 0x170 */
  FT_Bool vertical_info;              /* 0x190 */
  unsigned char  unk0x191[0x7];       /* 0x191 */
  TT_VertHeader vertical;             /* 0x198 */
  unsigned char  unk0x1D0[0x38];      /* 0x1D0 */
  TT_OS2 os2;                         /* 0x208 */
  TT_Postscript postscript;           /* 0x270 */
  unsigned char  unk0x290[0x10];      /* 0x290 */
  TT_Loader_GotoTableFunc goto_table; /* 0x2A0 */
  unsigned char  unk0x2A8[0x28];      /* 0x2A8 */
  void* sfnt;                         /* 0x2D0 */
  unsigned char  unk0x2D8[0x100];     /* 0x2D8 */
  FT_UInt32 variation_support;        /* 0x3D8 */
  unsigned char  unk0x3DC[0x50];      /* 0x3DC */
  TT_SbitTableType sbit_table_type;   /* 0x42C */
  FT_UInt sbit_num_strikes;           /* 0x430 */
  unsigned char  unk0x434[0x4];       /* 0x434 */
  FT_UInt* sbit_strike_map;           /* 0x438 */
  unsigned char  unk0x440[0x10];      /* 0x440 */
  FT_UInt32 kern_avail_bits;          /* 0x450 */
  unsigned char  unk0x454[0x3C];      /* 0x454 */
} TT_FaceRec;
typedef FT_Error (*TT_Load_Strike_Metrics_Func)( TT_Face face, FT_ULong strike_index, FT_Size_Metrics* metrics );
typedef FT_Error (*TT_Load_Metrics_Func)( TT_Face face, FT_Stream stream, FT_Bool vertical );
typedef FT_Error (*TT_Load_Table_Func)( TT_Face face, FT_Stream stream );
typedef struct SFNT_Interface_
{
  TT_Loader_GotoTableFunc goto_table;              /* 0x000 */
  unsigned char  unk0x008[0x28];                   /* 0x008 */
  TT_Load_Table_Func load_head;                    /* 0x030 */
  TT_Load_Metrics_Func load_hhea;                  /* 0x038 */
  TT_Load_Table_Func load_cmap;                    /* 0x040 */
  TT_Load_Table_Func load_maxp;                    /* 0x048 */
  TT_Load_Table_Func load_os2;                     /* 0x050 */
  TT_Load_Table_Func load_post;                    /* 0x058 */
  TT_Load_Table_Func load_name;                    /* 0x060 */
  unsigned char  unk0x068[0x8];                    /* 0x068 */
  TT_Load_Table_Func load_kern;                    /* 0x070 */
  TT_Load_Table_Func load_gasp;                    /* 0x078 */
  TT_Load_Table_Func load_pclt;                    /* 0x080 */
  TT_Load_Table_Func load_bhed;                    /* 0x088 */
  unsigned char  unk0x090[0x28];                   /* 0x090 */
  TT_Load_Metrics_Func load_hmtx;                  /* 0x0B8 */
  TT_Load_Table_Func load_eblc;                    /* 0x0C0 */
  unsigned char  unk0x0C8[0x10];                   /* 0x0C8 */
  TT_Load_Strike_Metrics_Func load_strike_metrics; /* 0x0D8 */
  unsigned char  unk0x0E0[0x18];                   /* 0x0E0 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef struct TT_CMap_ClassRec_  TT_CMap_ClassRec;

// FT_CMap_New
FT_Error sub_00000001409D8670(FT_CMap_Class clazz, FT_Pointer init_data, FT_CharMap charmap, FT_CMap *acmap);   // 0x00000001409D8670
// tt_face_get_name
FT_Error sub_00000001409E5C90(TT_Face face, FT_UShort nameid, FT_String** name);   // 0x00000001409E5C90
// iblis: differs FreeType 2.9.1 declares it with these types; the ABI is the same
// tt_face_build_cmaps
FT_Error sub_00000001409EC000(TT_Face face);   // 0x00000001409EC000
extern "C" const TT_CMap_ClassRec tt_cmap_unicode_class_rec;   // 0x000000014165F960

static __forceinline TT_Table tt_face_lookup_table(TT_Face face, FT_ULong tag)
{
  TT_Table  entry;
  TT_Table  limit;

  FT_TRACE4(( "tt_face_lookup_table: %08p, `%c%c%c%c' -- ",
              face,
              (FT_Char)( tag >> 24 ),
              (FT_Char)( tag >> 16 ),
              (FT_Char)( tag >> 8  ),
              (FT_Char)( tag       ) ));

  entry = face->dir_tables;
  limit = entry + face->num_tables;

  for ( ; entry < limit; entry++ )
  {
    /* For compatibility with Windows, we consider    */
    /* zero-length tables the same as missing tables. */
    if ( entry->Tag == tag )
    {
      if ( entry->Length != 0 )
      {
        FT_TRACE4(( "found table.\n" ));
        return entry;
      }
    }
  }

  return NULL;
}

static __forceinline FT_Encoding sfnt_find_encoding(int platform_id, int encoding_id)
{
  typedef struct  TEncoding_
  {
    int          platform_id;
    int          encoding_id;
    FT_Encoding  encoding;

  } TEncoding;

  static
  const TEncoding  tt_encodings[] =
  {
    { TT_PLATFORM_ISO,           -1,                  FT_ENCODING_UNICODE },

    { TT_PLATFORM_APPLE_UNICODE, -1,                  FT_ENCODING_UNICODE },

    { TT_PLATFORM_MACINTOSH,     TT_MAC_ID_ROMAN,     FT_ENCODING_APPLE_ROMAN },

    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_SYMBOL_CS,  FT_ENCODING_MS_SYMBOL },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_UCS_4,      FT_ENCODING_UNICODE },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_UNICODE_CS, FT_ENCODING_UNICODE },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_SJIS,       FT_ENCODING_SJIS },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_PRC,        FT_ENCODING_PRC },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_BIG_5,      FT_ENCODING_BIG5 },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_WANSUNG,    FT_ENCODING_WANSUNG },
    { TT_PLATFORM_MICROSOFT,     TT_MS_ID_JOHAB,      FT_ENCODING_JOHAB }
  };

  const TEncoding  *cur, *limit;

  cur   = tt_encodings;
  limit = cur + sizeof ( tt_encodings ) / sizeof ( tt_encodings[0] );

  for ( ; cur < limit; cur++ )
  {
    if ( cur->platform_id == platform_id )
    {
      if ( cur->encoding_id == encoding_id ||
           cur->encoding_id == -1          )
        return cur->encoding;
    }
  }

  return FT_ENCODING_NONE;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  /* Note that we now accept `item_size == 0' as a valid parameter, in
   * order to cover very weird cases where an ALLOC_MULT macro would be
   * called.
   */
  if ( cur_count < 0 || new_count < 0 || item_size < 0 )
  {
    /* may help catch/prevent nasty security issues */
    error = FT_Err_Invalid_Argument;
  }
  else if ( new_count == 0 || item_size == 0 )
  {
    ft_mem_free( memory, block );
    block = NULL;
  }
  else if ( new_count > FT_INT_MAX / item_size )
  {
    error = FT_Err_Array_Too_Large;
  }
  else if ( cur_count == 0 )
  {
    FT_ASSERT( !block );

    block = memory->alloc( memory, new_count * item_size );
    if ( block == NULL )
      error = FT_Err_Out_Of_Memory;
  }
  else
  {
    FT_Pointer  block2;
    FT_Long     cur_size = cur_count * item_size;
    FT_Long     new_size = new_count * item_size;

    block2 = memory->realloc( memory, cur_size, new_size, block );
    if ( !block2 )
      error = FT_Err_Out_Of_Memory;
    else
      block = block2;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  block = ft_mem_qrealloc( memory, item_size,
                           cur_count, new_count, block, &error );
  if ( !error && new_count > cur_count )
    FT_MEM_ZERO( (char*)block + cur_count * item_size,
                 ( new_count - cur_count ) * item_size );

  *p_error = error;
  return block;
}

// 0x00000001409E7490
FT_Error sub_00000001409E7490(FT_Stream stream, TT_Face face, FT_Int face_instance_index, FT_Int num_params, FT_Parameter* params)
{
  FT_Error      error;
  FT_Error      psnames_error;
  FT_Bool       has_outline;
  FT_Bool       is_apple_sbit;
  FT_Bool       is_apple_sbix;
  FT_Bool       has_CBLC;
  FT_Bool       has_CBDT;
  FT_Bool       ignore_typographic_family    = FALSE;
  FT_Bool       ignore_typographic_subfamily = FALSE;

  SFNT_Service  sfnt = (SFNT_Service)face->sfnt;

  FT_UNUSED( face_instance_index );

  /* Check parameters */

  {
    FT_Int  i;

    for ( i = 0; i < num_params; i++ )
    {
      if ( params[i].tag == FT_PARAM_TAG_IGNORE_TYPOGRAPHIC_FAMILY )
        ignore_typographic_family = TRUE;
      else if ( params[i].tag == FT_PARAM_TAG_IGNORE_TYPOGRAPHIC_SUBFAMILY )
        ignore_typographic_subfamily = TRUE;
    }
  }

  /* Load tables */

  /* We now support two SFNT-based bitmapped font formats.  They */
  /* are recognized easily as they do not include a `glyf'       */
  /* table.                                                      */
  /*                                                             */
  /* The first format comes from Apple, and uses a table named   */
  /* `bhed' instead of `head' to store the font header (using    */
  /* the same format).  It also doesn't include horizontal and   */
  /* vertical metrics tables (i.e. `hhea' and `vhea' tables are  */
  /* missing).                                                   */
  /*                                                             */
  /* The other format comes from Microsoft, and is used with     */
  /* WinCE/PocketPC.  It looks like a standard TTF, except that  */
  /* it doesn't contain outlines.                                */
  /*                                                             */

  FT_TRACE2(( "sub_00000001409E7490: %08p\n\n", face ));

  /* do we have outlines in there? */
  has_outline = FT_BOOL( tt_face_lookup_table( face, TTAG_glyf ) ||
                         tt_face_lookup_table( face, TTAG_CFF )  ||
                         tt_face_lookup_table( face, TTAG_CFF2 ) );

  is_apple_sbit = 0;
  is_apple_sbix = !face->goto_table( face, TTAG_sbix, stream, 0 );

  /* Apple 'sbix' color bitmaps are rendered scaled and then the 'glyf'
   * outline rendered on top.  We don't support that yet, so just ignore
   * the 'glyf' outline and advertise it as a bitmap-only font. */
  if ( is_apple_sbix )
    has_outline = FALSE;

  /* if this font doesn't contain outlines, we try to load */
  /* a `bhed' table                                        */
  if ( !has_outline && sfnt->load_bhed )
  {
    LOAD_( bhed );
    is_apple_sbit = FT_BOOL( !error );
  }

  /* load the font header (`head' table) if this isn't an Apple */
  /* sbit font file                                             */
  if ( !is_apple_sbit || is_apple_sbix )
  {
    LOAD_( head );
    if ( error )
      goto Exit;
  }

  has_CBLC = !face->goto_table( face, TTAG_CBLC, stream, 0 );
  has_CBDT = !face->goto_table( face, TTAG_CBDT, stream, 0 );

  /* Ignore outlines for CBLC/CBDT fonts. */
  if ( has_CBLC || has_CBDT )
    has_outline = FALSE;

  /* OpenType 1.8.2 introduced limits to this value;    */
  /* however, they make sense for older SFNT fonts also */
  if ( face->header.Units_Per_EM <    16 ||
       face->header.Units_Per_EM > 16384 )
  {
    error = FT_Err_Invalid_Table;

    goto Exit;
  }

  /* the following tables are often not present in embedded TrueType */
  /* fonts within PDF documents, so don't check for them.            */
  LOAD_( maxp );
  LOAD_( cmap );

  /* the following tables are optional in PCL fonts -- */
  /* don't check for errors                            */
  LOAD_( name );
  LOAD_( post );

  psnames_error = error;

  /* do not load the metrics headers and tables if this is an Apple */
  /* sbit font file                                                 */
  if ( !is_apple_sbit )
  {
    /* load the `hhea' and `hmtx' tables */
    LOADM_( hhea, 0 );
    if ( !error )
    {
      LOADM_( hmtx, 0 );
      if ( FT_ERR_EQ( error, Table_Missing ) )
      {
        error = FT_Err_Hmtx_Table_Missing;

      }
    }
    else if ( FT_ERR_EQ( error, Table_Missing ) )
    {
      /* No `hhea' table necessary for SFNT Mac fonts. */
      if ( face->format_tag == TTAG_true )
      {
        FT_TRACE2(( "This is an SFNT Mac font.\n" ));

        has_outline = 0;
        error       = FT_Err_Ok;
      }
      else
      {
        error = FT_Err_Horiz_Header_Missing;

      }
    }

    if ( error )
      goto Exit;

    /* try to load the `vhea' and `vmtx' tables */
    LOADM_( hhea, 1 );
    if ( !error )
    {
      LOADM_( hmtx, 1 );
      if ( !error )
        face->vertical_info = 1;
    }

    if ( error && FT_ERR_NEQ( error, Table_Missing ) )
      goto Exit;

    LOAD_( os2 );
    if ( error )
    {
      /* we treat the table as missing if there are any errors */
      face->os2.version = 0xFFFFU;
    }
  }

  /* the optional tables */

  /* embedded bitmap support */
  if ( sfnt->load_eblc )
    LOAD_( eblc );

  /* consider the pclt, kerning, and gasp tables as optional */
  LOAD_( pclt );
  LOAD_( gasp );
  LOAD_( kern );

  face->root.num_glyphs = face->max_profile.numGlyphs;

  /* Bit 8 of the `fsSelection' field in the `OS/2' table denotes  */
  /* a WWS-only font face.  `WWS' stands for `weight', width', and */
  /* `slope', a term used by Microsoft's Windows Presentation      */
  /* Foundation (WPF).  This flag has been introduced in version   */
  /* 1.5 of the OpenType specification (May 2008).                 */

  face->root.family_name = NULL;
  face->root.style_name  = NULL;
  if ( face->os2.version != 0xFFFFU && face->os2.fsSelection & 256 )
  {
    if ( !ignore_typographic_family )
      GET_NAME( TYPOGRAPHIC_FAMILY, &face->root.family_name );
    if ( !face->root.family_name )
      GET_NAME( FONT_FAMILY, &face->root.family_name );

    if ( !ignore_typographic_subfamily )
      GET_NAME( TYPOGRAPHIC_SUBFAMILY, &face->root.style_name );
    if ( !face->root.style_name )
      GET_NAME( FONT_SUBFAMILY, &face->root.style_name );
  }
  else
  {
    GET_NAME( WWS_FAMILY, &face->root.family_name );
    if ( !face->root.family_name && !ignore_typographic_family )
      GET_NAME( TYPOGRAPHIC_FAMILY, &face->root.family_name );
    if ( !face->root.family_name )
      GET_NAME( FONT_FAMILY, &face->root.family_name );

    GET_NAME( WWS_SUBFAMILY, &face->root.style_name );
    if ( !face->root.style_name && !ignore_typographic_subfamily )
      GET_NAME( TYPOGRAPHIC_SUBFAMILY, &face->root.style_name );
    if ( !face->root.style_name )
      GET_NAME( FONT_SUBFAMILY, &face->root.style_name );
  }

  /* now set up root fields */
  {
    FT_Face  root  = &face->root;
    FT_Long  flags = root->face_flags;

    /*********************************************************************/
    /*                                                                   */
    /* Compute face flags.                                               */
    /*                                                                   */
    if ( face->sbit_table_type == TT_SBIT_TABLE_TYPE_CBLC ||
         face->sbit_table_type == TT_SBIT_TABLE_TYPE_SBIX )
      flags |= FT_FACE_FLAG_COLOR;      /* color glyphs */

    if ( has_outline == TRUE )
      flags |= FT_FACE_FLAG_SCALABLE;   /* scalable outlines */

    /* The sfnt driver only supports bitmap fonts natively, thus we */
    /* don't set FT_FACE_FLAG_HINTER.                               */
    flags |= FT_FACE_FLAG_SFNT       |  /* SFNT file format  */
             FT_FACE_FLAG_HORIZONTAL;   /* horizontal data   */

    if ( !psnames_error                             &&
         face->postscript.FormatType != 0x00030000L )
      flags |= FT_FACE_FLAG_GLYPH_NAMES;

    /* fixed width font? */
    if ( face->postscript.isFixedPitch )
      flags |= FT_FACE_FLAG_FIXED_WIDTH;

    /* vertical information? */
    if ( face->vertical_info )
      flags |= FT_FACE_FLAG_VERTICAL;

    /* kerning available ? */
    if ( TT_FACE_HAS_KERNING( face ) )
      flags |= FT_FACE_FLAG_KERNING;

    /* Don't bother to load the tables unless somebody asks for them. */
    /* No need to do work which will (probably) not be used.          */
    if ( face->variation_support & TT_FACE_FLAG_VAR_FVAR )
    {
      if ( tt_face_lookup_table( face, TTAG_glyf ) != 0 &&
           tt_face_lookup_table( face, TTAG_gvar ) != 0 )
        flags |= FT_FACE_FLAG_MULTIPLE_MASTERS;
      if ( tt_face_lookup_table( face, TTAG_CFF2 ) != 0 )
        flags |= FT_FACE_FLAG_MULTIPLE_MASTERS;
    }

    root->face_flags = flags;

    /*********************************************************************/
    /*                                                                   */
    /* Compute style flags.                                              */
    /*                                                                   */

    flags = 0;
    if ( has_outline == TRUE && face->os2.version != 0xFFFFU )
    {
      /* We have an OS/2 table; use the `fsSelection' field.  Bit 9 */
      /* indicates an oblique font face.  This flag has been        */
      /* introduced in version 1.5 of the OpenType specification.   */

      if ( face->os2.fsSelection & 512 )       /* bit 9 */
        flags |= FT_STYLE_FLAG_ITALIC;
      else if ( face->os2.fsSelection & 1 )    /* bit 0 */
        flags |= FT_STYLE_FLAG_ITALIC;

      if ( face->os2.fsSelection & 32 )        /* bit 5 */
        flags |= FT_STYLE_FLAG_BOLD;
    }
    else
    {
      /* this is an old Mac font, use the header field */

      if ( face->header.Mac_Style & 1 )
        flags |= FT_STYLE_FLAG_BOLD;

      if ( face->header.Mac_Style & 2 )
        flags |= FT_STYLE_FLAG_ITALIC;
    }

    root->style_flags |= flags;

    /*********************************************************************/
    /*                                                                   */
    /* Polish the charmaps.                                              */
    /*                                                                   */
    /*   Try to set the charmap encoding according to the platform &     */
    /*   encoding ID of each charmap.  Emulate Unicode charmap if one    */
    /*   is missing.                                                     */
    /*                                                                   */

    sub_00000001409EC000( face );  /* ignore errors */

    /* set the encoding fields */
    {
      FT_Int   m;
      FT_Bool  has_unicode = FALSE;

      for ( m = 0; m < root->num_charmaps; m++ )
      {
        FT_CharMap  charmap = root->charmaps[m];

        charmap->encoding = sfnt_find_encoding( charmap->platform_id,
                                                charmap->encoding_id );

        if ( charmap->encoding == FT_ENCODING_UNICODE   ||
             charmap->encoding == FT_ENCODING_MS_SYMBOL )  /* PUA */
          has_unicode = TRUE;
      }

      /* synthesize Unicode charmap if one is missing */
      if ( !has_unicode )
      {
        FT_CharMapRec cmaprec;

        cmaprec.face        = root;
        cmaprec.platform_id = TT_PLATFORM_MICROSOFT;
        cmaprec.encoding_id = TT_MS_ID_UNICODE_CS;
        cmaprec.encoding    = FT_ENCODING_UNICODE;

        error = sub_00000001409D8670( (FT_CMap_Class)&tt_cmap_unicode_class_rec,
                             NULL, &cmaprec, NULL );
        if ( error                                      &&
             FT_ERR_NEQ( error, No_Unicode_Glyph_Name ) )
          goto Exit;
        error = FT_Err_Ok;

      }
    }

    /*
     *  Now allocate the root array of FT_Bitmap_Size records and
     *  populate them.  Unfortunately, it isn't possible to indicate bit
     *  depths in the FT_Bitmap_Size record.  This is a design error.
     */
    {
      FT_UInt  count;

      count = face->sbit_num_strikes;

      if ( count > 0 )
      {
        FT_Memory        memory   = face->root.stream->memory;
        FT_UShort        em_size  = face->header.Units_Per_EM;
        FT_Short         avgwidth = face->os2.xAvgCharWidth;
        FT_Size_Metrics  metrics;

        FT_UInt*  sbit_strike_map = NULL;
        FT_UInt   strike_idx, bsize_idx;

        if ( em_size == 0 || face->os2.version == 0xFFFFU )
        {
          avgwidth = 1;
          em_size = 1;
        }

        /* to avoid invalid strike data in the `available_sizes' field */
        /* of `FT_Face', we map `available_sizes' indices to strike    */
        /* indices                                                     */
        if ( FT_NEW_ARRAY( root->available_sizes, count ) ||
             FT_NEW_ARRAY( sbit_strike_map, count ) )
          goto Exit;

        bsize_idx = 0;
        for ( strike_idx = 0; strike_idx < count; strike_idx++ )
        {
          FT_Bitmap_Size*  bsize = root->available_sizes + bsize_idx;

          error = sfnt->load_strike_metrics( face, strike_idx, &metrics );
          if ( error )
            continue;

          bsize->height = (FT_Short)( metrics.height >> 6 );
          bsize->width  = (FT_Short)(
            ( avgwidth * metrics.x_ppem + em_size / 2 ) / em_size );

          bsize->x_ppem = metrics.x_ppem << 6;
          bsize->y_ppem = metrics.y_ppem << 6;

          /* assume 72dpi */
          bsize->size   = metrics.y_ppem << 6;

          /* only use strikes with valid PPEM values */
          if ( bsize->x_ppem && bsize->y_ppem )
            sbit_strike_map[bsize_idx++] = strike_idx;
        }

        /* reduce array size to the actually used elements */
        (void)FT_RENEW_ARRAY( sbit_strike_map, count, bsize_idx );

        /* from now on, all strike indices are mapped */
        /* using `sbit_strike_map'                    */
        if ( bsize_idx )
        {
          face->sbit_strike_map = sbit_strike_map;

          root->face_flags     |= FT_FACE_FLAG_FIXED_SIZES;
          root->num_fixed_sizes = (FT_Int)bsize_idx;
        }
      }
    }

    /* a font with no bitmaps and no outlines is scalable; */
    /* it has only empty glyphs then                       */
    if ( !FT_HAS_FIXED_SIZES( root ) && !FT_IS_SCALABLE( root ) )
      root->face_flags |= FT_FACE_FLAG_SCALABLE;

    /*********************************************************************/
    /*                                                                   */
    /*  Set up metrics.                                                  */
    /*                                                                   */
    if ( FT_IS_SCALABLE( root ) )
    {
      /* XXX What about if outline header is missing */
      /*     (e.g. sfnt wrapped bitmap)?             */
      root->bbox.xMin    = face->header.xMin;
      root->bbox.yMin    = face->header.yMin;
      root->bbox.xMax    = face->header.xMax;
      root->bbox.yMax    = face->header.yMax;
      root->units_per_EM = face->header.Units_Per_EM;

      /* XXX: Computing the ascender/descender/height is very different */
      /*      from what the specification tells you.  Apparently, we    */
      /*      must be careful because                                   */
      /*                                                                */
      /*      - not all fonts have an OS/2 table; in this case, we take */
      /*        the values in the horizontal header.  However, these    */
      /*        values very often are not reliable.                     */
      /*                                                                */
      /*      - otherwise, the correct typographic values are in the    */
      /*        sTypoAscender, sTypoDescender & sTypoLineGap fields.    */
      /*                                                                */
      /*        However, certain fonts have these fields set to 0.      */
      /*        Rather, they have usWinAscent & usWinDescent correctly  */
      /*        set (but with different values).                        */
      /*                                                                */
      /*      As an example, Arial Narrow is implemented through four   */
      /*      files ARIALN.TTF, ARIALNI.TTF, ARIALNB.TTF & ARIALNBI.TTF */
      /*                                                                */
      /*      Strangely, all fonts have the same values in their        */
      /*      sTypoXXX fields, except ARIALNB which sets them to 0.     */
      /*                                                                */
      /*      On the other hand, they all have different                */
      /*      usWinAscent/Descent values -- as a conclusion, the OS/2   */
      /*      table cannot be used to compute the text height reliably! */
      /*                                                                */

      /* The ascender and descender are taken from the `hhea' table. */
      /* If zero, they are taken from the `OS/2' table.              */

      root->ascender  = face->horizontal.Ascender;
      root->descender = face->horizontal.Descender;

      root->height = root->ascender - root->descender +
                     face->horizontal.Line_Gap;

      if ( !( root->ascender || root->descender ) )
      {
        if ( face->os2.version != 0xFFFFU )
        {
          if ( face->os2.sTypoAscender || face->os2.sTypoDescender )
          {
            root->ascender  = face->os2.sTypoAscender;
            root->descender = face->os2.sTypoDescender;

            root->height = root->ascender - root->descender +
                           face->os2.sTypoLineGap;
          }
          else
          {
            root->ascender  =  (FT_Short)face->os2.usWinAscent;
            root->descender = -(FT_Short)face->os2.usWinDescent;

            root->height = root->ascender - root->descender;
          }
        }
      }

      root->max_advance_width  =
        (FT_Short)face->horizontal.advance_Width_Max;
      root->max_advance_height =
        (FT_Short)( face->vertical_info ? face->vertical.advance_Height_Max
                                        : root->height );

      /* See https://www.microsoft.com/typography/otspec/post.htm -- */
      /* Adjust underline position from top edge to centre of        */
      /* stroke to convert TrueType meaning to FreeType meaning.     */
      root->underline_position  = face->postscript.underlinePosition -
                                  face->postscript.underlineThickness / 2;
      root->underline_thickness = face->postscript.underlineThickness;
    }

  }

Exit:
  FT_TRACE2(( "sub_00000001409E7490: done\n" ));

  return error;
}
