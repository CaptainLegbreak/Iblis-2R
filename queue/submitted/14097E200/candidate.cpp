// iblis: lang:c
// src/psaux/psaux.c of FreeType 2.9.1 (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and contributors), preprocessed and cut to what the function needs.
#define _CRT_SECURE_NO_WARNINGS
#include <stddef.h>
#include <limits.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <setjmp.h>
#include <stdarg.h>

typedef struct FT_MemoryRec_* FT_Memory;
typedef void*
  (*FT_Alloc_Func)( FT_Memory memory,
                    long size );
typedef void
  (*FT_Free_Func)( FT_Memory memory,
                   void* block );
typedef void*
  (*FT_Realloc_Func)( FT_Memory memory,
                      long cur_size,
                      long new_size,
                      void* block );
struct FT_MemoryRec_
  {
    void* user;
    FT_Alloc_Func alloc;
    FT_Free_Func free;
    FT_Realloc_Func realloc;
  };
typedef signed long FT_Pos;
typedef struct FT_BBox_
  {
    FT_Pos xMin, yMin;
    FT_Pos xMax, yMax;
  } FT_BBox;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
enum {
  FT_Err_Ok = 0x00,
  FT_Err_Max };
typedef struct AFM_TrackKernRec_
  {
    FT_Int degree;
    FT_Fixed min_ptsize;
    FT_Fixed min_kern;
    FT_Fixed max_ptsize;
    FT_Fixed max_kern;
  } AFM_TrackKernRec, *AFM_TrackKern;
typedef struct AFM_KernPairRec_
  {
    FT_UInt index1;
    FT_UInt index2;
    FT_Int x;
    FT_Int y;
  } AFM_KernPairRec, *AFM_KernPair;
typedef struct AFM_FontInfoRec_
  {
    FT_Bool IsCIDFont;
    FT_BBox FontBBox;
    FT_Fixed Ascender;
    FT_Fixed Descender;
    AFM_TrackKern TrackKerns;
    FT_UInt NumTrackKern;
    AFM_KernPair KernPairs;
    FT_UInt NumKernPair;
  } AFM_FontInfoRec, *AFM_FontInfo;
typedef struct AFM_ParserRec_* AFM_Parser;
typedef struct AFM_StreamRec_* AFM_Stream;
typedef struct AFM_ParserRec_
  {
    FT_Memory memory;
    AFM_Stream stream;
    AFM_FontInfo FontInfo;
    FT_Int
    (*get_index)( const char* name,
                  FT_Offset len,
                  void* user_data );
    void* user_data;
  } AFM_ParserRec;
enum AFM_ValueType_
  {
    AFM_VALUE_TYPE_STRING,
    AFM_VALUE_TYPE_NAME,
    AFM_VALUE_TYPE_FIXED,
    AFM_VALUE_TYPE_INTEGER,
    AFM_VALUE_TYPE_BOOL,
    AFM_VALUE_TYPE_INDEX
  };
typedef struct AFM_ValueRec_
  {
    enum AFM_ValueType_ type;
    union
    {
      char* s;
      FT_Fixed f;
      FT_Int i;
      FT_UInt u;
      FT_Bool b;
    } u;
  } AFM_ValueRec, *AFM_Value;
enum {
  PSaux_Err_Unknown_File_Format = 0x02 + 0,
  PSaux_Err_Invalid_Argument = 0x06 + 0,
  PSaux_Err_Unimplemented_Feature = 0x07 + 0,
  PSaux_Err_Syntax_Error = 0xA0 + 0,
  PSaux_Err_Max };
typedef struct AFM_StreamRec_
  {
    FT_Byte* cursor;
    FT_Byte* base;
    FT_Byte* limit;
    FT_Int status;
  } AFM_StreamRec;
