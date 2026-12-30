// FT_Load_Glyph from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftfntfmt.c, src/base/ftoutln.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
extern "C" char* strstr(const char* sz, const char* szFind);

#define FALSE  0
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )
#define NULL  0
#define FT_LOAD_NO_RECURSE                   ( 1L << 10 )
#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_LOAD_IGNORE_TRANSFORM             ( 1L << 11 )
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define FT_LOAD_NO_BITMAP                    ( 1L << 3 )
#define FT_LOAD_RENDER                       ( 1L << 2 )
#define FT_LOAD_BITMAP_METRICS_ONLY          ( 1L << 22 )
#define FT_LOAD_NO_AUTOHINT                  ( 1L << 15 )
#define FT_MODULE( x )  ( (FT_Module)(x) )
#define FT_MODULE_CLASS( x )    FT_MODULE( x )->clazz
#define FT_MODULE_DRIVER_SCALABLE      0x100
#define FT_DRIVER_IS_SCALABLE( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                      FT_MODULE_DRIVER_SCALABLE )
#define FT_MODULE_DRIVER_NO_OUTLINES   0x200
#define FT_DRIVER_USES_OUTLINES( x )  !( FT_MODULE_CLASS( x )->module_flags & \
                                         FT_MODULE_DRIVER_NO_OUTLINES )
#define FT_FACE_FLAG_TRICKY            ( 1L << 13 )
#define FT_IS_TRICKY( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_TRICKY )
#define FT_LOAD_FORCE_AUTOHINT               ( 1L << 5 )
#define FT_MODULE_DRIVER_HAS_HINTER    0x400
#define FT_DRIVER_HAS_HINTER( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                     FT_MODULE_DRIVER_HAS_HINTER )
#define TRUE   1
#define FT_LOAD_TARGET_MODE( x )  ( (FT_Render_Mode)( ( (x) >> 16 ) & 15 ) )
#define ft_strstr   strstr
#define FT_SERVICE_ID_FONT_FORMAT  "font-format"
#define FT_BEGIN_STMNT  do {
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_END_STMNT    } while ( 0 )
#define FT_FACE_FIND_SERVICE( face, ptr, id )                               \
  FT_BEGIN_STMNT                                                            \
    FT_Module    module = FT_MODULE( FT_FACE( face )->driver );             \
    FT_Pointer   _tmp_  = NULL;                                             \
    FT_Pointer*  _pptr_ = (FT_Pointer*)&(ptr);                              \
                                                                            \
                                                                            \
    if ( module->clazz->get_interface )                                     \
      _tmp_ = module->clazz->get_interface( module, FT_SERVICE_ID_ ## id ); \
    *_pptr_ = _tmp_;                                                        \
  FT_END_STMNT
#define FT_HINTING_ADOBE     1
#define FT_MODULE_DRIVER_HINTS_LIGHTLY 0x800
#define FT_DRIVER_HINTS_LIGHTLY( x )  ( FT_MODULE_CLASS( x )->module_flags & \
                                        FT_MODULE_DRIVER_HINTS_LIGHTLY )
#define FT_FACE_FLAG_SFNT              ( 1L <<  3 )
#define FT_IS_SFNT( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SFNT )
#define FT_FACE_FLAG_FIXED_SIZES       ( 1L <<  1 )
#define FT_HAS_FIXED_SIZES( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_FIXED_SIZES )
#define FT_LOAD_SBITS_ONLY                   ( 1L << 14 )
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define FT_PIX_CEIL_LONG( x )      FT_PIX_FLOOR( ADD_LONG( (x), 63 ) )
#define SUB_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) - (FT_ULong)(b) )
#define FT_PIX_ROUND_LONG( x )     FT_PIX_FLOOR( ADD_LONG( (x), 32 ) )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_LOAD_VERTICAL_LAYOUT              ( 1L << 4 )
#define FT_LOAD_LINEAR_DESIGN                ( 1L << 13 )
#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )
#define FT_MOVE_SIGN( x, x_unsigned, s ) \
  FT_BEGIN_STMNT                         \
    if ( x < 0 )                         \
    {                                    \
      x_unsigned = 0U - (x_unsigned);    \
      s          = -s;                   \
    }                                    \
  FT_END_STMNT
