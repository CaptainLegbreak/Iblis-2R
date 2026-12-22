// t1_decoder_parse_metrics from the published source of FreeType 2.9.1 (src/psaux/t1decode.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE4( varformat )  FT_TRACE( 4, varformat )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define T1_MAX_CHARSTRINGS_OPERANDS  256
#define FT_ASSERT( condition )  do { } while ( 0 )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Stack_Underflow = 0xa1,
  FT_Err_Syntax_Error = 0xa0
};

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_  FT_Outline;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef struct T1_BuilderRec_* T1_Builder;
typedef enum T1_ParseState_
  {
    T1_Parse_Start,
    T1_Parse_Have_Width,
    T1_Parse_Have_Moveto,
    T1_Parse_Have_Path
  } T1_ParseState;
typedef struct T1_BuilderRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
  FT_Outline* base;              /* 0x020 */
  unsigned char  unk0x028[0x10]; /* 0x028 */
  FT_Vector left_bearing;        /* 0x038 */
  FT_Vector advance;             /* 0x040 */
  unsigned char  unk0x048[0x10]; /* 0x048 */
  T1_ParseState parse_state;     /* 0x058 */
  unsigned char  unk0x05C[0x54]; /* 0x05C */
} T1_BuilderRec;
typedef struct T1_Decoder_ZoneRec_
{
  FT_Byte* cursor; /* 0x000 */
  FT_Byte* base;   /* 0x008 */
  FT_Byte* limit;  /* 0x010 */
} T1_Decoder_ZoneRec, *T1_Decoder_Zone;
typedef struct T1_DecoderRec_* T1_Decoder;
typedef struct T1_DecoderRec_
{
  T1_BuilderRec builder;            /* 0x000 */
  FT_Long stack[256];               /* 0x0B0 */
  FT_Long* top;                     /* 0x4B0 */
  T1_Decoder_ZoneRec zones[16 + 1]; /* 0x4B8 */
  T1_Decoder_Zone zone;             /* 0x650 */
  unsigned char  unk0x658[0xE8];    /* 0x658 */
} T1_DecoderRec;
typedef enum T1_Operator_
  {
    op_none = 0,
    op_endchar,
    op_hsbw,
    op_seac,
    op_sbw,
    op_closepath,
    op_hlineto,
    op_hmoveto,
    op_hvcurveto,
    op_rlineto,
    op_rmoveto,
    op_rrcurveto,
    op_vhcurveto,
    op_vlineto,
    op_vmoveto,
    op_dotsection,
    op_hstem,
    op_hstem3,
    op_vstem,
    op_vstem3,
    op_div,
    op_callothersubr,
    op_callsubr,
    op_pop,
    op_return,
    op_setcurrentpoint,
    op_unknown15,
    op_max
  } T1_Operator;

static
  const FT_Int t1_args_count[op_max] =
  {
  0,
  0,
  2,
  5,
  4,
  0,
  1,
  1,
  4,
  2,
  2,
  6,
  4,
  1,
  1,
  0,
  2,
  6,
  2,
  6,
  2,
   -1,
  1,
  0,
  0,
  2,
  2
  };