typedef enum AFM_Token_
  {
    AFM_TOKEN_ASCENDER,
    AFM_TOKEN_AXISLABEL,
    AFM_TOKEN_AXISTYPE,
    AFM_TOKEN_B,
    AFM_TOKEN_BLENDAXISTYPES,
    AFM_TOKEN_BLENDDESIGNMAP,
    AFM_TOKEN_BLENDDESIGNPOSITIONS,
    AFM_TOKEN_C,
    AFM_TOKEN_CC,
    AFM_TOKEN_CH,
    AFM_TOKEN_CAPHEIGHT,
    AFM_TOKEN_CHARWIDTH,
    AFM_TOKEN_CHARACTERSET,
    AFM_TOKEN_CHARACTERS,
    AFM_TOKEN_DESCENDER,
    AFM_TOKEN_ENCODINGSCHEME,
    AFM_TOKEN_ENDAXIS,
    AFM_TOKEN_ENDCHARMETRICS,
    AFM_TOKEN_ENDCOMPOSITES,
    AFM_TOKEN_ENDDIRECTION,
    AFM_TOKEN_ENDFONTMETRICS,
    AFM_TOKEN_ENDKERNDATA,
    AFM_TOKEN_ENDKERNPAIRS,
    AFM_TOKEN_ENDTRACKKERN,
    AFM_TOKEN_ESCCHAR,
    AFM_TOKEN_FAMILYNAME,
    AFM_TOKEN_FONTBBOX,
    AFM_TOKEN_FONTNAME,
    AFM_TOKEN_FULLNAME,
    AFM_TOKEN_ISBASEFONT,
    AFM_TOKEN_ISCIDFONT,
    AFM_TOKEN_ISFIXEDPITCH,
    AFM_TOKEN_ISFIXEDV,
    AFM_TOKEN_ITALICANGLE,
    AFM_TOKEN_KP,
    AFM_TOKEN_KPH,
    AFM_TOKEN_KPX,
    AFM_TOKEN_KPY,
    AFM_TOKEN_L,
    AFM_TOKEN_MAPPINGSCHEME,
    AFM_TOKEN_METRICSSETS,
    AFM_TOKEN_N,
    AFM_TOKEN_NOTICE,
    AFM_TOKEN_PCC,
    AFM_TOKEN_STARTAXIS,
    AFM_TOKEN_STARTCHARMETRICS,
    AFM_TOKEN_STARTCOMPOSITES,
    AFM_TOKEN_STARTDIRECTION,
    AFM_TOKEN_STARTFONTMETRICS,
    AFM_TOKEN_STARTKERNDATA,
    AFM_TOKEN_STARTKERNPAIRS,
    AFM_TOKEN_STARTKERNPAIRS0,
    AFM_TOKEN_STARTKERNPAIRS1,
    AFM_TOKEN_STARTTRACKKERN,
    AFM_TOKEN_STDHW,
    AFM_TOKEN_STDVW,
    AFM_TOKEN_TRACKKERN,
    AFM_TOKEN_UNDERLINEPOSITION,
    AFM_TOKEN_UNDERLINETHICKNESS,
    AFM_TOKEN_VV,
    AFM_TOKEN_VVECTOR,
    AFM_TOKEN_VERSION,
    AFM_TOKEN_W,
    AFM_TOKEN_W0,
    AFM_TOKEN_W0X,
    AFM_TOKEN_W0Y,
    AFM_TOKEN_W1,
    AFM_TOKEN_W1X,
    AFM_TOKEN_W1Y,
    AFM_TOKEN_WX,
    AFM_TOKEN_WY,
    AFM_TOKEN_WEIGHT,
    AFM_TOKEN_WEIGHTVECTOR,
    AFM_TOKEN_XHEIGHT,
    N_AFM_TOKENS,
    AFM_TOKEN_UNKNOWN
  } AFM_Token;
FT_Int afm_parser_read_vals( AFM_Parser parser, AFM_Value vals, FT_Int n );   // 0x000000014097DA30
// iblis: differs this is the library's own prototype
AFM_Token afm_tokenize( const char* key, FT_Offset len );   // 0x000000014097DC40
// iblis: differs this is the library's own prototype
int strncmp(char const*, char const*, size_t);   // 0x00000001414F3870

typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt32;
#undef FT_THROW
#undef FT_SET_ERROR
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
#undef FT_NEXT_USHORT
#define FT_NEXT_USHORT( p ) ( p += 2, (FT_UShort)( ( (FT_UInt)(p)[-2] << 8 ) | (p)[-1] ) )
#undef FT_NEXT_ULONG
#define FT_NEXT_ULONG( p ) ( p += 4, ( (FT_UInt32)(p)[-4] << 24 ) | ( (FT_UInt32)(p)[-3] << 16 ) | ( (FT_UInt32)(p)[-2] << 8 ) | (p)[-1] )