#define NEG_LONG( a )                                \
          (FT_Long)( (FT_ULong)0 - (FT_ULong)(a) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define FT_FACE_LIBRARY( x )  FT_FACE_DRIVER( x )->root.library
#define FT_RENDERER( x )       ( (FT_Renderer)(x) )
#define FT_LOAD_MONOCHROME                   ( 1L << 12 )
#define FT_ERR_NEQ( x, e )                                       \
          ( FT_ERROR_BASE( x ) != FT_ERROR_BASE( FT_Err_##e ) )
#define FT_ERROR_BASE( x )    ( (x) & 0xFF )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Cannot_Render_Glyph = 0x13,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Face_Handle = 0x23,
  FT_Err_Unimplemented_Feature = 7
};

typedef signed int FT_Int32;
typedef unsigned __int64 FT_UInt64;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Bitmap_
{
  unsigned int rows;            /* 0x000 */
  unsigned int width;           /* 0x004 */
  int pitch;                    /* 0x008 */
  unsigned char  unk0x00C[0xE]; /* 0x00C */
  unsigned char pixel_mode;     /* 0x01A */
  unsigned char  unk0x01B[0xD]; /* 0x01B */
} FT_Bitmap;
typedef struct FT_Outline_
{
  short n_contours;             /* 0x000 */
  short n_points;               /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Vector* points;            /* 0x008 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
  short* contours;              /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} FT_Outline;
typedef enum FT_Glyph_Format_
  {
    FT_GLYPH_FORMAT_NONE = ( ( (unsigned long)0 << 24 ) | ( (unsigned long)0 << 16 ) | ( (unsigned long)0 << 8 ) | (unsigned long)0 ),
    FT_GLYPH_FORMAT_COMPOSITE = ( ( (unsigned long)'c' << 24 ) | ( (unsigned long)'o' << 16 ) | ( (unsigned long)'m' << 8 ) | (unsigned long)'p' ),
    FT_GLYPH_FORMAT_BITMAP = ( ( (unsigned long)'b' << 24 ) | ( (unsigned long)'i' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'s' ),
    FT_GLYPH_FORMAT_OUTLINE = ( ( (unsigned long)'o' << 24 ) | ( (unsigned long)'u' << 16 ) | ( (unsigned long)'t' << 8 ) | (unsigned long)'l' ),
    FT_GLYPH_FORMAT_PLOTTER = ( ( (unsigned long)'p' << 24 ) | ( (unsigned long)'l' << 16 ) | ( (unsigned long)'o' << 8 ) | (unsigned long)'t' )
  } FT_Glyph_Format;
typedef unsigned __int64 size_t;
typedef unsigned char FT_Bool;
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
typedef struct FT_Matrix_
{
  FT_Fixed xx, xy; /* 0x000 */
  FT_Fixed yx, yy; /* 0x008 */
} FT_Matrix;
typedef struct FT_ListNodeRec_* FT_ListNode;
typedef struct FT_ListNodeRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_ListNode next;             /* 0x008 */
  void* data;                   /* 0x010 */
} FT_ListNodeRec;
typedef struct FT_ListRec_
{
  FT_ListNode head;             /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
} FT_ListRec;
typedef struct FT_Glyph_Metrics_
{
  FT_Pos width;        /* 0x000 */
  FT_Pos height;       /* 0x004 */
  FT_Pos horiBearingX; /* 0x008 */
  FT_Pos horiBearingY; /* 0x00C */
  FT_Pos horiAdvance;  /* 0x010 */
  FT_Pos vertBearingX; /* 0x014 */
  FT_Pos vertBearingY; /* 0x018 */
  FT_Pos vertAdvance;  /* 0x01C */
} FT_Glyph_Metrics;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_ModuleRec_* FT_Module;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_RendererRec_* FT_Renderer;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x62]; /* 0x00C */
  FT_Short height;               /* 0x06E */
  unsigned char  unk0x070[0x8];  /* 0x070 */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x8];  /* 0x088 */
  FT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x38]; /* 0x098 */
  FT_Face_Internal internal;     /* 0x0D0 */
} FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x4]; /* 0x000 */
  FT_Fixed x_scale;             /* 0x004 */
  FT_Fixed y_scale;             /* 0x008 */
  unsigned char  unk0x00C[0x8]; /* 0x00C */
  FT_Pos height;                /* 0x014 */
  unsigned char  unk0x018[0x4]; /* 0x018 */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Size_Internal internal;     /* 0x038 */
} FT_SizeRec;
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_Slot_InternalRec_* FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
{
  FT_Library library;            /* 0x000 */
  FT_Face face;                  /* 0x008 */
  FT_GlyphSlot next;             /* 0x010 */
  unsigned char  unk0x018[0x18]; /* 0x018 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  FT_Fixed linearHoriAdvance;    /* 0x050 */
  FT_Fixed linearVertAdvance;    /* 0x054 */
  FT_Vector advance;             /* 0x058 */
  FT_Glyph_Format format;        /* 0x060 */
  unsigned char  unk0x064[0x4];  /* 0x064 */
  FT_Bitmap bitmap;              /* 0x068 */
  FT_Int bitmap_left;            /* 0x090 */
  FT_Int bitmap_top;             /* 0x094 */
  FT_Outline outline;            /* 0x098 */
  FT_UInt num_subglyphs;         /* 0x0C0 */
  unsigned char  unk0x0C4[0x4];  /* 0x0C4 */
  FT_SubGlyph subglyphs;         /* 0x0C8 */
  void* control_data;            /* 0x0D0 */
  long control_len;              /* 0x0D8 */
  FT_Pos lsb_delta;              /* 0x0DC */
  FT_Pos rsb_delta;              /* 0x0E0 */
  unsigned char  unk0x0E4[0x4];  /* 0x0E4 */
  void* other;                   /* 0x0E8 */
  FT_Slot_Internal internal;     /* 0x0F0 */
} FT_GlyphSlotRec;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef FT_Pointer FT_Module_Interface;
typedef FT_Module_Interface (*FT_Module_Requester)( FT_Module module, const char* name );
typedef struct FT_Module_Class_
{
  FT_ULong module_flags;             /* 0x000 */
  unsigned char  unk0x004[0x14];     /* 0x004 */
  const void* module_interface;      /* 0x018 */
  unsigned char  unk0x020[0x10];     /* 0x020 */
  FT_Module_Requester get_interface; /* 0x030 */
} FT_Module_Class;
typedef FT_Error (*FT_Renderer_RenderFunc)( FT_Renderer renderer, FT_GlyphSlot slot, FT_Render_Mode mode, const FT_Vector* origin );
typedef FT_Error (*FT_Renderer_TransformFunc)( FT_Renderer renderer, FT_GlyphSlot slot, const FT_Matrix* matrix, const FT_Vector* delta );
typedef struct FT_Renderer_Class_
{
  FT_Module_Class root;                      /* 0x000 */
  FT_Glyph_Format glyph_format;              /* 0x038 */
  unsigned char  unk0x03C[0xC];              /* 0x03C */
  FT_Renderer_TransformFunc transform_glyph; /* 0x048 */
  unsigned char  unk0x050[0x18];             /* 0x050 */
} FT_Renderer_Class;
typedef struct FT_SubGlyphRec_  FT_SubGlyphRec;
typedef FT_Error (*FT_Slot_LoadFunc)( FT_GlyphSlot slot, FT_Size size, FT_UInt glyph_index, FT_Int32 load_flags );
typedef struct FT_Driver_ClassRec_
{
  FT_Module_Class root;          /* 0x000 */
  unsigned char  unk0x038[0x40]; /* 0x038 */
  FT_Slot_LoadFunc load_glyph;   /* 0x078 */
  unsigned char  unk0x080[0x28]; /* 0x080 */
} FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_AutoHinterRec_ *FT_AutoHinter;
typedef FT_Error (*FT_AutoHinter_GlyphLoadFunc)( FT_AutoHinter hinter, FT_GlyphSlot slot, FT_Size size, FT_UInt glyph_index, FT_Int32 load_flags );
typedef struct FT_AutoHinter_InterfaceRec_
{
  unsigned char  unk0x000[0x18];          /* 0x000 */
  FT_AutoHinter_GlyphLoadFunc load_glyph; /* 0x018 */
} FT_AutoHinter_InterfaceRec, *FT_AutoHinter_Interface;
typedef struct FT_Face_InternalRec_
{
  FT_Matrix transform_matrix;    /* 0x000 */
  FT_Vector transform_delta;     /* 0x010 */
  FT_Int transform_flags;        /* 0x018 */
  unsigned char  unk0x01C[0x4C]; /* 0x01C */
} FT_Face_InternalRec;
typedef struct FT_Slot_InternalRec_  FT_GlyphSlot_InternalRec;
typedef struct FT_Size_InternalRec_  FT_Size_InternalRec;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz;       /* 0x000 */
  FT_Library library;           /* 0x008 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
} FT_ModuleRec;
typedef struct FT_RendererRec_
{
  FT_ModuleRec root;             /* 0x000 */
  FT_Renderer_Class* clazz;      /* 0x018 */
  FT_Glyph_Format glyph_format;  /* 0x020 */
  unsigned char  unk0x024[0x4C]; /* 0x024 */
  FT_Renderer_RenderFunc render; /* 0x070 */
} FT_RendererRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;             /* 0x000 */
  FT_Driver_Class clazz;         /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
} FT_DriverRec;
typedef struct FT_LibraryRec_
{
  unsigned char  unk0x000[0x118]; /* 0x000 */
  FT_ListRec renderers;           /* 0x118 */
  FT_Renderer cur_renderer;       /* 0x128 */
  FT_Module auto_hinter;          /* 0x130 */
  unsigned char  unk0x138[0x28];  /* 0x138 */
} FT_LibraryRec;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x1A];   /* 0x000 */
  FT_UShort maxSizeOfInstructions; /* 0x01A */
  unsigned char  unk0x01C[0x4];    /* 0x01C */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x98];  /* 0x0D8 */
  TT_MaxProfile max_profile;      /* 0x170 */
  unsigned char  unk0x190[0x1E0]; /* 0x190 */
  FT_ULong font_program_size;     /* 0x370 */
  unsigned char  unk0x374[0xC];   /* 0x374 */
  FT_ULong cvt_program_size;      /* 0x380 */
  unsigned char  unk0x384[0x70];  /* 0x384 */
  FT_ULong num_locations;         /* 0x3F4 */
  unsigned char  unk0x3F8[0x98];  /* 0x3F8 */
} TT_FaceRec;
typedef struct PS_DriverRec_
{
  FT_DriverRec root;             /* 0x000 */
  FT_UInt hinting_engine;        /* 0x038 */
  unsigned char  unk0x03C[0x2C]; /* 0x03C */
} PS_DriverRec, *PS_Driver;

