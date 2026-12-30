// TT_Load_Glyph from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/base/ftcalc.c, src/base/ftutil.c, src/base/ftoutln.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
#define FT_IS_VARIATION( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_VARIATION )
#define IS_DEFAULT_INSTANCE  ( !( FT_IS_NAMED_INSTANCE( glyph->face ) ||  \
                                  FT_IS_VARIATION( glyph->face )      ) )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define FT_LOAD_NO_BITMAP                    ( 1L << 3 )
#define FT_LOAD_VERTICAL_LAYOUT              ( 1L << 4 )
#define FT_ERR_EQ( x, e )                                        \
          ( FT_ERROR_BASE( x ) == FT_ERROR_BASE( FT_Err_##e ) )
#define FT_ERROR_BASE( x )    ( (x) & 0xFF )
#define FT_FACE_FLAG_SCALABLE          ( 1L <<  0 )
#define FT_IS_SCALABLE( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_SCALABLE )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )
#define FT_ABS( a )     ( (a) < 0 ? -(a) : (a) )
#define TRUE   1
#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_LOAD_SBITS_ONLY                   ( 1L << 14 )
#define FALSE  0
#define FT_OUTLINE_SINGLE_PASS      0x200
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define IS_HINTED( flags )  ( ( flags & FT_LOAD_NO_HINTING ) == 0 )
#define FT_OUTLINE_INCLUDE_STUBS    0x20
#define FT_OUTLINE_SMART_DROPOUTS   0x10
#define FT_OUTLINE_IGNORE_DROPOUTS  0x8
#define FT_OUTLINE_HIGH_PRECISION   0x100

enum
{
  FT_PIXEL_MODE_MONO = 1,
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Size_Handle = 0x24,
  FT_Err_Missing_Bitmap = 0x9d
};

typedef signed int FT_Int32;
typedef __int64 FT_Int64;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef struct FT_StreamRec_* FT_Stream;
typedef struct FT_StreamRec_
{
  unsigned char* base;           /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned char  unk0x00C[0x24]; /* 0x00C */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Bitmap_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  unsigned int width;            /* 0x004 */
  unsigned char  unk0x008[0x12]; /* 0x008 */
  unsigned char pixel_mode;      /* 0x01A */
  unsigned char  unk0x01B[0xD];  /* 0x01B */
} FT_Bitmap;
typedef struct FT_Outline_
{
  short n_contours;              /* 0x000 */
  short n_points;                /* 0x002 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_Vector* points;             /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  int flags;                     /* 0x020 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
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
typedef struct FT_ListNodeRec_* FT_ListNode;
typedef struct FT_ListRec_* FT_List;
typedef struct FT_ListNodeRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_ListNode next;             /* 0x008 */
  void* data;                   /* 0x010 */
} FT_ListNodeRec;
typedef struct FT_ListRec_
{
  FT_ListNode head; /* 0x000 */
  FT_ListNode tail; /* 0x008 */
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
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x62]; /* 0x00C */
  FT_Short height;               /* 0x06E */
  unsigned char  unk0x070[0x8];  /* 0x070 */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_Size_Metrics_
{
  unsigned char  unk0x000[0x2]; /* 0x000 */
  FT_UShort y_ppem;             /* 0x002 */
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
  unsigned char  unk0x034[0xC];  /* 0x034 */
} FT_SizeRec;
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  FT_GlyphSlot next;             /* 0x010 */
  unsigned char  unk0x018[0x18]; /* 0x018 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  FT_Fixed linearHoriAdvance;    /* 0x050 */
  FT_Fixed linearVertAdvance;    /* 0x054 */
  unsigned char  unk0x058[0x8];  /* 0x058 */
  FT_Glyph_Format format;        /* 0x060 */
  unsigned char  unk0x064[0x4];  /* 0x064 */
  FT_Bitmap bitmap;              /* 0x068 */
  FT_Int bitmap_left;            /* 0x090 */
  FT_Int bitmap_top;             /* 0x094 */
  FT_Outline outline;            /* 0x098 */
  FT_UInt num_subglyphs;         /* 0x0C0 */
  unsigned char  unk0x0C4[0x4];  /* 0x0C4 */
  FT_SubGlyph subglyphs;         /* 0x0C8 */
  unsigned char  unk0x0D0[0x28]; /* 0x0D0 */
} FT_GlyphSlotRec;
typedef struct FT_SubGlyphRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_UShort flags;               /* 0x004 */
  unsigned char  unk0x006[0x1A]; /* 0x006 */
} FT_SubGlyphRec;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;            /* 0x000 */
  unsigned char  unk0x028[0x10]; /* 0x028 */
  FT_UInt num_subglyphs;         /* 0x038 */
  unsigned char  unk0x03C[0x4];  /* 0x03C */
  FT_SubGlyph subglyphs;         /* 0x040 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x10]; /* 0x008 */
  FT_GlyphLoadRec base;          /* 0x018 */
  unsigned char  unk0x060[0x50]; /* 0x060 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  unsigned char  unk0x008[0x30]; /* 0x008 */
} TT_HoriHeader;
typedef struct TT_OS2_
{
  FT_UShort version;             /* 0x000 */
  unsigned char  unk0x002[0x44]; /* 0x002 */
  FT_Short sTypoAscender;        /* 0x046 */
  FT_Short sTypoDescender;       /* 0x048 */
  unsigned char  unk0x04A[0x1E]; /* 0x04A */
} TT_OS2;
typedef struct TT_SBit_MetricsRec_
{
  FT_UShort height;      /* 0x000 */
  FT_UShort width;       /* 0x002 */
  FT_Short horiBearingX; /* 0x004 */
  FT_Short horiBearingY; /* 0x006 */
  FT_UShort horiAdvance; /* 0x008 */
  FT_Short vertBearingX; /* 0x00A */
  FT_Short vertBearingY; /* 0x00C */
  FT_UShort vertAdvance; /* 0x00E */
} TT_SBit_MetricsRec, *TT_SBit_Metrics;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_LoaderRec_* TT_Loader;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x60];  /* 0x0D8 */
  TT_HoriHeader horizontal;       /* 0x138 */
  unsigned char  unk0x170[0x20];  /* 0x170 */
  FT_Bool vertical_info;          /* 0x190 */
  unsigned char  unk0x191[0x77];  /* 0x191 */
  TT_OS2 os2;                     /* 0x208 */
  unsigned char  unk0x270[0x60];  /* 0x270 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0x114]; /* 0x2D8 */
  FT_ULong horz_metrics_size;     /* 0x3EC */
  unsigned char  unk0x3F0[0xA0];  /* 0x3F0 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x4];  /* 0x008 */
  FT_UShort n_points;            /* 0x00C */
  FT_Short n_contours;           /* 0x00E */
  unsigned char  unk0x010[0x30]; /* 0x010 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_LoaderRec_
{
  TT_Face face;                  /* 0x000 */
  TT_Size size;                  /* 0x008 */
  FT_GlyphSlot glyph;            /* 0x010 */
  FT_GlyphLoader gloader;        /* 0x018 */
  FT_ULong load_flags;           /* 0x020 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
  FT_Stream stream;              /* 0x028 */
  unsigned char  unk0x030[0x4];  /* 0x030 */
  FT_Short n_contours;           /* 0x034 */
  unsigned char  unk0x036[0x1A]; /* 0x036 */
  FT_Int linear;                 /* 0x050 */
  unsigned char  unk0x054[0x4];  /* 0x054 */
  FT_Vector pp1;                 /* 0x058 */
  unsigned char  unk0x060[0x8];  /* 0x060 */
  TT_GlyphZoneRec base;          /* 0x068 */
  unsigned char  unk0x0A8[0x40]; /* 0x0A8 */
  TT_ExecContext exec;           /* 0x0E8 */
  unsigned char  unk0x0F0[0x1C]; /* 0x0F0 */
  FT_Int vadvance;               /* 0x10C */
  unsigned char  unk0x110[0x20]; /* 0x110 */
  FT_ListRec composites;         /* 0x130 */
} TT_LoaderRec;
typedef FT_Error (*TT_Load_SBit_Image_Func)( TT_Face face, FT_ULong strike_index, FT_UInt glyph_index, FT_UInt load_flags, FT_Stream stream, FT_Bitmap *amap, TT_SBit_MetricsRec *ametrics );
typedef void (*TT_Get_Metrics_Func)( TT_Face face, FT_Bool vertical, FT_UInt gindex, FT_Short* abearing, FT_UShort* aadvance );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0x90];           /* 0x000 */
  TT_Load_SBit_Image_Func load_sbit_image; /* 0x090 */
  unsigned char  unk0x098[0x48];           /* 0x098 */
  TT_Get_Metrics_Func get_metrics;         /* 0x0E0 */
  unsigned char  unk0x0E8[0x10];           /* 0x0E8 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef FT_GlyphSlot TT_GlyphSlot;
typedef struct TT_GraphicsState_
{
  unsigned char  unk0x000[0x35]; /* 0x000 */
  FT_Bool scan_control;          /* 0x035 */
  unsigned char  unk0x036[0x2];  /* 0x036 */
  FT_Int scan_type;              /* 0x038 */
  unsigned char  unk0x03C[0x8];  /* 0x03C */
} TT_GraphicsState;
typedef struct TT_Size_Metrics_
{
  unsigned char  unk0x000[0x24]; /* 0x000 */
  FT_Bool valid;                 /* 0x024 */
  unsigned char  unk0x025[0x3];  /* 0x025 */
} TT_Size_Metrics;
typedef struct TT_SizeRec_
{
  FT_SizeRec root;               /* 0x000 */
  FT_Size_Metrics* metrics;      /* 0x040 */
  unsigned char  unk0x048[0x1C]; /* 0x048 */
  TT_Size_Metrics ttmetrics;     /* 0x064 */
  FT_ULong strike_index;         /* 0x08C */
  unsigned char  unk0x090[0x60]; /* 0x090 */
  TT_GraphicsState GS;           /* 0x0F0 */
  unsigned char  unk0x134[0x6C]; /* 0x134 */
} TT_SizeRec;
typedef struct TT_ExecContextRec_
{
  TT_Face face;                   /* 0x000 */
  TT_Size size;                   /* 0x008 */
  FT_Memory memory;               /* 0x010 */
  unsigned char  unk0x018[0x164]; /* 0x018 */
  FT_Size_Metrics metrics;        /* 0x17C */
  unsigned char  unk0x198[0x28];  /* 0x198 */
  TT_GraphicsState GS;            /* 0x1C0 */
  unsigned char  unk0x204[0x184]; /* 0x204 */
} TT_ExecContextRec;
typedef void (*FT_List_Destructor)( FT_Memory memory, void* data, void* user );

