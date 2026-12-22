// cf2_doStems from the published source of FreeType 2.9.1 (src/psaux/psintrp.c, src/psaux/psstack.c, src/psaux/pserror.c, src/psaux/psft.c, src/psaux/psarrst.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2007-2014 Adobe Systems Incorporated.
// Copyright 2007-2013 Adobe Systems Incorporated.
// Copyright 2006-2013 Adobe Systems Incorporated.
// Copyright 2013-2014 Adobe Systems Incorporated.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

#define CF2_Fixed  CF2_F16Dot16
#define CF2_UInt  FT_UFast
#define ADD_INT32( a, b )                               \
          (FT_Int32)( (FT_UInt32)(a) + (FT_UInt32)(b) )
#define CF2_SET_ERROR( error, e )              \
          cf2_setError( error, FT_Err_##e )
#define cf2_intToFixed( i )                                              \
          ( (CF2_Fixed)( (FT_UInt32)(i) << 16 ) )
#define cf2_fracToFixed( x )                                             \
          ( (x) < 0 ? -( ( -(x) + 0x2000 ) >> 14 )                       \
                    :  ( (  (x) + 0x2000 ) >> 14 ) )
#define FALSE  0
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define TRUE   1

typedef unsigned __int64 size_t;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef int FT_Fast;
typedef unsigned int FT_UFast;
typedef signed long FT_Pos;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed int FT_Int;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_PrivateRec_
{
  unsigned char  unk0x000[0x164]; /* 0x000 */
  FT_Pos nominal_width;           /* 0x164 */
  unsigned char  unk0x168[0x10];  /* 0x168 */
} CFF_PrivateRec, *CFF_Private;
typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0xC0]; /* 0x000 */
  CFF_PrivateRec private_dict;   /* 0x0C0 */
  unsigned char  unk0x238[0x98]; /* 0x238 */
} CFF_SubFontRec;
typedef struct PS_Decoder_
{
  unsigned char  unk0x000[0x138]; /* 0x000 */
  FT_Fixed* top;                  /* 0x138 */
  unsigned char  unk0x140[0x1A0]; /* 0x140 */
  FT_Int flex_state;              /* 0x2E0 */
  unsigned char  unk0x2E4[0x44];  /* 0x2E4 */
  CFF_SubFont current_subfont;    /* 0x328 */
  unsigned char  unk0x330[0x10];  /* 0x330 */
  FT_Bool width_only;             /* 0x340 */
  unsigned char  unk0x341[0x9F];  /* 0x341 */
} PS_Decoder;
typedef FT_Int32 CF2_F16Dot16;
typedef FT_Int32 CF2_Frac;
typedef enum CF2_NumberType_
  {
    CF2_NumberFixed,
    CF2_NumberFrac,
    CF2_NumberInt
  } CF2_NumberType;
typedef struct CF2_ArrStackRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Error* error;              /* 0x008 */
  size_t sizeItem;              /* 0x010 */
  size_t allocated;             /* 0x018 */
  size_t chunk;                 /* 0x020 */
  size_t count;                 /* 0x028 */
  unsigned char  unk0x030[0x8]; /* 0x030 */
  void* ptr;                    /* 0x038 */
} CF2_ArrStackRec, *CF2_ArrStack;
typedef struct CF2_FontRec_ CF2_FontRec, *CF2_Font;
typedef struct CF2_StemHintRec_
{
  FT_Bool used;                 /* 0x000 */
  unsigned char  unk0x001[0x3]; /* 0x001 */
  CF2_F16Dot16 min;             /* 0x004 */
  CF2_F16Dot16 max;             /* 0x008 */
  CF2_F16Dot16 minDS;           /* 0x00C */
  CF2_F16Dot16 maxDS;           /* 0x010 */
} CF2_StemHintRec, *CF2_StemHint;
struct CF2_FontRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  FT_Error error;                 /* 0x008 */
  FT_Bool isT1;                   /* 0x00C */
  unsigned char  unk0x00D[0xE3];  /* 0x00D */
  PS_Decoder* decoder;            /* 0x0F0 */
  unsigned char  unk0x0F8[0x198]; /* 0x0F8 */
};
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

// cf2_arrstack_setNumElements
FT_Bool sub_00000001409F4F90(CF2_ArrStack arrstack, size_t numElements);   // 0x00000001409F4F90
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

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

static CF2_Fixed cf2_getNominalWidthX(PS_Decoder* decoder)
{

  return cf2_intToFixed(
           decoder->current_subfont->private_dict.nominal_width );
}

static void cf2_arrstack_push(CF2_ArrStack arrstack, const void* ptr)
{

  if ( arrstack->count == arrstack->allocated )
  {
    /* grow the buffer by one chunk */
    if ( !sub_00000001409F4F90(
           arrstack, arrstack->allocated + arrstack->chunk ) )
    {
      /* on error, ignore the push */
      return;
    }
  }

  {
    size_t  offset = arrstack->count * arrstack->sizeItem;
    void*   newPtr = (FT_Byte*)arrstack->ptr + offset;

    FT_MEM_COPY( newPtr, ptr, arrstack->sizeItem );
    arrstack->count += 1;
  }
}

static void cf2_stack_clear(CF2_Stack stack)
{
  stack->top = stack->buffer;
}

// 0x00000001409F8740
void sub_00000001409F8740(const CF2_Font font, CF2_Stack opStack, CF2_ArrStack stemHintArray, CF2_Fixed* width, FT_Bool* haveWidth, CF2_Fixed hintOffset)
{
  CF2_UInt  i;
  CF2_UInt  count       = cf2_stack_count( opStack );
  FT_Bool   hasWidthArg = (FT_Bool)( count & 1 );

  /* variable accumulates delta values from operand stack */
  CF2_Fixed  position = hintOffset;

  if ( font->isT1 && !font->decoder->flex_state && !*haveWidth )
    ;

  if ( !font->isT1 && hasWidthArg && !*haveWidth )
    *width = ADD_INT32( cf2_stack_getReal( opStack, 0 ),
                        cf2_getNominalWidthX( font->decoder ) );

  if ( font->decoder->width_only )
    goto exit;

  for ( i = hasWidthArg ? 1 : 0; i < count; i += 2 )
  {
    /* construct a CF2_StemHint and push it onto the list */
    CF2_StemHintRec  stemhint;

    stemhint.min =
    position     = ADD_INT32( position,
                              cf2_stack_getReal( opStack, i ) );
    stemhint.max =
    position     = ADD_INT32( position,
                              cf2_stack_getReal( opStack, i + 1 ) );

    stemhint.used  = FALSE;
    stemhint.maxDS =
    stemhint.minDS = 0;

    cf2_arrstack_push( stemHintArray, &stemhint ); /* defer error check */
  }

  cf2_stack_clear( opStack );

exit:
  /* sub_00000001409F8740 must define a width (may be default) */
  *haveWidth = TRUE;
}
