// tt_loader_init from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/truetype/ttobjs.c,
// src/base/ftgloadr.c, include/freetype/internal/ftcalc.h),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

#define FALSE  0
#define TRUE  1
#define NULL  0
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_ZERO( p )  memset( p, 0, sizeof ( *(p) ) )
#define FT_LOAD_NO_HINTING  ( 1L << 1 )
#define FT_LOAD_PEDANTIC  ( 1L << 7 )
#define FT_LOAD_TARGET_( x )  ( (FT_Int32)( (x) & 15 ) << 16 )
#define FT_LOAD_TARGET_LCD  FT_LOAD_TARGET_( FT_RENDER_MODE_LCD )
#define FT_LOAD_TARGET_LCD_V  FT_LOAD_TARGET_( FT_RENDER_MODE_LCD_V )
#define FT_LOAD_TARGET_MODE( x )  ( (FT_Render_Mode)( ( (x) >> 16 ) & 15 ) )
#define IS_HINTED( flags )  ( ( flags & FT_LOAD_NO_HINTING ) == 0 )

typedef signed __int64 FT_Int64;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef signed int FT_Int32;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed long FT_Fixed;
typedef signed long FT_Pos;
typedef signed long FT_F26Dot6;
typedef signed short FT_F2Dot14;
typedef int FT_Error;
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef enum FT_Render_Mode_
{
  FT_RENDER_MODE_NORMAL = 0,
  FT_RENDER_MODE_LIGHT,
  FT_RENDER_MODE_MONO,
  FT_RENDER_MODE_LCD,
  FT_RENDER_MODE_LCD_V
} FT_Render_Mode;
typedef struct TT_DriverRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_UInt interpreter_version;   /* 0x078 */
} TT_DriverRec, *TT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x90]; /* 0x000 */
  TT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x8];  /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x38]; /* 0x008 */
} FT_SizeRec;
typedef struct FT_Outline_
{
  short n_contours;              /* 0x000 */
  short n_points;                /* 0x002 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Vector* points;             /* 0x008 */
  char* tags;                    /* 0x010 */
  short* contours;               /* 0x018 */
  int flags;                     /* 0x020 */
} FT_Outline;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;            /* 0x000 */
  FT_Vector* extra_points;       /* 0x028 */
  FT_Vector* extra_points2;      /* 0x030 */
  FT_UInt num_subglyphs;         /* 0x038 */
  void* subglyphs;               /* 0x040 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_GlyphLoadRec base;          /* 0x018 */
  FT_GlyphLoadRec current;       /* 0x060 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct FT_Slot_InternalRec_
{
  FT_GlyphLoader loader;         /* 0x000 */
} FT_Slot_InternalRec, *FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0xE0]; /* 0x010 */
  FT_Slot_Internal internal;     /* 0x0F0 */
} FT_GlyphSlotRec, *FT_GlyphSlot, *TT_GlyphSlot;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2C0]; /* 0x0D8 */
  FT_Short* cvt;                  /* 0x398 */
} TT_FaceRec;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct TT_GraphicsState_
{
  FT_UShort rp0;                  /* 0x000 */
  FT_UShort rp1;                  /* 0x002 */
  FT_UShort rp2;                  /* 0x004 */
  FT_UnitVector dualVector;       /* 0x006 */
  FT_UnitVector projVector;       /* 0x00A */
  FT_UnitVector freeVector;       /* 0x00E */
  FT_Long loop;                   /* 0x014 */
  FT_F26Dot6 minimum_distance;    /* 0x018 */
  FT_Int round_state;             /* 0x01C */
  FT_Bool auto_flip;              /* 0x020 */
  FT_F26Dot6 control_value_cutin; /* 0x024 */
  FT_F26Dot6 single_width_cutin;  /* 0x028 */
  FT_F26Dot6 single_width_value;  /* 0x02C */
  FT_UShort delta_base;           /* 0x030 */
  FT_UShort delta_shift;          /* 0x032 */
  FT_Byte instruct_control;       /* 0x034 */
  FT_Bool scan_control;           /* 0x035 */
  FT_Int scan_type;               /* 0x038 */
  FT_UShort gep0;                 /* 0x03C */
  FT_UShort gep1;                 /* 0x03E */
  FT_UShort gep2;                 /* 0x040 */
} TT_GraphicsState;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Fixed scale;                /* 0x010 */
  unsigned char  unk0x014[0x14]; /* 0x014 */
} TT_Size_Metrics;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  FT_Short n_contours;           /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  unsigned char  unk0x020[0x20]; /* 0x020 */
} TT_GlyphZoneRec;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_SizeRec_
{
  FT_SizeRec root;               /* 0x000 */
  unsigned char  unk0x040[0x24]; /* 0x040 */
  TT_Size_Metrics ttmetrics;     /* 0x064 */
  unsigned char  unk0x08C[0x64]; /* 0x08C */
  TT_GraphicsState GS;           /* 0x0F0 */
  FT_ULong cvt_size;             /* 0x134 */
  FT_Long* cvt;                  /* 0x138 */
  FT_UShort storage_size;        /* 0x140 */
  unsigned char  unk0x142[0x6];  /* 0x142 */
  FT_Long* storage;              /* 0x148 */
  TT_GlyphZoneRec twilight;      /* 0x150 */
  TT_ExecContext context;        /* 0x190 */
  FT_Error bytecode_ready;       /* 0x198 */
  FT_Error cvt_ready;            /* 0x19C */
} TT_SizeRec;
typedef struct TT_ExecContextRec_
{
  unsigned char  unk0x000[0x1C0]; /* 0x000 */
  TT_GraphicsState GS;            /* 0x1C0 */
  unsigned char  unk0x204[0x34];  /* 0x204 */
  FT_Byte* glyphIns;              /* 0x238 */
  unsigned char  unk0x240[0xD5];  /* 0x240 */
  FT_Bool pedantic_hinting;       /* 0x315 */
  unsigned char  unk0x316[0x5A];  /* 0x316 */
  FT_Bool grayscale;              /* 0x370 */
  FT_Bool subpixel_hinting_lean;  /* 0x371 */
  FT_Bool vertical_lcd_lean;      /* 0x372 */
  unsigned char  unk0x373[0x3];   /* 0x373 */
  FT_Bool grayscale_cleartype;    /* 0x376 */
  unsigned char  unk0x377[0x11];  /* 0x377 */
} TT_ExecContextRec;
typedef struct FT_ListRec_
{
  void* head;                     /* 0x000 */
  void* tail;                     /* 0x008 */
} FT_ListRec;
typedef struct TT_LoaderRec_
{
  TT_Face face;                   /* 0x000 */
  TT_Size size;                   /* 0x008 */
  FT_GlyphSlot glyph;             /* 0x010 */
  FT_GlyphLoader gloader;         /* 0x018 */
  FT_ULong load_flags;            /* 0x020 */
  FT_UInt glyph_index;            /* 0x024 */
  FT_Stream stream;               /* 0x028 */
  unsigned char  unk0x030[0xB8];  /* 0x030 */
  TT_ExecContext exec;            /* 0x0E8 */
  FT_Byte* instructions;          /* 0x0F0 */
  unsigned char  unk0x0F8[0x38];  /* 0x0F8 */
  FT_ListRec composites;          /* 0x130 */
} TT_LoaderRec, *TT_Loader;