// load_truetype_glyph
FT_Error sub_0000000140992C70(TT_Loader loader, FT_UInt glyph_index, FT_UInt recurse_count, FT_Bool header_only);   // 0x0000000140992C70
// compute_glyph_metrics
FT_Error sub_0000000140993720(TT_Loader loader, FT_UInt glyph_index);   // 0x0000000140993720
// iblis: differs FreeType prototype; this unit spells the record types its own way
// tt_loader_init
FT_Error sub_0000000140993B10(TT_Loader loader, TT_Size size, TT_GlyphSlot glyph, FT_Int32 load_flags, FT_Bool glyf_table_only);   // 0x0000000140993B10
// iblis: differs FreeType prototype; this unit spells the record types its own way
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

static __forceinline FT_Error load_sbit_image(TT_Size size, TT_GlyphSlot glyph, FT_UInt glyph_index, FT_Int32 load_flags)
{
  TT_Face             face;
  SFNT_Service        sfnt;
  FT_Stream           stream;
  FT_Error            error;
  TT_SBit_MetricsRec  sbit_metrics;

  face   = (TT_Face)glyph->face;
  sfnt   = (SFNT_Service)face->sfnt;
  stream = face->root.stream;

  error = sfnt->load_sbit_image( face,
                                 size->strike_index,
                                 glyph_index,
                                 (FT_UInt)load_flags,
                                 stream,
                                 &glyph->bitmap,
                                 &sbit_metrics );
  if ( !error )
  {
    glyph->outline.n_points   = 0;
    glyph->outline.n_contours = 0;

    glyph->metrics.width  = (FT_Pos)sbit_metrics.width  * 64;
    glyph->metrics.height = (FT_Pos)sbit_metrics.height * 64;

    glyph->metrics.horiBearingX = (FT_Pos)sbit_metrics.horiBearingX * 64;
    glyph->metrics.horiBearingY = (FT_Pos)sbit_metrics.horiBearingY * 64;
    glyph->metrics.horiAdvance  = (FT_Pos)sbit_metrics.horiAdvance  * 64;

    glyph->metrics.vertBearingX = (FT_Pos)sbit_metrics.vertBearingX * 64;
    glyph->metrics.vertBearingY = (FT_Pos)sbit_metrics.vertBearingY * 64;
    glyph->metrics.vertAdvance  = (FT_Pos)sbit_metrics.vertAdvance  * 64;

    glyph->format = FT_GLYPH_FORMAT_BITMAP;

    if ( load_flags & FT_LOAD_VERTICAL_LAYOUT )
    {
      glyph->bitmap_left = sbit_metrics.vertBearingX;
      glyph->bitmap_top  = sbit_metrics.vertBearingY;
    }
    else
    {
      glyph->bitmap_left = sbit_metrics.horiBearingX;
      glyph->bitmap_top  = sbit_metrics.horiBearingY;
    }
  }

  return error;
}

