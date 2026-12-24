// FreeType 2.9.1i (src/cff/cffparse.c): cff_parser_run.

#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define CFF_FIELD_HANDLERS_GET           g_000000014165E740
#define NULL  0
#define CHAR_BIT 8
#define FT_CHAR_BIT   CHAR_BIT
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )

enum
{
  FT_Err_Ok = 0,
  cff_kind_num = 1,
  cff_kind_fixed = 2,
  cff_kind_fixed_thousand = 3,
  cff_kind_string = 4,
  cff_kind_bool = 5,
  cff_kind_delta = 6,
  cff_kind_blend = 8,
  FT_Err_Invalid_Argument = 6
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_LibraryRec_  FT_LibraryRec;
typedef struct CFF_ParserRec_
{
  FT_Library library;           /* 0x000 */
  FT_Byte* start;               /* 0x008 */
  FT_Byte* limit;               /* 0x010 */
  FT_Byte* cursor;              /* 0x018 */
  FT_Byte** stack;              /* 0x020 */
  FT_Byte** top;                /* 0x028 */
  FT_UInt stackSize;            /* 0x030 */
  FT_UInt object_code;          /* 0x034 */
  void* object;                 /* 0x038 */
  unsigned char  unk0x040[0x8]; /* 0x040 */
} CFF_ParserRec, *CFF_Parser;
typedef FT_Error (*CFF_Field_Reader)( CFF_Parser parser );
typedef struct CFF_Field_Handler_
{
  int kind;                     /* 0x000 */
  int code;                     /* 0x004 */
  FT_UInt offset;               /* 0x008 */
  FT_Byte size;                 /* 0x00C */
  unsigned char  unk0x00D[0x3]; /* 0x00D */
  CFF_Field_Reader reader;      /* 0x010 */
  FT_UInt array_max;            /* 0x018 */
  FT_UInt count_offset;         /* 0x01C */
} CFF_Field_Handler;

// cff_parse_integer
FT_Long sub_00000001409DD440(FT_Byte* start, FT_Byte* limit);   // 0x00000001409DD440
// cff_parse_real
FT_Fixed sub_00000001409DD4F0(FT_Byte* start, FT_Byte* limit, FT_Long power_ten, FT_Long* scaling);   // 0x00000001409DD4F0
// do_fixed
FT_Fixed sub_00000001409DD990(CFF_Parser parser, FT_Byte** d, FT_Long scaling);   // 0x00000001409DD990
extern const CFF_Field_Handler g_000000014165E740[];   // 0x000000014165E740

static FT_Long cff_parse_num(CFF_Parser parser, FT_Byte** d)
{
  if ( **d == 30 )
  {
    /* binary-coded decimal is truncated to integer */
    return sub_00000001409DD4F0( *d, parser->limit, 0, NULL ) >> 16;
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

static FT_Fixed cff_parse_fixed(CFF_Parser parser, FT_Byte** d)
{
  /* do_fixed with a scaling of 0, inlined here */
  if ( **d == 30 )
    return sub_00000001409DD4F0( *d, parser->limit, 0, NULL );
  else
  {
    FT_Long  val = sub_00000001409DD440( *d, parser->limit );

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

static FT_Fixed cff_parse_fixed_scaled(CFF_Parser parser, FT_Byte** d, FT_Long scaling)
{
  return sub_00000001409DD990( parser, d, scaling );
}

// 0x00000001409DE6A0
FT_Error sub_00000001409DE6A0(CFF_Parser parser, FT_Byte* start, FT_Byte* limit)
{

  FT_Byte*    p       = start;
  FT_Error    error   = FT_Err_Ok;
  FT_Library  library = parser->library;

  FT_UNUSED( library );

  parser->top    = parser->stack;
  parser->start  = start;
  parser->limit  = limit;
  parser->cursor = start;

  while ( p < limit )
  {
    FT_UInt  v = *p;

    /* Opcode 31 is legacy MM T2 operator, not a number.      */
    /* Opcode 255 is reserved and should not appear in fonts; */
    /* it is used internally for CFF2 blends.                 */
    if ( v >= 27 && v != 31 && v != 255 )
    {
      /* it's a number; we will push its position on the stack */
      if ( (FT_UInt)( parser->top - parser->stack ) >= parser->stackSize )
        goto Stack_Overflow;

      *parser->top++ = p;

      /* now, skip it */
      if ( v == 30 )
      {
        /* skip real number */
        p++;
        for (;;)
        {
          /* An unterminated floating point number at the */
          /* end of a dictionary is invalid but harmless. */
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
      /* This is not a number, hence it's an operator.  Compute its code */
      /* and look for it in our current list.                            */

      FT_UInt                   code;
      FT_UInt                   num_args;
      const CFF_Field_Handler*  field;

      if ( (FT_UInt)( parser->top - parser->stack ) >= parser->stackSize )
        goto Stack_Overflow;

      num_args     = (FT_UInt)( parser->top - parser->stack );
      *parser->top = p;
      code         = v;

      if ( v == 12 )
      {
        /* two byte operator */
        p++;
        if ( p >= limit )
          goto Syntax_Error;

        code = 0x100 | p[0];
      }
      code = code | parser->object_code;

      __assume( CFF_FIELD_HANDLERS_GET->kind != 0 );   /* the published table is never empty */
      for ( field = CFF_FIELD_HANDLERS_GET; field->kind; field++ )
      {
        if ( field->code == (FT_Int)code )
        {
          /* we found our field's handler; read it */
          FT_Long   val;
          FT_Byte*  q = (FT_Byte*)parser->object + field->offset;

          /* check that we have enough arguments -- except for */
          /* delta encoded arrays, which can be empty          */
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
            case (8 / FT_CHAR_BIT):
              *(FT_Byte*)q = (FT_Byte)val;
              break;

            case (16 / FT_CHAR_BIT):
              *(FT_Short*)q = (FT_Short)val;
              break;

            case (32 / FT_CHAR_BIT):
              *(FT_Int32*)q = (FT_Int)val;
              break;

            default:  /* for 64-bit systems */
              *(FT_Long*)q = val;
            }

            break;

          case cff_kind_delta:
            {
              FT_Byte*   qcount = (FT_Byte*)parser->object +
                                    field->count_offset;

              FT_Byte**  data = parser->stack;

              if ( num_args > field->array_max )
                num_args = field->array_max;

              FT_TRACE4(( " [" ));

              /* store count */
              *qcount = (FT_Byte)num_args;

              val = 0;
              while ( num_args > 0 )
              {
                val = ADD_LONG( val, cff_parse_num( parser, data++ ) );
                switch ( field->size )
                {
                case (8 / FT_CHAR_BIT):
                  *(FT_Byte*)q = (FT_Byte)val;
                  break;

                case (16 / FT_CHAR_BIT):
                  *(FT_Short*)q = (FT_Short)val;
                  break;

                case (32 / FT_CHAR_BIT):
                  *(FT_Int32*)q = (FT_Int)val;
                  break;

                default:  /* for 64-bit systems */
                  *(FT_Long*)q = val;
                }

                FT_TRACE4(( " %ld", val ));

                q += field->size;
                num_args--;
              }

              FT_TRACE4(( "]\n" ));
            }
            break;

          default:  /* callback or blend */
            error = field->reader( parser );
            if ( error )
              goto Exit;
          }
          goto Found;
        }
      }

      /* this is an unknown operator, or it is unsupported; */
      /* we will ignore it for now.                         */

    Found:
      /* clear stack */
      /* TODO: could clear blend stack here,       */
      /*       but we don't have access to subFont */
      if ( field->kind != cff_kind_blend )
        parser->top = parser->stack;
    }
    p++;
  }

Exit:
  return error;

Stack_Overflow:
  error = FT_Err_Invalid_Argument;
  goto Exit;

Stack_Underflow:
  error = FT_Err_Invalid_Argument;
  goto Exit;

Syntax_Error:
  error = FT_Err_Invalid_Argument;
  goto Exit;
}
