// TT_Hint_Glyph from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define FT_ARRAY_COPY( dest, source, count )                     \
          FT_MEM_COPY( dest,                                     \
                       source,                                   \
                       (FT_Offset)(count) * sizeof ( *(dest) ) )
#define FT_TYPEOF( type )
#define FT_PIX_FLOOR( x )     ( (x) & ~FT_TYPEOF( x )63 )
#define FT_PIX_ROUND( x )     FT_PIX_FLOOR( (x) + 32 )
#define FT_CURVE_TAG_HAS_SCANMODE  4
#define TT_INTERPRETER_VERSION_40  40

typedef unsigned __int64 size_t;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  unsigned char  unk0x000[0x2];  /* 0x000 */
  short n_points;                /* 0x002 */
  unsigned char  unk0x004[0xC];  /* 0x004 */
  char* tags;                    /* 0x010 */
  unsigned char  unk0x018[0x10]; /* 0x018 */
} FT_Outline;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef signed short FT_F2Dot14;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef size_t FT_Offset;
typedef struct FT_UnitVector_
{
  FT_F2Dot14 x; /* 0x000 */
  FT_F2Dot14 y; /* 0x002 */
} FT_UnitVector;
typedef struct FT_Glyph_Metrics_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} FT_Glyph_Metrics;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x78]; /* 0x000 */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x8];  /* 0x088 */
  FT_Driver driver;              /* 0x090 */
  unsigned char  unk0x098[0x40]; /* 0x098 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Fixed x_scale;              /* 0x004 */
  FT_Fixed y_scale;              /* 0x008 */
  unsigned char  unk0x00C[0x10]; /* 0x00C */
} FT_Size_Metrics;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_Size_Metrics metrics;       /* 0x018 */
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x20]; /* 0x010 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  unsigned char  unk0x050[0x48]; /* 0x050 */
  FT_Outline outline;            /* 0x098 */
  unsigned char  unk0x0C0[0x18]; /* 0x0C0 */
  long control_len;              /* 0x0D8 */
  unsigned char  unk0x0DC[0x1C]; /* 0x0DC */
} FT_GlyphSlotRec;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;            /* 0x000 */
  unsigned char  unk0x028[0x20]; /* 0x028 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  FT_GlyphLoadRec base;          /* 0x018 */
  FT_GlyphLoadRec current;       /* 0x060 */
  unsigned char  unk0x0A8[0x8];  /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct FT_DriverRec_  FT_DriverRec;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Interpreter)( void* exec_context );
