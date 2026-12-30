// iblis: lang:c
// cff_parser_run of FreeType 2.9.1, src/cff/cffparse.c (FreeType License, Copyright David Turner, Robert Wilhelm, Werner Lemberg and
// contributors), with the table of its fields from src/cff/cfftoken.h and its cff_parse_num and cff_parse_fixed as they were inlined.
#include <stddef.h>

typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef signed long FT_Pos;
typedef int FT_Error;
typedef struct FT_LibraryRec_* FT_Library;
#define FT_Err_Ok 0
#define CFF_Err_Invalid_Argument 6

typedef struct CFF_ParserRec_
{
    FT_Library library;                     /* 0x00 */
    FT_Byte* start;                         /* 0x08 */
    FT_Byte* limit;                         /* 0x10 */
    FT_Byte* cursor;                        /* 0x18 */
    FT_Byte** stack;                        /* 0x20 */
    FT_Byte** top;                          /* 0x28 */
    FT_UInt stackSize;                      /* 0x30 */
    FT_UInt object_code;                    /* 0x34 */
    void* object;                           /* 0x38 */
    unsigned short num_designs;             /* 0x40 */
    unsigned short num_axes;                /* 0x42 */
} CFF_ParserRec, *CFF_Parser;

enum
{
    cff_kind_none = 0,
    cff_kind_num,
    cff_kind_fixed,
    cff_kind_fixed_thousand,
    cff_kind_string,
    cff_kind_bool,
    cff_kind_delta,
    cff_kind_callback,
    cff_kind_blend
};
typedef FT_Error (*CFF_Field_Reader)(CFF_Parser parser);
typedef struct CFF_Field_Handler_
{
    int kind;                               /* 0x00 */
    int code;                               /* 0x04 */
    FT_UInt offset;                         /* 0x08 */
    FT_Byte size;                           /* 0x0C */
    CFF_Field_Reader reader;                /* 0x10 */
    FT_UInt array_max;                      /* 0x18 */
    FT_UInt count_offset;                   /* 0x1C */
} CFF_Field_Handler;

