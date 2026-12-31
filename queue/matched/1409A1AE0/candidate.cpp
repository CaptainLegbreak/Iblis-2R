// FT_Bitmap_Convert of FreeType 2.9.1, src/base/ftbitmap.c (FreeType licence): the library's own text.
// iblis: lang:c
#include <stddef.h>
#include <string.h>

typedef unsigned char FT_Byte;
typedef signed char FT_Char;
typedef unsigned char FT_Bool;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt32;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef signed long FT_Pos;
typedef int FT_Error;
#define FT_Err_Ok 0
#define FT_THROW( e ) FT_ERR_ ## e
#define FT_ERR_Unknown_File_Format 0x02
#define FT_ERR_Invalid_File_Format 0x03
#define FT_ERR_Invalid_Argument 0x06
#define FT_ERR_Unimplemented_Feature 0x07
#define FT_ERR_Invalid_Table 0x08
#define FT_ERR_Invalid_Offset 0x09
#define FT_ERR_Array_Too_Large 0x0A
#define FT_ERR_Out_Of_Memory 0x40
#define FT_ERR_Invalid_Stream_Operation 0x55
#define FT_SET_ERROR( expression ) ( ( error = (expression) ) != 0 )

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_
{
    void* user;                                                             /* 0x00 */
    void* (*alloc)( FT_Memory memory, long size );                          /* 0x08 */
    void (*free)( FT_Memory memory, void* block );                          /* 0x10 */
    void* (*realloc)( FT_Memory memory, long cur_size, long new_size, void* block );   /* 0x18 */
};
typedef struct FT_StreamRec_* FT_Stream;
struct FT_StreamRec_
{
    unsigned char* base;                                                    /* 0x00 */
    unsigned long size;                                                     /* 0x08 */
    unsigned long pos;                                                      /* 0x0C */
    void* descriptor;                                                       /* 0x10 */
    void* pathname;                                                         /* 0x18 */
    unsigned long (*read)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );   /* 0x20 */
    void (*close)( FT_Stream stream );                                      /* 0x28 */
    FT_Memory memory;                                                       /* 0x30 */
    unsigned char* cursor;                                                  /* 0x38 */
    unsigned char* limit;                                                   /* 0x40 */
};

typedef struct FT_LibraryRec_
{
    FT_Memory memory;                                                       /* 0x00 */
} *FT_Library;
typedef struct FT_Bitmap_
{
    unsigned int rows;                                                      /* 0x00 */
    unsigned int width;                                                     /* 0x04 */
    int pitch;                                                              /* 0x08 */
    unsigned char* buffer;                                                  /* 0x10 */
    unsigned short num_grays;                                               /* 0x18 */
    unsigned char pixel_mode;                                               /* 0x1A */
    unsigned char palette_mode;                                             /* 0x1B */
    void* palette;                                                          /* 0x20 */
} FT_Bitmap;
enum { FT_PIXEL_MODE_NONE = 0, FT_PIXEL_MODE_MONO, FT_PIXEL_MODE_GRAY, FT_PIXEL_MODE_GRAY2, FT_PIXEL_MODE_GRAY4, FT_PIXEL_MODE_LCD, FT_PIXEL_MODE_LCD_V, FT_PIXEL_MODE_BGRA };
#define FT_ULONG_MAX 0xFFFFFFFFUL
#define FT_ERR_Invalid_Library_Handle 0x21

static __forceinline void
ft_mem_free( FT_Memory memory, const void *P )
{
    if ( P )
      memory->free( memory, (void*)P );
}

static __forceinline void*
ft_mem_qrealloc( FT_Memory  memory,
                 FT_Long    item_size,
                 FT_Long    cur_count,
                 FT_Long    new_count,
                 void*      block,
                 FT_Error  *p_error )
{
    FT_Error  error = FT_Err_Ok;

    if ( cur_count < 0 || new_count < 0 || item_size < 0 )
    {
      /* may help catch/prevent nasty security issues */
      error = FT_THROW( Invalid_Argument );
    }
    else if ( new_count == 0 || item_size == 0 )
    {
      ft_mem_free( memory, block );
      block = NULL;
    }
    else if ( new_count > 0x7FFFFFFF / item_size )
    {
      error = FT_THROW( Array_Too_Large );
    }
    else if ( cur_count == 0 )
    {
      block = memory->alloc( memory, new_count * item_size );
      if ( block == NULL )
        error = FT_THROW( Out_Of_Memory );
    }
    else
    {
      void*    block2;
      FT_Long  cur_size = cur_count * item_size;
      FT_Long  new_size = new_count * item_size;

      block2 = memory->realloc( memory, cur_size, new_size, block );
      if ( !block2 )
        error = FT_THROW( Out_Of_Memory );
      else
        block = block2;
    }

    *p_error = error;
    return block;
}