// ft_glyphslot_free_bitmap
void sub_00000001409638B0(FT_GlyphSlot slot);   // 0x00000001409638B0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// ft_glyphslot_preset_bitmap
void sub_0000000140963910(FT_GlyphSlot slot, FT_Render_Mode mode, const FT_Vector* origin);   // 0x0000000140963910
// iblis: differs FreeType prototype; this unit spells the record types its own way
// FT_Vector_Transform
void sub_0000000140966770(FT_Vector* vector, const FT_Matrix* matrix);   // 0x0000000140966770
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline void ft_glyphslot_clear(FT_GlyphSlot slot)
{
  /* free bitmap if needed */
  sub_00000001409638B0( slot );

  /* clear all public fields in the glyph slot */
  FT_ZERO( &slot->metrics );
  FT_ZERO( &slot->outline );

  slot->bitmap.width      = 0;
  slot->bitmap.rows       = 0;
  slot->bitmap.pitch      = 0;
  slot->bitmap.pixel_mode = 0;
  /* `slot->bitmap.buffer' has been handled by sub_00000001409638B0 */

  slot->bitmap_left   = 0;
  slot->bitmap_top    = 0;
  slot->num_subglyphs = 0;
  slot->subglyphs     = NULL;
  slot->control_data  = NULL;
  slot->control_len   = 0;
  slot->other         = NULL;
  slot->format        = FT_GLYPH_FORMAT_NONE;

  slot->linearHoriAdvance = 0;
  slot->linearVertAdvance = 0;
  slot->lsb_delta         = 0;
  slot->rsb_delta         = 0;
}