// 0x00000001409F46D0
FT_Error sub_00000001409F46D0(T1_Decoder decoder, FT_Byte* charstring_base, FT_UInt charstring_len)
{
  T1_Decoder_Zone  zone;
  FT_Byte*         ip;
  FT_Byte*         limit;
  T1_Builder       builder = &decoder->builder;

  /* First of all, initialize the decoder */
  decoder->top  = decoder->stack;
  decoder->zone = decoder->zones;
  zone          = decoder->zones;

  builder->parse_state = T1_Parse_Start;

  FT_TRACE4(( "\n"
              "Start charstring: get width\n" ));

  zone->base           = charstring_base;
  limit = zone->limit  = charstring_base + charstring_len;
  ip    = zone->cursor = zone->base;

  /* now, execute loop */
  while ( ip < limit )
  {
    FT_Long*     top   = decoder->top;
    T1_Operator  op    = op_none;
    FT_Int32     value = 0;

    /*********************************************************************/
    /*                                                                   */
    /* Decode operator or operand                                        */
    /*                                                                   */
    /*                                                                   */

    /* first of all, decompress operator or value */
    switch ( *ip++ )
    {
    case 1:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 14:
    case 15:
    case 21:
    case 22:
    case 30:
    case 31:
      goto No_Width;

    case 13:
      op = op_hsbw;
      break;

    case 12:
      if ( ip >= limit )
      {
        FT_ERROR(( "sub_00000001409F46D0:"
                   " invalid escape (12+EOF)\n" ));
        goto Syntax_Error;
      }

      switch ( *ip++ )
      {
      case 7:
        op = op_sbw;
        break;

      default:
        goto No_Width;
      }
      break;

    case 255:    /* four bytes integer */
      if ( ip + 4 > limit )
      {
        FT_ERROR(( "sub_00000001409F46D0:"
                   " unexpected EOF in integer\n" ));
        goto Syntax_Error;
      }

      value = (FT_Int32)( ( (FT_UInt32)ip[0] << 24 ) |
                          ( (FT_UInt32)ip[1] << 16 ) |
                          ( (FT_UInt32)ip[2] << 8  ) |
                            (FT_UInt32)ip[3]         );
      ip += 4;

      /* According to the specification, values > 32000 or < -32000 must */
      /* be followed by a `div' operator to make the result be in the    */
      /* range [-32000;32000].  We expect that the second argument of    */
      /* `div' is not a large number.  Additionally, we don't handle     */
      /* stuff like `<large1> <large2> <num> div <num> div' or           */
      /* <large1> <large2> <num> div div'.  This is probably not allowed */
      /* anyway.                                                         */
      if ( value > 32000 || value < -32000 )
      {
        FT_ERROR(( "sub_00000001409F46D0:"
                   " large integer found for width\n" ));
        goto Syntax_Error;
      }
      else
      {
        value = (FT_Int32)( (FT_UInt32)value << 16 );
      }

      break;

    default:
      if ( ip[-1] >= 32 )
      {
        if ( ip[-1] < 247 )
          value = (FT_Int32)ip[-1] - 139;
        else
        {
          if ( ++ip > limit )
          {
            FT_ERROR(( "sub_00000001409F46D0:"
                       " unexpected EOF in integer\n" ));
            goto Syntax_Error;
          }

          if ( ip[-2] < 251 )
            value =    ( ( ip[-2] - 247 ) * 256 ) + ip[-1] + 108;
          else
            value = -( ( ( ip[-2] - 251 ) * 256 ) + ip[-1] + 108 );
        }

        value = (FT_Int32)( (FT_UInt32)value << 16 );
      }
      else
      {
        FT_ERROR(( "sub_00000001409F46D0:"
                   " invalid byte (%d)\n", ip[-1] ));
        goto Syntax_Error;
      }
    }

    /*********************************************************************/
    /*                                                                   */
    /*  Push value on stack, or process operator                         */
    /*                                                                   */
    /*                                                                   */
    if ( op == op_none )
    {
      if ( top - decoder->stack >= T1_MAX_CHARSTRINGS_OPERANDS )
      {
        FT_ERROR(( "sub_00000001409F46D0: stack overflow\n" ));
        goto Syntax_Error;
      }

      *top++       = value;
      decoder->top = top;
    }
    else  /* general operator */
    {
      FT_Int  num_args = t1_args_count[op];

      FT_ASSERT( num_args >= 0 );

      if ( top - decoder->stack < num_args )
        goto Stack_Underflow;

      top -= num_args;

      switch ( op )
      {
      case op_hsbw:
        FT_TRACE4(( " hsbw" ));

        builder->parse_state = T1_Parse_Have_Width;

        builder->left_bearing.x = ADD_LONG( builder->left_bearing.x,
                                            top[0] );

        builder->advance.x = top[1];
        builder->advance.y = 0;

        /* we only want to compute the glyph's metrics */
        /* (lsb + advance width), not load the rest of */
        /* it; so exit immediately                     */
        return FT_Err_Ok;

      case op_sbw:
        FT_TRACE4(( " sbw" ));

        builder->parse_state = T1_Parse_Have_Width;

        builder->left_bearing.x = ADD_LONG( builder->left_bearing.x,
                                            top[0] );
        builder->left_bearing.y = ADD_LONG( builder->left_bearing.y,
                                            top[1] );

        builder->advance.x = top[2];
        builder->advance.y = top[3];

        /* we only want to compute the glyph's metrics */
        /* (lsb + advance width), not load the rest of */
        /* it; so exit immediately                     */
        return FT_Err_Ok;

      default:
        FT_ERROR(( "sub_00000001409F46D0:"
                   " unhandled opcode %d\n", op ));
        goto Syntax_Error;
      }

    } /* general operator processing */

  } /* while ip < limit */

  FT_TRACE4(( "..end..\n\n" ));

No_Width:
  FT_ERROR(( "sub_00000001409F46D0:"
             " no width, found op %d instead\n",
             ip[-1] ));
Syntax_Error:
  return FT_Err_Syntax_Error;

Stack_Underflow:
  return FT_Err_Stack_Underflow;
}