FT_Long sub_000000014096A830(FT_Byte* start, FT_Byte* limit);   // 0x000000014096A830
// iblis: differs this is the library's own prototype
FT_Fixed cff_parse_real(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x000000014096A8E0
// iblis: differs this is the library's own prototype
FT_Fixed sub_000000014096AD80(CFF_Parser parser, FT_Byte** d, FT_Long scaling);   // 0x000000014096AD80
// iblis: differs this is the library's own prototype
#define cff_parse_integer sub_000000014096A830
#define cff_parse_fixed_scaled(parser, d, scaling) sub_000000014096AD80(parser, d, scaling)

typedef struct CFF_Matrix_ { FT_Fixed xx, xy, yx, yy; } CFF_Matrix;
typedef struct CFF_Pair_ { FT_Pos x, y; } CFF_Pair;
typedef struct CFF_Box_ { FT_Pos xMin, yMin, xMax, yMax; } CFF_Box;

typedef struct CFF_FontRecDictRec_
{
    FT_UInt version;                        /* 0x00 */
    FT_UInt notice;                         /* 0x04 */
    FT_UInt copyright;                      /* 0x08 */
    FT_UInt full_name;                      /* 0x0C */
    FT_UInt family_name;                    /* 0x10 */
    FT_UInt weight;                         /* 0x14 */
    FT_Byte is_fixed_pitch;                 /* 0x18 */
    FT_Fixed italic_angle;                  /* 0x1C */
    FT_Fixed underline_position;            /* 0x20 */
    FT_Fixed underline_thickness;           /* 0x24 */
    FT_Int paint_type;                      /* 0x28 */
    FT_Int charstring_type;                 /* 0x2C */
    CFF_Matrix font_matrix;                 /* 0x30 */
    FT_Byte has_font_matrix;                /* 0x40 */
    FT_ULong units_per_em;                  /* 0x44 */
    CFF_Pair font_offset;                   /* 0x48 */
    FT_ULong unique_id;                     /* 0x50 */
    CFF_Box font_bbox;                      /* 0x54 */
    FT_Pos stroke_width;                    /* 0x64 */
    FT_ULong charset_offset;                /* 0x68 */
    FT_ULong encoding_offset;               /* 0x6C */
    FT_ULong charstrings_offset;            /* 0x70 */
    FT_ULong private_offset;                /* 0x74 */
    FT_ULong private_size;                  /* 0x78 */
    FT_Long synthetic_base;                 /* 0x7C */
    FT_UInt embedded_postscript;            /* 0x80 */
    FT_UInt cid_registry;                   /* 0x84 */
    FT_UInt cid_ordering;                   /* 0x88 */
    FT_Long cid_supplement;                 /* 0x8C */
    FT_Long cid_font_version;               /* 0x90 */
    FT_Long cid_font_revision;              /* 0x94 */
    FT_Long cid_font_type;                  /* 0x98 */
    FT_ULong cid_count;                     /* 0x9C */
    FT_ULong cid_uid_base;                  /* 0xA0 */
    FT_ULong cid_fd_array_offset;           /* 0xA4 */
    FT_ULong cid_fd_select_offset;          /* 0xA8 */
    FT_UInt cid_font_name;                  /* 0xAC */
    unsigned short num_designs;             /* 0xB0 */
    unsigned short num_axes;                /* 0xB2 */
    FT_ULong vstore_offset;                 /* 0xB4 */
    FT_UInt maxstack;                       /* 0xB8 */
} CFF_FontRecDictRec;

typedef struct CFF_PrivateRec_
{
    FT_Byte num_blue_values;                /* 0x00 */
    FT_Byte num_other_blues;                /* 0x01 */
    FT_Byte num_family_blues;               /* 0x02 */
    FT_Byte num_family_other_blues;         /* 0x03 */
    FT_Pos blue_values[14];                 /* 0x04 */
    FT_Pos other_blues[10];                 /* 0x3C */
    FT_Pos family_blues[14];                /* 0x64 */
    FT_Pos family_other_blues[10];          /* 0x9C */
    FT_Fixed blue_scale;                    /* 0xC4 */
    FT_Pos blue_shift;                      /* 0xC8 */
    FT_Pos blue_fuzz;                       /* 0xCC */
    FT_Pos standard_width;                  /* 0xD0 */
    FT_Pos standard_height;                 /* 0xD4 */
    FT_Byte num_snap_widths;                /* 0xD8 */
    FT_Byte num_snap_heights;               /* 0xD9 */
    FT_Pos snap_widths[13];                 /* 0xDC */
    FT_Pos snap_heights[13];                /* 0x110 */
    FT_Byte force_bold;                     /* 0x144 */
    FT_Fixed force_bold_threshold;          /* 0x148 */
    FT_Int lenIV;                           /* 0x14C */
    FT_Int language_group;                  /* 0x150 */
    FT_Fixed expansion_factor;              /* 0x154 */
    FT_Long initial_random_seed;            /* 0x158 */
    FT_ULong local_subrs_offset;            /* 0x15C */
    FT_Pos default_width;                   /* 0x160 */
    FT_Pos nominal_width;                   /* 0x164 */
} CFF_PrivateRec;

FT_Error sub_000000014096AE20(CFF_Parser parser);   // 0x000000014096AE20
FT_Error sub_000000014096B2A0(CFF_Parser parser);   // 0x000000014096B2A0
// iblis: differs this is the library's own prototype
FT_Error sub_000000014096B460(CFF_Parser parser);   // 0x000000014096B460
// iblis: differs this is the library's own prototype
FT_Error sub_000000014096B580(CFF_Parser parser);   // 0x000000014096B580
FT_Error sub_000000014096B660(CFF_Parser parser);   // 0x000000014096B660
// iblis: differs this is the library's own prototype
FT_Error sub_000000014096B7F0(CFF_Parser parser);   // 0x000000014096B7F0
// iblis: differs this is the library's own prototype
FT_Error sub_000000014096B8B0(CFF_Parser parser);   // 0x000000014096B8B0
FT_Error sub_000000014096B9F0(CFF_Parser parser);   // 0x000000014096B9F0
// iblis: differs this is the library's own prototype
#define cff_parse_font_matrix sub_000000014096AE20
#define cff_parse_font_bbox sub_000000014096B2A0
#define cff_parse_private_dict sub_000000014096B460
#define cff_parse_multiple_master sub_000000014096B580
#define cff_parse_cid_ros sub_000000014096B660
#define cff_parse_vsindex sub_000000014096B7F0
#define cff_parse_blend sub_000000014096B8B0
#define cff_parse_maxstack sub_000000014096B9F0

#define CFFCODE_TOPDICT 0x1000
#define CFFCODE_PRIVATE 0x2000
#define CFF2CODE_TOPDICT 0x3000
#define CFF2CODE_FONTDICT 0x4000
#define CFF2CODE_PRIVATE 0x5000

/* the library's src/cff/cfftoken.h, with the names of cff_parser_run's table of fields */
#define CFF_FIELD_CALLBACK(code, name) { cff_kind_callback, code | CFFCODE, 0, 0, cff_parse_ ## name, 0, 0 },
#define CFF_FIELD_BLEND(code) { cff_kind_blend, code | CFFCODE, 0, 0, cff_parse_blend, 0, 0 },
#define CFF_FIELD(code, name, kind) { kind, code | CFFCODE, (FT_UInt)offsetof(FT_STRUCT, name), sizeof(((FT_STRUCT*)0)->name), 0, 0, 0 },
#define CFF_FIELD_DELTA(code, name, max) { cff_kind_delta, code | CFFCODE, (FT_UInt)offsetof(FT_STRUCT, name), sizeof(((FT_STRUCT*)0)->name[0]), 0, max, (FT_UInt)offsetof(FT_STRUCT, num_ ## name) },
#define CFF_FIELD_NUM(code, name) CFF_FIELD(code, name, cff_kind_num)
#define CFF_FIELD_FIXED(code, name) CFF_FIELD(code, name, cff_kind_fixed)
#define CFF_FIELD_FIXED_1000(code, name) CFF_FIELD(code, name, cff_kind_fixed_thousand)
#define CFF_FIELD_STRING(code, name) CFF_FIELD(code, name, cff_kind_string)
#define CFF_FIELD_BOOL(code, name) CFF_FIELD(code, name, cff_kind_bool)

// 0x000000014157C4A0
static const CFF_Field_Handler cff_field_handlers[] =
{
#define FT_STRUCT CFF_FontRecDictRec
#define CFFCODE CFFCODE_TOPDICT
    CFF_FIELD_STRING(0, version)
    CFF_FIELD_STRING(1, notice)
    CFF_FIELD_STRING(0x100, copyright)
    CFF_FIELD_STRING(2, full_name)
    CFF_FIELD_STRING(3, family_name)
    CFF_FIELD_STRING(4, weight)
    CFF_FIELD_BOOL(0x101, is_fixed_pitch)
    CFF_FIELD_FIXED(0x102, italic_angle)
    CFF_FIELD_FIXED(0x103, underline_position)
    CFF_FIELD_FIXED(0x104, underline_thickness)
    CFF_FIELD_NUM(0x105, paint_type)
    CFF_FIELD_NUM(0x106, charstring_type)
    CFF_FIELD_CALLBACK(0x107, font_matrix)
    CFF_FIELD_NUM(13, unique_id)
    CFF_FIELD_CALLBACK(5, font_bbox)
    CFF_FIELD_NUM(0x108, stroke_width)
    CFF_FIELD_NUM(15, charset_offset)
    CFF_FIELD_NUM(16, encoding_offset)
    CFF_FIELD_NUM(17, charstrings_offset)
    CFF_FIELD_CALLBACK(18, private_dict)
    CFF_FIELD_NUM(0x114, synthetic_base)
    CFF_FIELD_STRING(0x115, embedded_postscript)
    CFF_FIELD_CALLBACK(0x118, multiple_master)
    CFF_FIELD_CALLBACK(0x11E, cid_ros)
    CFF_FIELD_NUM(0x11F, cid_font_version)
    CFF_FIELD_NUM(0x120, cid_font_revision)
    CFF_FIELD_NUM(0x121, cid_font_type)
    CFF_FIELD_NUM(0x122, cid_count)
    CFF_FIELD_NUM(0x123, cid_uid_base)
    CFF_FIELD_NUM(0x124, cid_fd_array_offset)
    CFF_FIELD_NUM(0x125, cid_fd_select_offset)
    CFF_FIELD_STRING(0x126, cid_font_name)
#undef FT_STRUCT
#undef CFFCODE
#define FT_STRUCT CFF_PrivateRec
#define CFFCODE CFFCODE_PRIVATE
    CFF_FIELD_DELTA(6, blue_values, 14)
    CFF_FIELD_DELTA(7, other_blues, 10)
    CFF_FIELD_DELTA(8, family_blues, 14)
    CFF_FIELD_DELTA(9, family_other_blues, 10)
    CFF_FIELD_FIXED_1000(0x109, blue_scale)
    CFF_FIELD_NUM(0x10A, blue_shift)
    CFF_FIELD_NUM(0x10B, blue_fuzz)
    CFF_FIELD_NUM(10, standard_width)
    CFF_FIELD_NUM(11, standard_height)
    CFF_FIELD_DELTA(0x10C, snap_widths, 13)
    CFF_FIELD_DELTA(0x10D, snap_heights, 13)
    CFF_FIELD_BOOL(0x10E, force_bold)
    CFF_FIELD_FIXED(0x10F, force_bold_threshold)
    CFF_FIELD_NUM(0x110, lenIV)
    CFF_FIELD_NUM(0x111, language_group)
    CFF_FIELD_FIXED(0x112, expansion_factor)
    CFF_FIELD_NUM(0x113, initial_random_seed)
    CFF_FIELD_NUM(19, local_subrs_offset)
    CFF_FIELD_NUM(20, default_width)
    CFF_FIELD_NUM(21, nominal_width)
#undef FT_STRUCT
#undef CFFCODE
#define FT_STRUCT CFF_FontRecDictRec
#define CFFCODE CFF2CODE_TOPDICT
    CFF_FIELD_CALLBACK(0x107, font_matrix)
    CFF_FIELD_NUM(17, charstrings_offset)
    CFF_FIELD_NUM(0x124, cid_fd_array_offset)
    CFF_FIELD_NUM(0x125, cid_fd_select_offset)
    CFF_FIELD_NUM(24, vstore_offset)
    CFF_FIELD_CALLBACK(25, maxstack)
#undef CFFCODE
#define CFFCODE CFF2CODE_FONTDICT
    CFF_FIELD_CALLBACK(18, private_dict)
    CFF_FIELD_CALLBACK(0x107, font_matrix)
#undef FT_STRUCT
#undef CFFCODE
#define FT_STRUCT CFF_PrivateRec
#define CFFCODE CFF2CODE_PRIVATE
    CFF_FIELD_DELTA(6, blue_values, 14)
    CFF_FIELD_DELTA(7, other_blues, 10)
    CFF_FIELD_DELTA(8, family_blues, 14)
    CFF_FIELD_DELTA(9, family_other_blues, 10)
    CFF_FIELD_FIXED_1000(0x109, blue_scale)
    CFF_FIELD_NUM(0x10A, blue_shift)
    CFF_FIELD_NUM(0x10B, blue_fuzz)
    CFF_FIELD_NUM(10, standard_width)
    CFF_FIELD_NUM(11, standard_height)
    CFF_FIELD_DELTA(0x10C, snap_widths, 13)
    CFF_FIELD_DELTA(0x10D, snap_heights, 13)
    CFF_FIELD_NUM(0x111, language_group)
    CFF_FIELD_FIXED(0x112, expansion_factor)
    CFF_FIELD_CALLBACK(22, vsindex)
    CFF_FIELD_BLEND(23)
    CFF_FIELD_NUM(19, local_subrs_offset)
    { 0, 0, 0, 0, 0, 0, 0 }
};

  static __forceinline FT_Long
  cff_parse_num( CFF_Parser  parser,
                 FT_Byte**   d )
  {
    if ( **d == 30 )
    {
      /* BCD is truncated to integer part */
      return cff_parse_real( *d, parser->limit, 0, NULL ) >> 16;
    }
    else if ( **d == 255 )
    {
      /* 16.16 fixed-point is used internally for CFF2 blend results; converted to integer with rounding */
      return (FT_Short)(
               ( ( ( (FT_UInt32)*( d[0] + 1 ) << 16 ) |
                   ( (FT_UInt32)*( d[0] + 2 ) <<  8 ) |
                     (FT_UInt32)*( d[0] + 3 )         ) + 0x80U ) >> 8 );
    }
    else
      return cff_parse_integer( *d, parser->limit );
  }

  static __forceinline FT_Fixed
  cff_parse_fixed( CFF_Parser  parser,
                   FT_Byte**   d )
  {
    if ( **d == 30 )
      return cff_parse_real( *d, parser->limit, 0, NULL );
    else
    {
      FT_Long  val = cff_parse_integer( *d, parser->limit );
      if ( val > 0x7FFF )
      {
        val = 0x7FFFFFFFL;
        goto Overflow;
      }
      else if ( val < -0x7FFF )
      {
        val = -0x7FFFFFFFL;
        goto Overflow;
      }
      return (FT_Long)( (FT_ULong)val << 16 );
    Overflow:
      return val;
    }
  }

// 0x000000014096BA90
FT_Error sub_000000014096BA90( CFF_Parser parser, FT_Byte* start, FT_Byte* limit ) {
    FT_Byte* p = start;
    FT_Error error = FT_Err_Ok;
    parser->top = parser->stack;
    parser->start = start;
    parser->limit = limit;
    parser->cursor = start;
    while ( p < limit )
    {
      FT_UInt v = *p;
      if ( v >= 27 && v != 31 && v != 255 )
      {
        if ( (FT_UInt)( parser->top - parser->stack ) >= parser->stackSize )
          goto Stack_Overflow;
        *parser->top++ = p;
        if ( v == 30 )
        {
          p++;
          for (;;)
          {
            if ( p >= limit )
              goto Exit;
            v = p[0] >> 4;
            if ( v == 15 )
              break;
            v = p[0] & 0xF;
            if ( v == 15 )
              break;
            p++;
          }
        }
        else if ( v == 28 )
          p += 2;
        else if ( v == 29 )
          p += 4;
        else if ( v > 246 )
          p += 1;
      }
      else
      {
        FT_UInt code;
        FT_UInt num_args;
        const CFF_Field_Handler* field;
        if ( (FT_UInt)( parser->top - parser->stack ) >= parser->stackSize )
          goto Stack_Overflow;
        num_args = (FT_UInt)( parser->top - parser->stack );
        *parser->top = p;
        code = v;
        if ( v == 12 )
        {
          p++;
          if ( p >= limit )
            goto Syntax_Error;
          code = 0x100 | p[0];
        }
        code = code | parser->object_code;
        for ( field = cff_field_handlers; field->kind; field++ )
        {
          if ( field->code == (FT_Int)code )
          {
            FT_Long val;
            FT_Byte* q = (FT_Byte*)parser->object + field->offset;
            if ( field->kind != cff_kind_delta && num_args < 1 )
              goto Stack_Underflow;
            switch ( field->kind )
            {
            case cff_kind_bool:
            case cff_kind_string:
            case cff_kind_num:
              val = cff_parse_num( parser, parser->stack );
              goto Store_Number;
            case cff_kind_fixed:
              val = cff_parse_fixed( parser, parser->stack );
              goto Store_Number;
            case cff_kind_fixed_thousand:
              val = cff_parse_fixed_scaled( parser, parser->stack, 3 );
            Store_Number:
              switch ( field->size )
              {
              case (8 / 8):
                *(FT_Byte*)q = (FT_Byte)val;
                break;
              case (16 / 8):
                *(FT_Short*)q = (FT_Short)val;
                break;
              case (32 / 8):
                *(FT_Int32*)q = (FT_Int)val;
                break;
              default:
                *(FT_Long*)q = val;
              }
              break;
            case cff_kind_delta:
              {
                FT_Byte* qcount = (FT_Byte*)parser->object +
                                      field->count_offset;
                FT_Byte** data = parser->stack;
                if ( num_args > field->array_max )
                  num_args = field->array_max;
                do { } while ( 0 );
                *qcount = (FT_Byte)num_args;
                val = 0;
                while ( num_args > 0 )
                {
                  val = (FT_Long)( (FT_ULong)(val) + (FT_ULong)(cff_parse_num( parser, data++ )) );
                  switch ( field->size )
                  {
                  case (8 / 8):
                    *(FT_Byte*)q = (FT_Byte)val;
                    break;
                  case (16 / 8):
                    *(FT_Short*)q = (FT_Short)val;
                    break;
                  case (32 / 8):
                    *(FT_Int32*)q = (FT_Int)val;
                    break;
                  default:
                    *(FT_Long*)q = val;
                  }
                  do { } while ( 0 );
                  q += field->size;
                  num_args--;
                }
                do { } while ( 0 );
              }
              break;
            default:
              error = field->reader( parser );
              if ( error )
                goto Exit;
            }
            goto Found;
          }
        }
      Found:
        if ( field->kind != cff_kind_blend )
          parser->top = parser->stack;
      }
      p++;
    }
  Exit:
    return error;
  Stack_Overflow:
    error = CFF_Err_Invalid_Argument;
    goto Exit;
  Stack_Underflow:
    error = CFF_Err_Invalid_Argument;
    goto Exit;
  Syntax_Error:
    error = CFF_Err_Invalid_Argument;
    goto Exit;
  }