static __forceinline const char* FT_Get_Font_Format(FT_Face face)
{
  const char*  result = NULL;

  if ( face )
    FT_FACE_FIND_SERVICE( face, result, FONT_FORMAT );

  return result;
}

static __forceinline FT_Error FT_Outline_Check(FT_Outline* outline)
{
  if ( outline )
  {
    FT_Int  n_points   = outline->n_points;
    FT_Int  n_contours = outline->n_contours;
    FT_Int  end0, end;
    FT_Int  n;

    /* empty glyph? */
    if ( n_points == 0 && n_contours == 0 )
      return FT_Err_Ok;

    /* check point and contour counts */
    if ( n_points <= 0 || n_contours <= 0 )
      goto Bad;

    end0 = end = -1;
    for ( n = 0; n < n_contours; n++ )
    {
      end = outline->contours[n];

      /* note that we don't accept empty contours */
      if ( end <= end0 || end >= n_points )
        goto Bad;

      end0 = end;
    }

    if ( end != n_points - 1 )
      goto Bad;

    /* XXX: check the tags array */
    return FT_Err_Ok;
  }

Bad:
  return FT_Err_Invalid_Argument;
}

static __forceinline void ft_glyphslot_grid_fit_metrics(FT_GlyphSlot slot, FT_Bool vertical)
{
  FT_Glyph_Metrics*  metrics = &slot->metrics;
  FT_Pos             right, bottom;

  if ( vertical )
  {
    metrics->horiBearingX = FT_PIX_FLOOR( metrics->horiBearingX );
    metrics->horiBearingY = FT_PIX_CEIL_LONG( metrics->horiBearingY );

    right  = FT_PIX_CEIL_LONG( ADD_LONG( metrics->vertBearingX,
                                         metrics->width ) );
    bottom = FT_PIX_CEIL_LONG( ADD_LONG( metrics->vertBearingY,
                                         metrics->height ) );

    metrics->vertBearingX = FT_PIX_FLOOR( metrics->vertBearingX );
    metrics->vertBearingY = FT_PIX_FLOOR( metrics->vertBearingY );

    metrics->width  = SUB_LONG( right,
                                metrics->vertBearingX );
    metrics->height = SUB_LONG( bottom,
                                metrics->vertBearingY );
  }
  else
  {
    metrics->vertBearingX = FT_PIX_FLOOR( metrics->vertBearingX );
    metrics->vertBearingY = FT_PIX_FLOOR( metrics->vertBearingY );

    right  = FT_PIX_CEIL_LONG( ADD_LONG( metrics->horiBearingX,
                                         metrics->width ) );
    bottom = FT_PIX_FLOOR( SUB_LONG( metrics->horiBearingY,
                                     metrics->height ) );

    metrics->horiBearingX = FT_PIX_FLOOR( metrics->horiBearingX );
    metrics->horiBearingY = FT_PIX_CEIL_LONG( metrics->horiBearingY );

    metrics->width  = SUB_LONG( right,
                                metrics->horiBearingX );
    metrics->height = SUB_LONG( metrics->horiBearingY,
                                bottom );
  }

  metrics->horiAdvance = FT_PIX_ROUND_LONG( metrics->horiAdvance );
  metrics->vertAdvance = FT_PIX_ROUND_LONG( metrics->vertAdvance );
}