static __forceinline FT_Byte
ft_gray_for_premultiplied_srgb_bgra( const FT_Byte* bgra )
{
    FT_UInt  a = bgra[3];
    FT_UInt  l;


    /* Short-circuit transparent color to avoid division by zero. */
    if ( !a )
      return 0;

    /*
     * Luminosity for sRGB is defined using ~0.2126,0.7152,0.0722
     * coefficients for RGB channels *on the linear colors*.
     * A gamma of 2.2 is fair to assume.  And then, we need to
     * undo the premultiplication too.
     */
    l = (  4732UL /* 0.0722 * 65536 */ * bgra[0] * bgra[0] +
          46871UL /* 0.7152 * 65536 */ * bgra[1] * bgra[1] +
          13933UL /* 0.2126 * 65536 */ * bgra[2] * bgra[2] ) >> 16;

    /*
     * Final transparency can be determined as follows.
     *
     * - If alpha is zero, we want 0.
     * - If alpha is zero and luminosity is zero, we want 255.
     * - If alpha is zero and luminosity is one, we want 0.
     *
     * So the formula is a * (1 - l) = a - l * a.
     *
     * We still need to undo premultiplication by dividing l by a*a.
     */
    return (FT_Byte)( a - l / a );
}

// __restrict, allowed with proof (owner, 2026-12-30). target never overlaps source or the pixel buffers: the function has one
// call, at 0x14097D845 in tt_face_load_sbit_image (0x14097D610), and its address is taken nowhere. That call passes the address
// of new_map, a bitmap in the caller's own stack frame that FT_Bitmap_Init has just cleared, while source is the caller's
// parameter map (loaded from its argument at +0x1EB), and target->buffer is allocated here, so none of them can be that local.
// 0x00000001409A1AE0
FT_Error sub_00000001409A1AE0( FT_Library        library,
                               const FT_Bitmap  *source,
                               FT_Bitmap        *__restrict target,
                               FT_Int            unused_alignment )
{
    /* every caller passes 1, and link-time code generation put that into the body */
    const FT_Int  alignment = 1;
    FT_Error   error = FT_Err_Ok;
    FT_Memory  memory;

    FT_Byte*  s;
    FT_Byte*  t;


    if ( !library )
      return FT_THROW( Invalid_Library_Handle );

    if ( !source || !target )
      return FT_THROW( Invalid_Argument );

    memory = library->memory;

    switch ( source->pixel_mode )
    {
    case FT_PIXEL_MODE_MONO:
    case FT_PIXEL_MODE_GRAY:
    case FT_PIXEL_MODE_GRAY2:
    case FT_PIXEL_MODE_GRAY4:
    case FT_PIXEL_MODE_LCD:
    case FT_PIXEL_MODE_LCD_V:
    case FT_PIXEL_MODE_BGRA:
      {
        FT_Int    pad, old_target_pitch, target_pitch;
        FT_ULong  old_size;


        old_target_pitch = target->pitch;
        if ( old_target_pitch < 0 )
          old_target_pitch = -old_target_pitch;

        old_size = target->rows * (FT_UInt)old_target_pitch;

        target->pixel_mode = FT_PIXEL_MODE_GRAY;
        target->rows       = source->rows;
        target->width      = source->width;

        pad = 0;
        if ( alignment > 0 )
        {
          pad = (FT_Int)source->width % alignment;
          if ( pad != 0 )
            pad = alignment - pad;
        }

        target_pitch = (FT_Int)source->width + pad;

        if ( target_pitch > 0                                               &&
             (FT_ULong)target->rows > FT_ULONG_MAX / (FT_ULong)target_pitch )
          return FT_THROW( Invalid_Argument );

        if ( ( target->buffer = (unsigned char*)ft_mem_qrealloc( memory, sizeof ( *target->buffer ), (FT_Long)old_size, (FT_Long)( target->rows * (FT_UInt)target_pitch ), target->buffer, &error ), error != 0 ) )
          return error;

        target->pitch = target->pitch < 0 ? -target_pitch : target_pitch;
      }
      break;

    default:
      error = FT_THROW( Invalid_Argument );
    }

    s = source->buffer;
    t = target->buffer;

    /* take care of bitmap flow */
    if ( source->pitch < 0 )
      s -= source->pitch * (FT_Int)( source->rows - 1 );
    if ( target->pitch < 0 )
      t -= target->pitch * (FT_Int)( target->rows - 1 );

    switch ( source->pixel_mode )
    {
    case FT_PIXEL_MODE_MONO:
      {
        FT_UInt  i;


        target->num_grays = 2;

        for ( i = source->rows; i > 0; i-- )
        {
          FT_Byte*  ss = s;
          FT_Byte*  tt = t;
          FT_UInt   j;


          /* get the full bytes */
          for ( j = source->width >> 3; j > 0; j-- )
          {
            FT_Int  val = ss[0]; /* avoid a byte->int cast on each line */


            tt[0] = (FT_Byte)( ( val & 0x80 ) >> 7 );
            tt[1] = (FT_Byte)( ( val & 0x40 ) >> 6 );
            tt[2] = (FT_Byte)( ( val & 0x20 ) >> 5 );
            tt[3] = (FT_Byte)( ( val & 0x10 ) >> 4 );
            tt[4] = (FT_Byte)( ( val & 0x08 ) >> 3 );
            tt[5] = (FT_Byte)( ( val & 0x04 ) >> 2 );
            tt[6] = (FT_Byte)( ( val & 0x02 ) >> 1 );
            tt[7] = (FT_Byte)(   val & 0x01 );

            tt += 8;
            ss += 1;
          }

          /* get remaining pixels (if any) */
          j = source->width & 7;
          if ( j > 0 )
          {
            FT_Int  val = *ss;


            for ( ; j > 0; j-- )
            {
              tt[0] = (FT_Byte)( ( val & 0x80 ) >> 7);
              val <<= 1;
              tt   += 1;
            }
          }

          s += source->pitch;
          t += target->pitch;
        }
      }
      break;


    case FT_PIXEL_MODE_GRAY:
    case FT_PIXEL_MODE_LCD:
    case FT_PIXEL_MODE_LCD_V:
      {
        FT_Int   width = (FT_Int)source->width;
        FT_UInt  i;


        target->num_grays = 256;

        for ( i = source->rows; i > 0; i-- )
        {
          memcpy( t, s, (FT_ULong)width * sizeof ( *t ) );

          s += source->pitch;
          t += target->pitch;
        }
      }
      break;


    case FT_PIXEL_MODE_GRAY2:
      {
        FT_UInt  i;


        target->num_grays = 4;

        for ( i = source->rows; i > 0; i-- )
        {
          FT_Byte*  ss = s;
          FT_Byte*  tt = t;
          FT_UInt   j;


          /* get the full bytes */
          for ( j = source->width >> 2; j > 0; j-- )
          {
            FT_Int  val = ss[0];


            tt[0] = (FT_Byte)( ( val & 0xC0 ) >> 6 );
            tt[1] = (FT_Byte)( ( val & 0x30 ) >> 4 );
            tt[2] = (FT_Byte)( ( val & 0x0C ) >> 2 );
            tt[3] = (FT_Byte)( ( val & 0x03 ) );

            ss += 1;
            tt += 4;
          }

          j = source->width & 3;
          if ( j > 0 )
          {
            FT_Int  val = ss[0];


            for ( ; j > 0; j-- )
            {
              tt[0]  = (FT_Byte)( ( val & 0xC0 ) >> 6 );
              val  <<= 2;
              tt    += 1;
            }
          }

          s += source->pitch;
          t += target->pitch;
        }
      }
      break;


    case FT_PIXEL_MODE_GRAY4:
      {
        FT_UInt  i;


        target->num_grays = 16;

        for ( i = source->rows; i > 0; i-- )
        {
          FT_Byte*  ss = s;
          FT_Byte*  tt = t;
          FT_UInt   j;


          /* get the full bytes */
          for ( j = source->width >> 1; j > 0; j-- )
          {
            FT_Int  val = ss[0];


            tt[0] = (FT_Byte)( ( val & 0xF0 ) >> 4 );
            tt[1] = (FT_Byte)( ( val & 0x0F ) );

            ss += 1;
            tt += 2;
          }

          if ( source->width & 1 )
            tt[0] = (FT_Byte)( ( ss[0] & 0xF0 ) >> 4 );

          s += source->pitch;
          t += target->pitch;
        }
      }
      break;


    case FT_PIXEL_MODE_BGRA:
      {
        FT_UInt  i;


        target->num_grays = 256;

        for ( i = source->rows; i > 0; i-- )
        {
          FT_Byte*  ss = s;
          FT_Byte*  tt = t;
          FT_UInt   j;


          for ( j = source->width; j > 0; j-- )
          {
            tt[0] = ft_gray_for_premultiplied_srgb_bgra( ss );

            ss += 4;
            tt += 1;
          }

          s += source->pitch;
          t += target->pitch;
        }
      }
      break;

    default:
      ;
    }

    return error;
}