typedef struct TT_LoaderRec_* TT_Loader;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x3A0]; /* 0x000 */
  TT_Interpreter interpreter;     /* 0x3A0 */
  unsigned char  unk0x3A8[0xE8];  /* 0x3A8 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  unsigned char  unk0x000[0xC];  /* 0x000 */
  FT_UShort n_points;            /* 0x00C */
  unsigned char  unk0x00E[0x2];  /* 0x00E */
  FT_Vector* org;                /* 0x010 */
  FT_Vector* cur;                /* 0x018 */
  FT_Vector* orus;               /* 0x020 */
  FT_Byte* tags;                 /* 0x028 */
  unsigned char  unk0x030[0x10]; /* 0x030 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_LoaderRec_
{
  TT_Face face;                  /* 0x000 */
  TT_Size size;                  /* 0x008 */
  FT_GlyphSlot glyph;            /* 0x010 */
  FT_GlyphLoader gloader;        /* 0x018 */
  unsigned char  unk0x020[0x38]; /* 0x020 */
  FT_Vector pp1;                 /* 0x058 */
  FT_Vector pp2;                 /* 0x060 */
  TT_GlyphZoneRec base;          /* 0x068 */
  TT_GlyphZoneRec zone;          /* 0x0A8 */
  TT_ExecContext exec;           /* 0x0E8 */
  unsigned char  unk0x0F0[0x20]; /* 0x0F0 */
  FT_Vector pp3;                 /* 0x110 */
  FT_Vector pp4;                 /* 0x118 */
  unsigned char  unk0x120[0x20]; /* 0x120 */
} TT_LoaderRec;
typedef struct TT_DriverRec_* TT_Driver;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x6];  /* 0x000 */
  FT_UnitVector dualVector;      /* 0x006 */
  FT_UnitVector projVector;      /* 0x00A */
  FT_UnitVector freeVector;      /* 0x00E */
  unsigned char  unk0x012[0x2];  /* 0x012 */
  FT_Long loop;                  /* 0x014 */
  unsigned char  unk0x018[0x4];  /* 0x018 */
  FT_Int round_state;            /* 0x01C */
  unsigned char  unk0x020[0x18]; /* 0x020 */
  FT_Int scan_type;              /* 0x038 */
  FT_UShort gep0;                /* 0x03C */
  FT_UShort gep1;                /* 0x03E */
  FT_UShort gep2;                /* 0x040 */
  unsigned char  unk0x042[0x2];  /* 0x042 */
} TT_GraphicsState;
typedef struct TT_CodeRange_
{
  FT_Byte* base;                /* 0x000 */
  FT_Long size;                 /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
} TT_CodeRange;
typedef TT_CodeRange TT_CodeRangeTable[3];
typedef struct TT_SizeRec_
{
  unsigned char  unk0x000[0x40];    /* 0x000 */
  FT_Size_Metrics* metrics;         /* 0x040 */
  unsigned char  unk0x048[0x78];    /* 0x048 */
  TT_CodeRangeTable codeRangeTable; /* 0x0C0 */
  TT_GraphicsState GS;              /* 0x0F0 */
  unsigned char  unk0x134[0x6C];    /* 0x134 */
} TT_SizeRec;
typedef struct TT_DriverRec_
{
  unsigned char  unk0x000[0x38]; /* 0x000 */
  TT_GlyphZoneRec zone;          /* 0x038 */
  FT_UInt interpreter_version;   /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
} TT_DriverRec;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                                 /* 0x000 */
  TT_Size size;                                 /* 0x008 */
  unsigned char  unk0x010[0xC];                 /* 0x010 */
  FT_Long top;                                  /* 0x01C */
  unsigned char  unk0x020[0x18];                /* 0x020 */
  TT_GlyphZoneRec zp0, zp1, zp2, pts, twilight; /* 0x038 */
  unsigned char  unk0x178[0x4];                 /* 0x178 */
  FT_Size_Metrics metrics;                      /* 0x17C */
  unsigned char  unk0x198[0x28];                /* 0x198 */
  TT_GraphicsState GS;                          /* 0x1C0 */
  FT_Int curRange;                              /* 0x204 */
  FT_Byte* code;                                /* 0x208 */
  FT_Long IP;                                   /* 0x210 */
  FT_Long codeSize;                             /* 0x214 */
  unsigned char  unk0x218[0x20];                /* 0x218 */
  FT_Byte* glyphIns;                            /* 0x238 */
  unsigned char  unk0x240[0x28];                /* 0x240 */
  FT_Int callTop, callSize;                     /* 0x268 */
  unsigned char  unk0x270[0x10];                /* 0x270 */
  TT_CodeRangeTable codeRangeTable;             /* 0x280 */
  unsigned char  unk0x2B0[0x64];                /* 0x2B0 */
  FT_Bool is_composite;                         /* 0x314 */
  FT_Bool pedantic_hinting;                     /* 0x315 */
  unsigned char  unk0x316[0x5D];                /* 0x316 */
  FT_Bool backward_compatibility;               /* 0x373 */
  unsigned char  unk0x374[0x14];                /* 0x374 */
} TT_ExecContextRec;

enum
{
  FT_Err_Ok = 0,
  tt_coderange_glyph = 3
};

static void TT_Set_CodeRange(TT_ExecContext exec, FT_Int range, void* base, FT_Long length)
{

  exec->codeRangeTable[range - 1].base = (FT_Byte*)base;
  exec->codeRangeTable[range - 1].size = length;
}

static void TT_Goto_CodeRange(TT_ExecContext exec, FT_Int range, FT_Long IP)
{
  TT_CodeRange*  coderange;

  coderange = &exec->codeRangeTable[range - 1];

  /* NOTE: Because the last instruction of a program may be a CALL */
  /*       which will return to the first byte *after* the code    */
  /*       range, we test for IP <= Size instead of IP < Size.     */
  /*                                                               */

  exec->code     = coderange->base;
  exec->codeSize = coderange->size;
  exec->IP       = IP;
  exec->curRange = range;
}