enum
{
  FT_Err_Ok = 0,
  FT_Err_Could_Not_Find_Context = 0x99,
  TT_INTERPRETER_VERSION_40 = 40
};

const TT_GraphicsState  tt_default_graphics_state =
{
  0, 0, 0,  { 0x4000, 0 },  { 0x4000, 0 },  { 0x4000, 0 },

  1, 64, 1,
  TRUE, 68, 0, 0, 9, 3,
  0, FALSE, 0, 1, 1, 1
};   // 0x000000014158E2C0

// TT_Load_Context
FT_Error sub_000000014099A380(TT_ExecContext exec, TT_Face face, TT_Size size);   // 0x000000014099A380
// tt_size_run_prep
FT_Error sub_00000001409A0890(TT_Size size, FT_Bool pedantic);   // 0x00000001409A0890
// tt_size_run_fpgm
FT_Error sub_00000001409A0B50(TT_Size size, FT_Bool pedantic);   // 0x00000001409A0B50

static FT_Long FT_MulFix(FT_Long a, FT_Long b)
{
  FT_Int64  ab = (FT_Int64)a * (FT_Int64)b;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );
}

static void FT_GlyphLoader_Rewind(FT_GlyphLoader loader)
{
  FT_GlyphLoad  base    = &loader->base;
  FT_GlyphLoad  current = &loader->current;

  base->outline.n_points   = 0;
  base->outline.n_contours = 0;
  base->num_subglyphs      = 0;

  *current = *base;
}

static FT_Error tt_size_ready_bytecode(TT_Size size, FT_Bool pedantic)
{
  FT_Error  error = FT_Err_Ok;

  if ( size->bytecode_ready < 0 )
    error = sub_00000001409A0B50( size, pedantic );
  else
    error = size->bytecode_ready;

  if ( error )
    goto Exit;

  /* rescale CVT when needed */
  if ( size->cvt_ready < 0 )
  {
    FT_UInt  i;
    TT_Face  face = (TT_Face)size->root.face;

    /* Scale the cvt values to the new ppem.            */
    /* By default, we use the y ppem value to scale the CVT. */
    for ( i = 0; i < size->cvt_size; i++ )
      size->cvt[i] = FT_MulFix( face->cvt[i], size->ttmetrics.scale );

    /* all twilight points are originally zero */
    for ( i = 0; i < (FT_UInt)size->twilight.n_points; i++ )
    {
      size->twilight.org[i].x = 0;
      size->twilight.org[i].y = 0;
      size->twilight.cur[i].x = 0;
      size->twilight.cur[i].y = 0;
    }

    /* clear storage area */
    for ( i = 0; i < (FT_UInt)size->storage_size; i++ )
      size->storage[i] = 0;

    size->GS = tt_default_graphics_state;

    error = sub_00000001409A0890( size, pedantic );
  }
  else
    error = size->cvt_ready;

Exit:
  return error;
}