static __forceinline FT_Long FT_MulDiv(FT_Long a_, FT_Long b_, FT_Long c_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, c, d;
  FT_Long    d_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;
  c = (FT_UInt64)c_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );
  FT_MOVE_SIGN( c_, c, s );

  d = c > 0 ? ( a * b + ( c >> 1 ) ) / c
            : 0x7FFFFFFFUL;

  d_ = (FT_Long)d;

  return s < 0 ? NEG_LONG( d_ ) : d_;
}

static __forceinline FT_Renderer FT_Lookup_Renderer(FT_Library library, FT_Glyph_Format format, FT_ListNode* node)
{
  FT_ListNode  cur;
  FT_Renderer  result = NULL;

  if ( !library )
    goto Exit;

  cur = library->renderers.head;

  if ( node )
  {
    if ( *node )
      cur = (*node)->next;
    *node = NULL;
  }

  while ( cur )
  {
    FT_Renderer  renderer = FT_RENDERER( cur->data );

    if ( renderer->glyph_format == format )
    {
      if ( node )
        *node = cur;

      result = renderer;
      break;
    }
    cur = cur->next;
  }

Exit:
  return result;
}

static __forceinline FT_Renderer ft_lookup_glyph_renderer(FT_GlyphSlot slot)
{
  FT_Face      face    = slot->face;
  FT_Library   library = FT_FACE_LIBRARY( face );
  FT_Renderer  result  = library->cur_renderer;

  if ( !result || result->glyph_format != slot->format )
    result = FT_Lookup_Renderer( library, slot->format, 0 );

  return result;
}