FT_Error afm_parse_track_kern( AFM_Parser parser );   // 0x000000014097DDA0
FT_Error afm_parse_kern_pairs( AFM_Parser parser );   // 0x000000014097DFB0
static __forceinline void
ft_mem_free( FT_Memory    memory,
             const void*  P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

enum
{
    AFM_STREAM_STATUS_NORMAL,
    AFM_STREAM_STATUS_EOC,
    AFM_STREAM_STATUS_EOL,
    AFM_STREAM_STATUS_EOF
};
#define EOF (-1)
#define AFM_IS_NEWLINE(ch) ((ch) == '\r' || (ch) == '\n')
#define AFM_IS_EOF(ch) ((ch) == EOF || (ch) == '\x1a')
#define AFM_IS_SPACE(ch) ((ch) == ' ' || (ch) == '\t')
#define AFM_IS_SEP(ch) ((ch) == ';')
#define AFM_GETC() (((stream)->cursor < (stream)->limit) ? *(stream)->cursor++ : EOF)
#define AFM_STREAM_KEY_BEGIN(stream) (char*)((stream)->cursor - 1)
#define AFM_STATUS_EOC(stream) ((stream)->status >= AFM_STREAM_STATUS_EOC)
static __forceinline int afm_stream_skip_spaces(AFM_Stream stream)
{
    int ch = 0; /* make stupid compiler happy */

    if (AFM_STATUS_EOC(stream))
        return ';';

    while (1)
    {
        ch = AFM_GETC();
        if (!AFM_IS_SPACE(ch))
            break;
    }

    if (AFM_IS_NEWLINE(ch))
        stream->status = AFM_STREAM_STATUS_EOL;
    else if (AFM_IS_SEP(ch))
        stream->status = AFM_STREAM_STATUS_EOC;
    else if (AFM_IS_EOF(ch))
        stream->status = AFM_STREAM_STATUS_EOF;

    return ch;
}

// 0x000000014097D8D0
static __declspec(noinline) char* afm_stream_read_one(AFM_Stream stream)
{
    char* str;

    afm_stream_skip_spaces(stream);
    if (AFM_STATUS_EOC(stream))
        return 0;

    str = AFM_STREAM_KEY_BEGIN(stream);

    while (1)
    {
        int ch = AFM_GETC();

        if (AFM_IS_SPACE(ch))
            break;
        else if (AFM_IS_NEWLINE(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOL;
            break;
        }
        else if (AFM_IS_SEP(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOC;
            break;
        }
        else if (AFM_IS_EOF(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOF;
            break;
        }
    }

    return str;
}

#define AFM_STATUS_EOL(stream) ((stream)->status >= AFM_STREAM_STATUS_EOL)

// 0x000000014097D990
static __declspec(noinline) char* afm_stream_read_string(AFM_Stream stream)
{
    char* str;

    afm_stream_skip_spaces(stream);
    if (AFM_STATUS_EOL(stream))
        return 0;

    str = AFM_STREAM_KEY_BEGIN(stream);

    /* scan to eol */
    while (1)
    {
        int ch = AFM_GETC();

        if (AFM_IS_NEWLINE(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOL;
            break;
        }
        else if (AFM_IS_EOF(ch))
        {
            stream->status = AFM_STREAM_STATUS_EOF;
            break;
        }
    }

    return str;
}

static __forceinline char*
afm_parser_next_key( AFM_Parser parser,
                     FT_Bool line,
                     FT_Offset* len )
{
    AFM_Stream stream = parser->stream;
    char* key = NULL; /* make stupid compiler happy */
    if ( line )
    {
      while ( 1 )
      {
        /* skip current line */
        if ( !( stream->status >= 2 ) )
          afm_stream_read_string( stream );
        stream->status = 0;
        key = afm_stream_read_one( stream );
        /* skip empty line */
        if ( !key &&
             !( stream->status >= 3 ) &&
             stream->status >= 2 )
          continue;
        break;
      }
    }
    else
    {
      while ( 1 )
      {
        /* skip current column */
        while ( !( stream->status >= 1 ) )
          afm_stream_read_one( stream );
        stream->status = 0;
        key = afm_stream_read_one( stream );
        /* skip empty column */
        if ( !key &&
             !( stream->status >= 3 ) &&
             stream->status >= 1 )
          continue;
        break;
      }
    }
    if ( len )
      *len = ( key ) ? (FT_Offset)( (char*)stream->cursor - key - 1 )
                     : 0;
    return key;
}

static __forceinline FT_Error
afm_parser_read_int( AFM_Parser parser,
                     FT_Int* aint )
{
    AFM_ValueRec val;
    val.type = AFM_VALUE_TYPE_INTEGER;
    if ( afm_parser_read_vals( parser, &val, 1 ) == 1 )
    {
      *aint = val.u.i;
      return 0;
    }
    else
      return 0xA0;
}

static __forceinline FT_Error
afm_parser_skip_section( AFM_Parser parser,
                         FT_Int n,
                         AFM_Token end_section )
{
    char* key;
    FT_Offset len;
    while ( n-- > 0 )
    {
      key = afm_parser_next_key( parser, 1, NULL );
      if ( !key )
        goto Fail;
    }
    while ( ( key = afm_parser_next_key( parser, 1, &len ) ) != 0 )
    {
      AFM_Token token = afm_tokenize( key, len );
      if ( token == end_section || token == AFM_TOKEN_ENDFONTMETRICS )
        return 0;
    }
  Fail:
    return 0xA0;
}

static __forceinline FT_Error
afm_parse_kern_data( AFM_Parser parser )
{
    FT_Error error;
    char* key;
    FT_Offset len;
    while ( ( key = afm_parser_next_key( parser, 1, &len ) ) != 0 )
    {
      switch ( afm_tokenize( key, len ) )
      {
      case AFM_TOKEN_STARTTRACKKERN:
        error = afm_parse_track_kern( parser );
        if ( error )
          return error;
        break;
      case AFM_TOKEN_STARTKERNPAIRS:
      case AFM_TOKEN_STARTKERNPAIRS0:
        error = afm_parse_kern_pairs( parser );
        if ( error )
          return error;
        break;
      case AFM_TOKEN_ENDKERNDATA:
      case AFM_TOKEN_ENDFONTMETRICS:
        return 0;
      case AFM_TOKEN_UNKNOWN:
        break;
      default:
        goto Fail;
      }
    }
  Fail:
    return 0xA0;
}

// 0x000000014097E200
FT_Error sub_000000014097E200( AFM_Parser parser ) {
    FT_Memory memory = parser->memory;
    AFM_FontInfo fi = parser->FontInfo;
    FT_Error error = PSaux_Err_Syntax_Error;
    char* key;
    FT_Offset len;
    FT_Int metrics_sets = 0;
    if ( !fi )
      return PSaux_Err_Invalid_Argument;
    key = afm_parser_next_key( parser, 1, &len );
    if ( !key || len != 16 ||
         strncmp( key, "StartFontMetrics", 16 ) != 0 )
      return PSaux_Err_Unknown_File_Format;
    while ( ( key = afm_parser_next_key( parser, 1, &len ) ) != 0 )
    {
      AFM_ValueRec shared_vals[4];
      switch ( afm_tokenize( key, len ) )
      {
      case AFM_TOKEN_METRICSSETS:
        if ( afm_parser_read_int( parser, &metrics_sets ) )
          goto Fail;
        if ( metrics_sets != 0 && metrics_sets != 2 )
        {
          error = PSaux_Err_Unimplemented_Feature;
          goto Fail;
        }
        break;
      case AFM_TOKEN_ISCIDFONT:
        shared_vals[0].type = AFM_VALUE_TYPE_BOOL;
        if ( afm_parser_read_vals( parser, shared_vals, 1 ) != 1 )
          goto Fail;
        fi->IsCIDFont = shared_vals[0].u.b;
        break;
      case AFM_TOKEN_FONTBBOX:
        shared_vals[0].type = AFM_VALUE_TYPE_FIXED;
        shared_vals[1].type = AFM_VALUE_TYPE_FIXED;
        shared_vals[2].type = AFM_VALUE_TYPE_FIXED;
        shared_vals[3].type = AFM_VALUE_TYPE_FIXED;
        if ( afm_parser_read_vals( parser, shared_vals, 4 ) != 4 )
          goto Fail;
        fi->FontBBox.xMin = shared_vals[0].u.f;
        fi->FontBBox.yMin = shared_vals[1].u.f;
        fi->FontBBox.xMax = shared_vals[2].u.f;
        fi->FontBBox.yMax = shared_vals[3].u.f;
        break;
      case AFM_TOKEN_ASCENDER:
        shared_vals[0].type = AFM_VALUE_TYPE_FIXED;
        if ( afm_parser_read_vals( parser, shared_vals, 1 ) != 1 )
          goto Fail;
        fi->Ascender = shared_vals[0].u.f;
        break;
      case AFM_TOKEN_DESCENDER:
        shared_vals[0].type = AFM_VALUE_TYPE_FIXED;
        if ( afm_parser_read_vals( parser, shared_vals, 1 ) != 1 )
          goto Fail;
        fi->Descender = shared_vals[0].u.f;
        break;
      case AFM_TOKEN_STARTCHARMETRICS:
        {
          FT_Int n = 0;
          if ( afm_parser_read_int( parser, &n ) )
            goto Fail;
          error = afm_parser_skip_section( parser, n,
                                           AFM_TOKEN_ENDCHARMETRICS );
          if ( error )
            return error;
        }
        break;
      case AFM_TOKEN_STARTKERNDATA:
        error = afm_parse_kern_data( parser );
        if ( error )
          goto Fail;
      case AFM_TOKEN_ENDFONTMETRICS:
        return FT_Err_Ok;
      default:
        break;
      }
    }
  Fail:
    do { ft_mem_free( memory, (fi->TrackKerns) ); (fi->TrackKerns) = ((void *)0); } while ( 0 );
    fi->NumTrackKern = 0;
    do { ft_mem_free( memory, (fi->KernPairs) ); (fi->KernPairs) = ((void *)0); } while ( 0 );
    fi->NumKernPair = 0;
    fi->IsCIDFont = 0;
    return error;
  }

