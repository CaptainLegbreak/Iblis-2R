// cf2_doFlex from the published source of FreeType 2.9.1 (src/psaux/psintrp.c, src/psaux/psstack.c, src/psaux/pserror.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 2007-2013 Adobe Systems Incorporated.
// Copyright 2006-2013 Adobe Systems Incorporated.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define CF2_Fixed  CF2_F16Dot16
#define CF2_UInt  FT_UFast
#define CF2_Int   FT_Fast
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FALSE  0
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_Err_##e )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define cf2_fracToFixed( x )                                             \
          ( (x) < 0 ? -( ( -(x) + 0x2000 ) >> 14 )                       \
                    :  ( (  (x) + 0x2000 ) >> 14 ) )
#define NEG_INT32( a )                                  \
          (FT_Int32)( (FT_UInt32)0 - (FT_UInt32)(a) )
#define cf2_fixedAbs( x )                                                \
          ( (x) < 0 ? NEG_INT32( x ) : (x) )
#define SUB_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) - (FT_UInt32)(b) )

typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef unsigned char FT_Bool;
typedef int FT_Error;
typedef FT_Int32 CF2_F16Dot16;
typedef FT_Int32 CF2_Frac;
typedef enum CF2_NumberType_
  {
    CF2_NumberFixed,
    CF2_NumberFrac,
    CF2_NumberInt
  } CF2_NumberType;
typedef struct CF2_GlyphPathRec_
{
  unsigned char  unk0x000[0x4968]; /* 0x000 */
} CF2_GlyphPathRec, *CF2_GlyphPath;
typedef struct CF2_StackNumber_
{
  union { CF2_F16Dot16 r; CF2_Frac f; FT_Fast i; } u; /* 0x000 */
  CF2_NumberType type;                             /* 0x004 */
} CF2_StackNumber;
typedef struct CF2_StackRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Error* error;              /* 0x008 */
  CF2_StackNumber* buffer;      /* 0x010 */
  CF2_StackNumber* top;         /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} CF2_StackRec, *CF2_Stack;

enum
{
  FT_Err_Stack_Overflow = 0x82
};

// cf2_glyphpath_curveTo
void sub_00000001409F84C0(CF2_GlyphPath glyphpath, CF2_F16Dot16 x1, CF2_F16Dot16 y1, CF2_F16Dot16 x2, CF2_F16Dot16 y2, CF2_F16Dot16 x3, CF2_F16Dot16 y3);   // 0x00000001409F84C0

static CF2_UInt cf2_stack_count(CF2_Stack stack)
{
  return (CF2_UInt)( stack->top - stack->buffer );
}

static void cf2_setError(FT_Error* error, FT_Error value)
{
  if ( error && !*error )
    *error = value;
}

static CF2_Fixed cf2_stack_getReal(CF2_Stack stack, CF2_UInt idx)
{

  if ( idx >= cf2_stack_count( stack ) )
  {
    CF2_SET_ERROR( stack->error, Stack_Overflow );
    return cf2_intToFixed( 0 );    /* bounds error */
  }

  switch ( stack->buffer[idx].type )
  {
  case CF2_NumberInt:
    return cf2_intToFixed( stack->buffer[idx].u.i );
  case CF2_NumberFrac:
    return cf2_fracToFixed( stack->buffer[idx].u.f );
  default:
    return stack->buffer[idx].u.r;
  }
}

static void cf2_stack_clear(CF2_Stack stack)
{
  stack->top = stack->buffer;
}

// 0x00000001409F8990
void sub_00000001409F8990(CF2_Stack opStack, CF2_Fixed* curX, CF2_Fixed* curY, CF2_GlyphPath glyphPath, const FT_Bool* readFromStack, FT_Bool doConditionalLastRead)
{
  CF2_Fixed  vals[14];
  CF2_UInt   idx;
  FT_Bool    isHFlex;
  CF2_Int    top, i, j;

  vals[0] = *curX;
  vals[1] = *curY;
  idx     = 0;
  isHFlex = FT_BOOL( readFromStack[9] == FALSE );
  top     = isHFlex ? 9 : 10;

  for ( i = 0; i < top; i++ )
  {
    vals[i + 2] = vals[i];
    if ( readFromStack[i] )
      vals[i + 2] = ADD_INT32( vals[i + 2], cf2_stack_getReal( opStack,
                                                               idx++ ) );
  }

  if ( isHFlex )
    vals[9 + 2] = *curY;

  if ( doConditionalLastRead )
  {
    FT_Bool    lastIsX = (FT_Bool)(
                           cf2_fixedAbs( SUB_INT32( vals[10], *curX ) ) >
                           cf2_fixedAbs( SUB_INT32( vals[11], *curY ) ) );
    CF2_Fixed  lastVal = cf2_stack_getReal( opStack, idx );

    if ( lastIsX )
    {
      vals[12] = ADD_INT32( vals[10], lastVal );
      vals[13] = *curY;
    }
    else
    {
      vals[12] = *curX;
      vals[13] = ADD_INT32( vals[11], lastVal );
    }
  }
  else
  {
    if ( readFromStack[10] )
      vals[12] = ADD_INT32( vals[10],
                            cf2_stack_getReal( opStack, idx++ ) );
    else
      vals[12] = *curX;

    if ( readFromStack[11] )
      vals[13] = ADD_INT32( vals[11],
                            cf2_stack_getReal( opStack, idx ) );
    else
      vals[13] = *curY;
  }

  for ( j = 0; j < 2; j++ )
    sub_00000001409F84C0( glyphPath, vals[j * 6 + 2],
                                      vals[j * 6 + 3],
                                      vals[j * 6 + 4],
                                      vals[j * 6 + 5],
                                      vals[j * 6 + 6],
                                      vals[j * 6 + 7] );

  cf2_stack_clear( opStack );

  *curX = vals[12];
  *curY = vals[13];
}