static __forceinline void FT_Outline_Transform(const FT_Outline* outline, const FT_Matrix* matrix)
{
  FT_Vector*  vec;
  FT_Vector*  limit;

  if ( !outline || !matrix )
    return;

  vec   = outline->points;
  limit = vec + outline->n_points;

  for ( ; vec < limit; vec++ )
    sub_0000000140966770( vec, matrix );
}

static __forceinline void FT_Outline_Translate(const FT_Outline* outline, FT_Pos xOffset, FT_Pos yOffset)
{
  FT_UShort   n;
  FT_Vector*  vec;

  if ( !outline )
    return;

  vec = outline->points;

  for ( n = 0; n < outline->n_points; n++ )
  {
    vec->x = ADD_LONG( vec->x, xOffset );
    vec->y = ADD_LONG( vec->y, yOffset );
    vec++;
  }
}

static __forceinline FT_Error FT_Render_Glyph_Internal(FT_Library library, FT_GlyphSlot slot, FT_Render_Mode render_mode)
{
  FT_Error     error = FT_Err_Ok;
  FT_Renderer  renderer;

  /* if it is already a bitmap, no need to do anything */
  switch ( slot->format )
  {
  case FT_GLYPH_FORMAT_BITMAP:   /* already a bitmap, don't do anything */
    break;

  default:
    {
      FT_ListNode  node = NULL;

      /* small shortcut for the very common case */
      if ( slot->format == FT_GLYPH_FORMAT_OUTLINE )
      {
        renderer = library->cur_renderer;
        node     = library->renderers.head;
      }
      else
        renderer = FT_Lookup_Renderer( library, slot->format, &node );

      error = FT_Err_Unimplemented_Feature;
      while ( renderer )
      {
        error = renderer->render( renderer, slot, render_mode, NULL );
        if ( !error                                   ||
             FT_ERR_NEQ( error, Cannot_Render_Glyph ) )
          break;

        /* FT_Err_Cannot_Render_Glyph is returned if the render mode   */
        /* is unsupported by the current renderer for this glyph image */
        /* format.                                                     */

        /* now, look for another renderer that supports the same */
        /* format.                                               */
        renderer = FT_Lookup_Renderer( library, slot->format, &node );
      }
    }
  }

  return error;
}

static __forceinline FT_Error FT_Render_Glyph(FT_GlyphSlot slot, FT_Render_Mode render_mode)
{
  FT_Library  library;

  if ( !slot || !slot->face )
    return FT_Err_Invalid_Argument;

  library = FT_FACE_LIBRARY( slot->face );

  return FT_Render_Glyph_Internal( library, slot, render_mode );
}