static FT_Error TT_Run_Context(TT_ExecContext exec)
{
  TT_Goto_CodeRange( exec, tt_coderange_glyph, 0 );

  exec->zp0 = exec->pts;
  exec->zp1 = exec->pts;
  exec->zp2 = exec->pts;

  exec->GS.gep0 = 1;
  exec->GS.gep1 = 1;
  exec->GS.gep2 = 1;

  exec->GS.projVector.x = 0x4000;
  exec->GS.projVector.y = 0x0000;

  exec->GS.freeVector = exec->GS.projVector;
  exec->GS.dualVector = exec->GS.projVector;

  exec->GS.round_state = 1;
  exec->GS.loop        = 1;

  /* some glyphs leave something on the stack. so we clean it */
  /* before a new execution.                                  */
  exec->top     = 0;
  exec->callTop = 0;

  return exec->face->interpreter( exec );
}

// 0x0000000140A04C70
FT_Error sub_0000000140A04C70(TT_Loader loader, FT_Bool is_composite)
{
  TT_Face    face   = loader->face;
  TT_Driver  driver = (TT_Driver)FT_FACE_DRIVER( face );

  TT_GlyphZone  zone = &loader->zone;

  FT_Long       n_ins;

  if ( loader->glyph->control_len > 0xFFFFL )
  {
  }
  n_ins = loader->glyph->control_len;

  /* save original point position in org */
  if ( n_ins > 0 )
    FT_ARRAY_COPY( zone->org, zone->cur, zone->n_points );

  /* Reset graphics state. */
  loader->exec->GS = loader->size->GS;

  /* XXX: UNDOCUMENTED! Hinting instructions of a composite glyph */
  /*      completely refer to the (already) hinted subglyphs.     */
  if ( is_composite )
  {
    loader->exec->metrics.x_scale = 1 << 16;
    loader->exec->metrics.y_scale = 1 << 16;

    FT_ARRAY_COPY( zone->orus, zone->cur, zone->n_points );
  }
  else
  {
    loader->exec->metrics.x_scale = loader->size->metrics->x_scale;
    loader->exec->metrics.y_scale = loader->size->metrics->y_scale;
  }

  /* round phantom points */
  zone->cur[zone->n_points - 4].x =
    FT_PIX_ROUND( zone->cur[zone->n_points - 4].x );
  zone->cur[zone->n_points - 3].x =
    FT_PIX_ROUND( zone->cur[zone->n_points - 3].x );
  zone->cur[zone->n_points - 2].y =
    FT_PIX_ROUND( zone->cur[zone->n_points - 2].y );
  zone->cur[zone->n_points - 1].y =
    FT_PIX_ROUND( zone->cur[zone->n_points - 1].y );

  if ( n_ins > 0 )
  {
    FT_Error  error;

    FT_GlyphLoader  gloader         = loader->gloader;
    FT_Outline      current_outline = gloader->current.outline;

    TT_Set_CodeRange( loader->exec, tt_coderange_glyph,
                      loader->exec->glyphIns, n_ins );

    loader->exec->is_composite = is_composite;
    loader->exec->pts          = *zone;

    error = TT_Run_Context( loader->exec );
    if ( error && loader->exec->pedantic_hinting )
      return error;

    /* store drop-out mode in bits 5-7; set bit 2 also as a marker */
    current_outline.tags[0] |=
      ( loader->exec->GS.scan_type << 5 ) | FT_CURVE_TAG_HAS_SCANMODE;
  }

  /* Save possibly modified glyph phantom points unless in v40 backward  */
  /* compatibility mode, where no movement on the x axis means no reason */
  /* to change bearings or advance widths.                               */
  if ( !( driver->interpreter_version == TT_INTERPRETER_VERSION_40 &&
          loader->exec->backward_compatibility ) )
  {
    loader->pp1 = zone->cur[zone->n_points - 4];
    loader->pp2 = zone->cur[zone->n_points - 3];
    loader->pp3 = zone->cur[zone->n_points - 2];
    loader->pp4 = zone->cur[zone->n_points - 1];
  }

  return FT_Err_Ok;
}