static __forceinline void TT_Get_HMetrics(TT_Face face, FT_UInt idx, FT_Short* const& lsb, FT_UShort* aw)
{
  ( (SFNT_Service)face->sfnt )->get_metrics( face, 0, idx, lsb, aw );

  FT_TRACE5(( "  advance width (font units): %d\n", *aw ));
  FT_TRACE5(( "  left side bearing (font units): %d\n", *lsb ));
}

static __forceinline void TT_Get_VMetrics(TT_Face face, FT_UInt idx, FT_Pos yMax, FT_Short* tsb, FT_UShort* ah)
{
  if ( face->vertical_info )
    ( (SFNT_Service)face->sfnt )->get_metrics( face, 1, idx, tsb, ah );

  else if ( face->os2.version != 0xFFFFU )
  {
    *tsb = (FT_Short)( face->os2.sTypoAscender - yMax );
    *ah  = (FT_UShort)FT_ABS( face->os2.sTypoAscender -
                              face->os2.sTypoDescender );
  }

  else
  {
    *tsb = (FT_Short)( face->horizontal.Ascender - yMax );
    *ah  = (FT_UShort)FT_ABS( face->horizontal.Ascender -
                              face->horizontal.Descender );
  }

  FT_TRACE5(( "  advance height (font units): %d\n", *ah ));
  FT_TRACE5(( "  top side bearing (font units): %d\n", *tsb ));
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline void FT_List_Finalize(FT_List list, FT_List_Destructor destroy, FT_Memory memory, void* user)
{
  FT_ListNode  cur;

  if ( !list || !memory )
    return;

  cur = list->head;
  while ( cur )
  {
    FT_ListNode  next = cur->next;
    void*        data = cur->data;

    if ( destroy )
      destroy( memory, data, user );

    FT_FREE( cur );
    cur = next;
  }

  list->head = NULL;
  list->tail = NULL;
}

static __forceinline void tt_loader_done(TT_Loader loader)
{
  FT_List_Finalize( &loader->composites,
                    NULL,
                    loader->face->root.memory,
                    NULL );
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

// tt_loader_init with only the glyf table wanted: link-time code generation inlined this case and calls the function for the other
static __forceinline FT_Error tt_loader_init_glyf(TT_Loader loader, TT_Size size, TT_GlyphSlot glyph, FT_Int32 load_flags)
{
  TT_Face    face   = (TT_Face)glyph->face;
  FT_Stream  stream = face->root.stream;

  memset( loader, 0, sizeof ( *loader ) );

  loader->load_flags = (FT_ULong)load_flags;

  loader->face   = face;
  loader->size   = size;
  loader->glyph  = (FT_GlyphSlot)glyph;
  loader->stream = stream;

  loader->composites.head = NULL;
  loader->composites.tail = NULL;

  return FT_Err_Ok;
}

// 0x0000000140993FA0
FT_Error sub_0000000140993FA0(TT_Size size, TT_GlyphSlot glyph, FT_UInt glyph_index, FT_Int32 load_flags)
{
    FT_Error      error;
    TT_LoaderRec  loader;

#define IS_DEFAULT_INSTANCE ( !( FT_IS_NAMED_INSTANCE( glyph->face ) || FT_IS_VARIATION( glyph->face ) ) )

    FT_TRACE1(( "sub_0000000140993FA0: glyph index %d\n", glyph_index ));

    /* try to load embedded bitmap (if any) */
    if ( size->strike_index != 0xFFFFFFFFUL      &&
         ( load_flags & FT_LOAD_NO_BITMAP ) == 0 &&
         IS_DEFAULT_INSTANCE                     )
    {
      FT_Fixed  x_scale = size->root.metrics.x_scale;
      FT_Fixed  y_scale = size->root.metrics.y_scale;

      error = load_sbit_image( size, glyph, glyph_index, load_flags );
      if ( FT_ERR_EQ( error, Missing_Bitmap ) )
      {
        /* the bitmap strike is incomplete and misses the requested glyph; */
        /* if we have a bitmap-only font, return an empty glyph            */
        if ( !FT_IS_SCALABLE( glyph->face ) )
        {
          TT_Face  face = (TT_Face)glyph->face;

          FT_Short  left_bearing = 0;
          FT_Short  top_bearing  = 0;

          FT_UShort  advance_width  = 0;
          FT_UShort  advance_height = 0;

          /* to return an empty glyph, however, we need metrics data   */
          /* from the `hmtx' (or `vmtx') table; the assumption is that */
          /* empty glyphs are missing intentionally, representing      */
          /* whitespace - not having at least horizontal metrics is    */
          /* thus considered an error                                  */
          if ( !face->horz_metrics_size )
            return error;

          /* we now construct an empty bitmap glyph */
          TT_Get_HMetrics( face, glyph_index,
                           &left_bearing,
                           &advance_width );
          TT_Get_VMetrics( face, glyph_index,
                           0,
                           &top_bearing,
                           &advance_height );

          glyph->outline.n_points   = 0;
          glyph->outline.n_contours = 0;

          glyph->metrics.width  = 0;
          glyph->metrics.height = 0;

          glyph->metrics.horiBearingX = FT_MulFix( left_bearing, x_scale );
          glyph->metrics.horiBearingY = 0;
          glyph->metrics.horiAdvance  = FT_MulFix( advance_width, x_scale );

          glyph->metrics.vertBearingX = 0;
          glyph->metrics.vertBearingY = FT_MulFix( top_bearing, y_scale );
          glyph->metrics.vertAdvance  = FT_MulFix( advance_height, y_scale );

          glyph->format            = FT_GLYPH_FORMAT_BITMAP;
          glyph->bitmap.pixel_mode = FT_PIXEL_MODE_MONO;

          glyph->bitmap_left = 0;
          glyph->bitmap_top  = 0;

          return FT_Err_Ok;
        }
      }
      else if ( error )
      {
        /* return error if font is not scalable */
        if ( !FT_IS_SCALABLE( glyph->face ) )
          return error;
      }
      else
      {
        if ( FT_IS_SCALABLE( glyph->face ) )
        {
          /* for the bbox we need the header only */
          (void)tt_loader_init_glyf( &loader, size, glyph, load_flags );
          (void)sub_0000000140992C70( &loader, glyph_index, 0, TRUE );
          tt_loader_done( &loader );
          glyph->linearHoriAdvance = loader.linear;
          glyph->linearVertAdvance = loader.vadvance;

          /* sanity checks: if `xxxAdvance' in the sbit metric */
          /* structure isn't set, use `linearXXXAdvance'      */
          if ( !glyph->metrics.horiAdvance && glyph->linearHoriAdvance )
            glyph->metrics.horiAdvance = FT_MulFix( glyph->linearHoriAdvance,
                                                    x_scale );
          if ( !glyph->metrics.vertAdvance && glyph->linearVertAdvance )
            glyph->metrics.vertAdvance = FT_MulFix( glyph->linearVertAdvance,
                                                    y_scale );
        }

        return FT_Err_Ok;
      }
    }

    /* if FT_LOAD_NO_SCALE is not set, `ttmetrics' must be valid */
    if ( !( load_flags & FT_LOAD_NO_SCALE ) && !size->ttmetrics.valid )
    {
      error = FT_Err_Invalid_Size_Handle;
      goto Exit;
    }

    if ( load_flags & FT_LOAD_SBITS_ONLY )
    {
      error = FT_Err_Invalid_Argument;
      goto Exit;
    }

    error = sub_0000000140993B10( &loader, size, glyph, load_flags, FALSE );
    if ( error )
      goto Exit;

    glyph->format        = FT_GLYPH_FORMAT_OUTLINE;
    glyph->num_subglyphs = 0;
    glyph->outline.flags = 0;

    /* main loading loop */
    error = sub_0000000140992C70( &loader, glyph_index, 0, FALSE );
    if ( !error )
    {
      if ( glyph->format == FT_GLYPH_FORMAT_COMPOSITE )
      {
        glyph->num_subglyphs = loader.gloader->base.num_subglyphs;
        glyph->subglyphs     = loader.gloader->base.subglyphs;
      }
      else
      {
        glyph->outline        = loader.gloader->base.outline;
        glyph->outline.flags &= ~FT_OUTLINE_SINGLE_PASS;

        /* Translate array so that (0,0) is the glyph's origin.  Note  */
        /* that this behaviour is independent on the value of bit 1 of */
        /* the `flags' field in the `head' table -- at least major     */
        /* applications like Acroread indicate that.                   */
        if ( loader.pp1.x )
          FT_Outline_Translate( &glyph->outline, -loader.pp1.x, 0 );
      }

      if ( IS_HINTED( load_flags ) )
      {
        if ( loader.exec->GS.scan_control )
        {
          /* convert scan conversion mode to FT_OUTLINE_XXX flags */
          switch ( loader.exec->GS.scan_type )
          {
          case 0: /* simple drop-outs including stubs */
            glyph->outline.flags |= FT_OUTLINE_INCLUDE_STUBS;
            break;
          case 1: /* simple drop-outs excluding stubs */
            /* nothing; it's the default rendering mode */
            break;
          case 4: /* smart drop-outs including stubs */
            glyph->outline.flags |= FT_OUTLINE_SMART_DROPOUTS |
                                    FT_OUTLINE_INCLUDE_STUBS;
            break;
          case 5: /* smart drop-outs excluding stubs  */
            glyph->outline.flags |= FT_OUTLINE_SMART_DROPOUTS;
            break;

          default: /* no drop-out control */
            glyph->outline.flags |= FT_OUTLINE_IGNORE_DROPOUTS;
            break;
          }
        }
        else
          glyph->outline.flags |= FT_OUTLINE_IGNORE_DROPOUTS;
      }

      error = sub_0000000140993720( &loader, glyph_index );
    }

    tt_loader_done( &loader );

    /* Set the `high precision' bit flag.                           */
    /* This is _critical_ to get correct output for monochrome      */
    /* TrueType glyphs at all sizes using the bytecode interpreter. */
    /*                                                              */
    if ( !( load_flags & FT_LOAD_NO_SCALE ) &&
         size->metrics->y_ppem < 24         )
      glyph->outline.flags |= FT_OUTLINE_HIGH_PRECISION;

  Exit:

    return error;
  }