// 0x0000000140963D80
FT_Error sub_0000000140963D80(FT_Face face, FT_UInt glyph_index, FT_Int32 load_flags)
{
  FT_Error      error;
  FT_Driver     driver;
  FT_GlyphSlot  slot;
  FT_Library    library;
  FT_Bool       autohint = FALSE;
  FT_Module     hinter;
  TT_Face       ttface = (TT_Face)face;

  if ( !face || !face->size || !face->glyph )
    return FT_Err_Invalid_Face_Handle;

  /* The validity test for `glyph_index' is performed by the */
  /* font drivers.                                           */

  slot = face->glyph;
  ft_glyphslot_clear( slot );

  driver  = face->driver;
  library = driver->root.library;
  hinter  = library->auto_hinter;

  /* resolve load flags dependencies */

  if ( load_flags & FT_LOAD_NO_RECURSE )
    load_flags |= FT_LOAD_NO_SCALE         |
                  FT_LOAD_IGNORE_TRANSFORM;

  if ( load_flags & FT_LOAD_NO_SCALE )
  {
    load_flags |= FT_LOAD_NO_HINTING |
                  FT_LOAD_NO_BITMAP;

    load_flags &= ~FT_LOAD_RENDER;
  }

  if ( load_flags & FT_LOAD_BITMAP_METRICS_ONLY )
    load_flags &= ~FT_LOAD_RENDER;

  /*
   * Determine whether we need to auto-hint or not.
   * The general rules are:
   *
   * - Do only auto-hinting if we have
   *
   *   - a hinter module,
   *   - a scalable font format dealing with outlines,
   *   - not a tricky font, and
   *   - no transforms except simple slants and/or rotations by
   *     integer multiples of 90 degrees.
   *
   * - Then, auto-hint if FT_LOAD_FORCE_AUTOHINT is set or if we don't
   *   have a native font hinter.
   *
   * - Otherwise, auto-hint for LIGHT hinting mode or if there isn't
   *   any hinting bytecode in the TrueType/OpenType font.
   *
   * - Exception: The font is `tricky' and requires the native hinter to
   *   load properly.
   */

  if ( hinter                                           &&
       !( load_flags & FT_LOAD_NO_HINTING )             &&
       !( load_flags & FT_LOAD_NO_AUTOHINT )            &&
       FT_DRIVER_IS_SCALABLE( driver )                  &&
       FT_DRIVER_USES_OUTLINES( driver )                &&
       !FT_IS_TRICKY( face )                            &&
       ( ( load_flags & FT_LOAD_IGNORE_TRANSFORM )    ||
         ( face->internal->transform_matrix.yx == 0 &&
           face->internal->transform_matrix.xx != 0 ) ||
         ( face->internal->transform_matrix.xx == 0 &&
           face->internal->transform_matrix.yx != 0 ) ) )
  {
    if ( ( load_flags & FT_LOAD_FORCE_AUTOHINT ) ||
         !FT_DRIVER_HAS_HINTER( driver )         )
      autohint = TRUE;
    else
    {
      FT_Render_Mode  mode = FT_LOAD_TARGET_MODE( load_flags );
      FT_Bool         is_light_type1;

      /* only the new Adobe engine (for both CFF and Type 1) is `light'; */
      /* we use `strstr' to catch both `Type 1' and `CID Type 1'         */
      is_light_type1 =
        ft_strstr( FT_Get_Font_Format( face ), "Type 1" ) != NULL   &&
        ((PS_Driver)driver)->hinting_engine == FT_HINTING_ADOBE;

      /* the check for `num_locations' assures that we actually    */
      /* test for instructions in a TTF and not in a CFF-based OTF */
      /*                                                           */
      /* since `maxSizeOfInstructions' might be unreliable, we     */
      /* check the size of the `fpgm' and `prep' tables, too --    */
      /* the assumption is that there don't exist real TTFs where  */
      /* both `fpgm' and `prep' tables are missing                 */
      if ( ( mode == FT_RENDER_MODE_LIGHT           &&
             ( !FT_DRIVER_HINTS_LIGHTLY( driver ) &&
               !is_light_type1                    ) )         ||
           ( FT_IS_SFNT( face )                             &&
             ttface->num_locations                          &&
             ttface->max_profile.maxSizeOfInstructions == 0 &&
             ttface->font_program_size == 0                 &&
             ttface->cvt_program_size == 0                  ) )
        autohint = TRUE;
    }
  }

  if ( autohint )
  {
    FT_AutoHinter_Interface  hinting;

    /* try to load embedded bitmaps first if available            */
    /*                                                            */
    /* XXX: This is really a temporary hack that should disappear */
    /*      promptly with FreeType 2.1!                           */
    /*                                                            */
    if ( FT_HAS_FIXED_SIZES( face )              &&
         ( load_flags & FT_LOAD_NO_BITMAP ) == 0 )
    {
      error = driver->clazz->load_glyph( slot, face->size,
                                         glyph_index,
                                         load_flags | FT_LOAD_SBITS_ONLY );

      if ( !error && slot->format == FT_GLYPH_FORMAT_BITMAP )
        goto Load_Ok;
    }

    {
      FT_Face_Internal  internal        = face->internal;
      FT_Int            transform_flags = internal->transform_flags;

      /* since the auto-hinter calls sub_0000000140963D80 by itself, */
      /* make sure that glyphs aren't transformed             */
      internal->transform_flags = 0;

      /* load auto-hinted outline */
      hinting = (FT_AutoHinter_Interface)hinter->clazz->module_interface;

      error   = hinting->load_glyph( (FT_AutoHinter)hinter,
                                     slot, face->size,
                                     glyph_index, load_flags );

      internal->transform_flags = transform_flags;
    }
  }
  else
  {
    error = driver->clazz->load_glyph( slot,
                                       face->size,
                                       glyph_index,
                                       load_flags );
    if ( error )
      goto Exit;

    if ( slot->format == FT_GLYPH_FORMAT_OUTLINE )
    {
      /* check that the loaded outline is correct */
      error = FT_Outline_Check( &slot->outline );
      if ( error )
        goto Exit;

      if ( !( load_flags & FT_LOAD_NO_HINTING ) )
        ft_glyphslot_grid_fit_metrics( slot,
            FT_BOOL( load_flags & FT_LOAD_VERTICAL_LAYOUT ) );
    }
  }

Load_Ok:
  /* compute the advance */
  if ( load_flags & FT_LOAD_VERTICAL_LAYOUT )
  {
    slot->advance.x = 0;
    slot->advance.y = slot->metrics.vertAdvance;
  }
  else
  {
    slot->advance.x = slot->metrics.horiAdvance;
    slot->advance.y = 0;
  }

  /* compute the linear advance in 16.16 pixels */
  if ( ( load_flags & FT_LOAD_LINEAR_DESIGN ) == 0 &&
       FT_IS_SCALABLE( face )                      )
  {
    FT_Size_Metrics*  metrics = &face->size->metrics;

    /* it's tricky! */
    /* non-original: the scale in a local; it settles which factor the compiler takes first */
    const FT_Fixed  x_scale = metrics->x_scale;
    slot->linearHoriAdvance = FT_MulDiv( slot->linearHoriAdvance,
                                         x_scale, 64 );

    slot->linearVertAdvance = FT_MulDiv( slot->linearVertAdvance,
                                         metrics->y_scale, 64 );
  }

  if ( ( load_flags & FT_LOAD_IGNORE_TRANSFORM ) == 0 )
  {
    FT_Face_Internal  internal = face->internal;

    /* now, transform the glyph image if needed */
    if ( internal->transform_flags )
    {
      /* get renderer */
      FT_Renderer  renderer = ft_lookup_glyph_renderer( slot );

      if ( renderer )
        error = renderer->clazz->transform_glyph(
                                   renderer, slot,
                                   &internal->transform_matrix,
                                   &internal->transform_delta );
      else if ( slot->format == FT_GLYPH_FORMAT_OUTLINE )
      {
        /* apply `standard' transformation if no renderer is available */
        if ( internal->transform_flags & 1 )
          FT_Outline_Transform( &slot->outline,
                                &internal->transform_matrix );

        if ( internal->transform_flags & 2 )
          FT_Outline_Translate( &slot->outline,
                                internal->transform_delta.x,
                                internal->transform_delta.y );
      }

      /* transform advance */
      sub_0000000140966770( &slot->advance, &internal->transform_matrix );
    }
  }

  /* do we need to render the image or preset the bitmap now? */
  if ( !error                                    &&
       ( load_flags & FT_LOAD_NO_SCALE ) == 0    &&
       slot->format != FT_GLYPH_FORMAT_BITMAP    &&
       slot->format != FT_GLYPH_FORMAT_COMPOSITE )
  {
    FT_Render_Mode  mode = FT_LOAD_TARGET_MODE( load_flags );

    if ( mode == FT_RENDER_MODE_NORMAL   &&
         load_flags & FT_LOAD_MONOCHROME )
      mode = FT_RENDER_MODE_MONO;

    if ( load_flags & FT_LOAD_RENDER )
      error = FT_Render_Glyph( slot, mode );
    else
      sub_0000000140963910( slot, mode, NULL );
  }

  FT_TRACE5(( "sub_0000000140963D80: index %d, flags %x\n",
              glyph_index, load_flags               ));
  FT_TRACE5(( "  x advance: %f\n", slot->advance.x / 64.0 ));
  FT_TRACE5(( "  y advance: %f\n", slot->advance.y / 64.0 ));
  FT_TRACE5(( "  linear x advance: %f\n",
              slot->linearHoriAdvance / 65536.0 ));
  FT_TRACE5(( "  linear y advance: %f\n",
              slot->linearVertAdvance / 65536.0 ));
  FT_TRACE5(( "  bitmap %dx%d, mode %d\n",
              slot->bitmap.width, slot->bitmap.rows,
              slot->bitmap.pixel_mode               ));

Exit:
  return error;
}
