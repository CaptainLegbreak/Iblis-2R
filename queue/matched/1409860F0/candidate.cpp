// iblis: lang:c
// cf2_doBlend from the published source of FreeType 2.9.1 (src/psaux/psintrp.c), with cf2_stack_count,
// cf2_stack_getReal, cf2_stack_setReal and cf2_stack_pop (src/psaux/psstack.c) and FT_MulFix (src/base/ftcalc.c,
// 64-bit path) inlined, and its record types cut down to the fields used here. It is FreeType's own code, not a
// reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

typedef int FT_Error;
typedef int FT_Int32;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long long FT_Int64;
typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
typedef unsigned int CF2_UInt;
typedef int CF2_Int;
typedef int CF2_Fixed;
typedef int CF2_Frac;
typedef FT_Error* CF2_Error;

#define ADD_INT32( a, b )                                  \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define cf2_fracToFixed( x )                                  \
          ( (x) < 0 ? -( ( -(x) + 0x2000 ) >> 14 )             \
                    :  ( (  (x) + 0x2000 ) >> 14 ) )
#define FT_THROW( e )  FT_Err_ ## e
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_THROW( e ) )

enum
{
  FT_Err_Stack_Overflow = 0x82,
  FT_Err_Stack_Underflow = 0xa1
};

typedef enum  CF2_NumberType_
{
  CF2_NumberFixed,    /* 16.16 */
  CF2_NumberFrac,     /*  2.30 */
  CF2_NumberInt       /* 32.0  */

} CF2_NumberType;

typedef struct  CF2_StackNumber_
{
  union
  {
    CF2_Fixed  r;      /* 16.16 fixed point */
    CF2_Frac   f;      /* 2.30 fixed point (for font matrix) */
    CF2_Int    i;
  } u;

  CF2_NumberType  type;

} CF2_StackNumber;

typedef struct  CF2_StackRec_
{
  void*             memory;           /* 0x00 */
  FT_Error*         error;            /* 0x08 */
  CF2_StackNumber*  buffer;           /* 0x10 */
  CF2_StackNumber*  top;              /* 0x18 */
  FT_UInt           stackSize;        /* 0x20 */

} CF2_StackRec, *CF2_Stack;

typedef struct  CFF_BlendRec_
{
  FT_Bool    usedBV;                  /* 0x00 */
  void*      font;                    /* 0x08 */
  FT_UInt    lastVsindex;             /* 0x10 */
  FT_UInt    lenNDV;                  /* 0x14 */
  CF2_Fixed* lastNDV;                 /* 0x18 */
  FT_UInt    lenBV;                   /* 0x20 */
  CF2_Fixed* BV;                      /* 0x28 */

} CFF_BlendRec, *CFF_Blend;

static inline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{
  FT_Int64 ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
}

static inline void cf2_setError(FT_Error* error, FT_Error value)
{
  if ( error && *error == 0 )
    *error = value;
}

static inline CF2_UInt cf2_stack_count(CF2_Stack stack)
{
  return (CF2_UInt)( stack->top - stack->buffer );
}

static inline CF2_Fixed cf2_stack_getReal(CF2_Stack stack, CF2_UInt idx)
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

static inline void cf2_stack_setReal(CF2_Stack stack, CF2_UInt idx, CF2_Fixed val)
{
  if ( idx > cf2_stack_count( stack ) )
  {
    CF2_SET_ERROR( stack->error, Stack_Overflow );
    return;
  }

  stack->buffer[idx].u.r  = val;
  stack->buffer[idx].type = CF2_NumberFixed;
}

static inline void cf2_stack_pop(CF2_Stack stack, CF2_UInt num)
{
  if ( num > cf2_stack_count( stack ) )
  {
    /* this case should be handled by client */
    CF2_SET_ERROR( stack->error, Stack_Underflow );
    return;
  }

  stack->top -= num;
}

// 0x00000001409860F0
void sub_00000001409860F0(const CFF_Blend blend, CF2_Stack opStack, CF2_UInt numBlends)
{
  CF2_UInt  delta;
  CF2_UInt  base;
  CF2_UInt  i, j;
  CF2_UInt  numOperands = (CF2_UInt)( numBlends * blend->lenBV );


  base  = cf2_stack_count( opStack ) - numOperands;
  delta = base + numBlends;

  for ( i = 0; i < numBlends; i++ )
  {
    const CF2_Fixed*  weight = &blend->BV[1];

    /* start with first term */
    CF2_Fixed  sum = cf2_stack_getReal( opStack, i + base );


    for ( j = 1; j < blend->lenBV; j++ )
      sum = ADD_INT32( sum,
                       FT_MulFix( *weight++,
                                  cf2_stack_getReal( opStack,
                                                     delta++ ) ) );

    /* store blended result  */
    cf2_stack_setReal( opStack, i + base, sum );
  }

  /* leave only `numBlends' results on stack */
  cf2_stack_pop( opStack, numOperands - numBlends );
}