// 0x0000000140993B10
FT_Error sub_0000000140993B10(TT_Loader loader, TT_Size size, TT_GlyphSlot glyph, FT_Int32 load_flags, FT_Bool glyf_table_only)
{
  TT_Face    face;
  FT_Stream  stream;
  FT_Bool    pedantic = FT_BOOL( load_flags & FT_LOAD_PEDANTIC );
  TT_Driver  driver = ( (TT_Face)glyph->face )->root.driver;

  face   = (TT_Face)glyph->face;
  stream = face->root.stream;

  FT_ZERO( loader );

  /* load execution context */
  if ( IS_HINTED( load_flags ) && !glyf_table_only )
  {
    FT_Error        error;
    TT_ExecContext  exec;
    FT_Bool         grayscale = TRUE;
    FT_Bool         subpixel_hinting_lean;
    FT_Bool         grayscale_cleartype;
    FT_Bool         reexecute = FALSE;

    if ( size->bytecode_ready < 0 || size->cvt_ready < 0 )
    {
      error = tt_size_ready_bytecode( size, pedantic );
      if ( error )
        return error;
    }
    else if ( size->bytecode_ready )
      return size->bytecode_ready;
    else if ( size->cvt_ready )
      return size->cvt_ready;

    /* query new execution context */
    exec = size->context;
    if ( !exec )
      return FT_Err_Could_Not_Find_Context;

    if ( driver->interpreter_version == TT_INTERPRETER_VERSION_40 )
    {
      subpixel_hinting_lean =
        FT_BOOL( FT_LOAD_TARGET_MODE( load_flags ) !=
                 FT_RENDER_MODE_MONO               );
      grayscale_cleartype =
        FT_BOOL( subpixel_hinting_lean         &&
                 !( ( load_flags         &
                      FT_LOAD_TARGET_LCD   ) ||
                    ( load_flags           &
                      FT_LOAD_TARGET_LCD_V ) ) );
      exec->vertical_lcd_lean =
        FT_BOOL( subpixel_hinting_lean    &&
                 ( load_flags           &
                   FT_LOAD_TARGET_LCD_V ) );
    }
    else
    {
      subpixel_hinting_lean   = FALSE;
      grayscale_cleartype     = FALSE;
      exec->vertical_lcd_lean = FALSE;
    }

    if ( driver->interpreter_version == TT_INTERPRETER_VERSION_40 )
      grayscale = FT_BOOL( !subpixel_hinting_lean             &&
                           FT_LOAD_TARGET_MODE( load_flags ) !=
                             FT_RENDER_MODE_MONO               );
    else
      grayscale = FT_BOOL( FT_LOAD_TARGET_MODE( load_flags ) !=
                             FT_RENDER_MODE_MONO             );

    error = sub_000000014099A380( exec, face, size );
    if ( error )
      return error;

    if ( driver->interpreter_version == TT_INTERPRETER_VERSION_40 )
    {
      /* a change from mono to subpixel rendering (and vice versa) */
      /* requires a re-execution of the CVT program                */
      if ( subpixel_hinting_lean != exec->subpixel_hinting_lean )
      {
        exec->subpixel_hinting_lean = subpixel_hinting_lean;
        reexecute                   = TRUE;
      }

      /* a change from colored to grayscale subpixel rendering (and */
      /* vice versa) requires a re-execution of the CVT program     */
      if ( grayscale_cleartype != exec->grayscale_cleartype )
      {
        exec->grayscale_cleartype = grayscale_cleartype;
        reexecute                 = TRUE;
      }
    }

    /* a change from mono to grayscale rendering (and vice versa) */
    /* requires a re-execution of the CVT program                 */
    if ( grayscale != exec->grayscale )
    {
      exec->grayscale = grayscale;
      reexecute       = TRUE;
    }

    if ( reexecute )
    {
      FT_UInt  i;

      for ( i = 0; i < size->cvt_size; i++ )
        size->cvt[i] = FT_MulFix( face->cvt[i], size->ttmetrics.scale );
      error = sub_00000001409A0890( size, pedantic );
      if ( error )
        return error;
    }

    /* check whether the cvt program has disabled hinting */
    if ( exec->GS.instruct_control & 1 )
      load_flags |= FT_LOAD_NO_HINTING;

    /* load default graphics state -- if needed */
    if ( exec->GS.instruct_control & 2 )
      exec->GS = tt_default_graphics_state;

    exec->pedantic_hinting = FT_BOOL( load_flags & FT_LOAD_PEDANTIC );
    loader->exec = exec;
    loader->instructions = exec->glyphIns;
  }

  /* get face's glyph loader */
  if ( !glyf_table_only )
  {
    FT_GlyphLoader  gloader = glyph->internal->loader;

    FT_GlyphLoader_Rewind( gloader );
    loader->gloader = gloader;
  }

  loader->load_flags = (FT_ULong)load_flags;

  loader->face   = face;
  loader->size   = size;
  loader->glyph  = (FT_GlyphSlot)glyph;
  loader->stream = stream;

  loader->composites.head = NULL;
  loader->composites.tail = NULL;

  return FT_Err_Ok;
}
