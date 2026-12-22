// sfnt_done_face from the published source of FreeType 2.9.1 (src/sfnt/sfobjs.c, src/base/ftutil.c, src/base/ftstream.c, src/sfnt/ttbdf.c, src/sfnt/ttkern.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2005-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_DEBUG_INNER( exp )       (exp)
#define FT_BEGIN_STMNT  do {
#define NULL  0
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FRAME_RELEASE( bytes )                                         \
          FT_DEBUG_INNER( FT_Stream_ReleaseFrame( stream,                 \
                                                  (FT_Byte**)&(bytes) ) )
#define FT_FACE_STREAM( x )   FT_FACE( x )->stream

typedef unsigned int FT_UInt32;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Free_Func free;             /* 0x010 */
  unsigned char  unk0x018[0x8];  /* 0x018 */
};
typedef struct FT_StreamRec_* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );
typedef struct FT_StreamRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
  FT_Stream_IoFunc read;         /* 0x020 */
  unsigned char  unk0x028[0x8];  /* 0x028 */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef struct FT_Bitmap_Size_  FT_Bitmap_Size;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x18];   /* 0x000 */
  FT_String* family_name;          /* 0x018 */
  FT_String* style_name;           /* 0x020 */
  FT_Int num_fixed_sizes;          /* 0x028 */
  unsigned char  unk0x02C[0x4];    /* 0x02C */
  FT_Bitmap_Size* available_sizes; /* 0x030 */
  unsigned char  unk0x038[0x60];   /* 0x038 */
  FT_Memory memory;                /* 0x098 */
  FT_Stream stream;                /* 0x0A0 */
  unsigned char  unk0x0A8[0x30];   /* 0x0A8 */
} FT_FaceRec;
typedef struct TT_VertHeader_
{
  unsigned char  unk0x000[0x28]; /* 0x000 */
  void* long_metrics;            /* 0x028 */
  void* short_metrics;           /* 0x030 */
} TT_VertHeader;
typedef struct TTC_HeaderRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Long count;                /* 0x008 */
  unsigned char  unk0x00C[0x4]; /* 0x00C */
  FT_ULong* offsets;            /* 0x010 */
} TTC_HeaderRec;
typedef struct TT_TableRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
} TT_TableRec, *TT_Table;
typedef struct TT_GaspRangeRec_
{
  unsigned char  unk0x000[0x4]; /* 0x000 */
} TT_GaspRangeRec, *TT_GaspRange;
typedef struct TT_Gasp_
{
  unsigned char  unk0x000[0x2]; /* 0x000 */
  FT_UShort numRanges;          /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  TT_GaspRange gaspRanges;      /* 0x008 */
} TT_GaspRec;
typedef struct TT_BDFRec_
{
  FT_Byte* table;               /* 0x000 */
  FT_Byte* table_end;           /* 0x008 */
  FT_Byte* strings;             /* 0x010 */
  FT_ULong strings_size;        /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
  FT_Bool loaded;               /* 0x020 */
  unsigned char  unk0x021[0x7]; /* 0x021 */
} TT_BDFRec, *TT_BDF;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                   /* 0x000 */
  TTC_HeaderRec ttc_header;          /* 0x0D8 */
  unsigned char  unk0x0F0[0x4];      /* 0x0F0 */
  FT_UShort num_tables;              /* 0x0F4 */
  unsigned char  unk0x0F6[0x2];      /* 0x0F6 */
  TT_Table dir_tables;               /* 0x0F8 */
  unsigned char  unk0x100[0x90];     /* 0x100 */
  FT_Bool vertical_info;             /* 0x190 */
  unsigned char  unk0x191[0x7];      /* 0x191 */
  TT_VertHeader vertical;            /* 0x198 */
  unsigned char  unk0x1D0[0xC0];     /* 0x1D0 */
  FT_Byte* cmap_table;               /* 0x290 */
  FT_ULong cmap_size;                /* 0x298 */
  unsigned char  unk0x29C[0x34];     /* 0x29C */
  void* sfnt;                        /* 0x2D0 */
  unsigned char  unk0x2D8[0x20];     /* 0x2D8 */
  TT_GaspRec gasp;                   /* 0x2F8 */
  unsigned char  unk0x308[0xB0];     /* 0x308 */
  const char* postscript_name;       /* 0x3B8 */
  unsigned char  unk0x3C0[0x20];     /* 0x3C0 */
  const char* var_postscript_prefix; /* 0x3E0 */
  unsigned char  unk0x3E8[0x4];      /* 0x3E8 */
  FT_ULong horz_metrics_size;        /* 0x3EC */
  FT_ULong vert_metrics_size;        /* 0x3F0 */
  unsigned char  unk0x3F4[0x44];     /* 0x3F4 */
  FT_UInt* sbit_strike_map;          /* 0x438 */
  FT_Byte* kern_table;               /* 0x440 */
  FT_ULong kern_table_size;          /* 0x448 */
  FT_UInt num_kern_tables;           /* 0x44C */
  FT_UInt32 kern_avail_bits;         /* 0x450 */
  FT_UInt32 kern_order_bits;         /* 0x454 */
  TT_BDFRec bdf;                     /* 0x458 */
  unsigned char  unk0x480[0x10];     /* 0x480 */
} TT_FaceRec;
typedef void (*TT_Free_Table_Func)( TT_Face face );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0x68];   /* 0x000 */
  TT_Free_Table_Func free_name;    /* 0x068 */
  unsigned char  unk0x070[0x30];   /* 0x070 */
  TT_Free_Table_Func free_psnames; /* 0x0A0 */
  unsigned char  unk0x0A8[0x20];   /* 0x0A8 */
  TT_Free_Table_Func free_eblc;    /* 0x0C8 */
  unsigned char  unk0x0D0[0x28];   /* 0x0D0 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline void FT_Stream_ReleaseFrame(FT_Stream stream, FT_Byte** pbytes)
{
  if ( stream && stream->read )
  {
    FT_Memory  memory = stream->memory;

    FT_FREE( *pbytes );
  }
  *pbytes = NULL;
}

static __forceinline void tt_face_free_bdf_props(TT_Face face)
{
  TT_BDF  bdf = &face->bdf;

  if ( bdf->loaded )
  {
    FT_Stream  stream = FT_FACE(face)->stream;

    if ( bdf->table )
      FT_FRAME_RELEASE( bdf->table );

    bdf->table_end    = NULL;
    bdf->strings      = NULL;
    bdf->strings_size = 0;
  }
}

static __forceinline void tt_face_done_kern(TT_Face face)
{
  FT_Stream  stream = face->root.stream;

  FT_FRAME_RELEASE( face->kern_table );
  face->kern_table_size = 0;
  face->num_kern_tables = 0;
  face->kern_avail_bits = 0;
  face->kern_order_bits = 0;
}

// 0x00000001409E7EA0
void sub_00000001409E7EA0(TT_Face face)
{
  FT_Memory     memory;
  SFNT_Service  sfnt;

  if ( !face )
    return;

  memory = face->root.memory;
  sfnt   = (SFNT_Service)face->sfnt;

  if ( sfnt )
  {
    /* destroy the postscript names table if it is loaded */
    if ( sfnt->free_psnames )
      sfnt->free_psnames( face );

    /* destroy the embedded bitmaps table if it is loaded */
    if ( sfnt->free_eblc )
      sfnt->free_eblc( face );
  }

  /* freeing the embedded BDF properties */
  tt_face_free_bdf_props( face );

  /* freeing the kerning table */
  tt_face_done_kern( face );

  /* freeing the collection table */
  FT_FREE( face->ttc_header.offsets );
  face->ttc_header.count = 0;

  /* freeing table directory */
  FT_FREE( face->dir_tables );
  face->num_tables = 0;

  {
    FT_Stream  stream = FT_FACE_STREAM( face );

    /* simply release the 'cmap' table frame */
    FT_FRAME_RELEASE( face->cmap_table );
    face->cmap_size = 0;
  }

  face->horz_metrics_size = 0;
  face->vert_metrics_size = 0;

  /* freeing vertical metrics, if any */
  if ( face->vertical_info )
  {
    FT_FREE( face->vertical.long_metrics  );
    FT_FREE( face->vertical.short_metrics );
    face->vertical_info = 0;
  }

  /* freeing the gasp table */
  FT_FREE( face->gasp.gaspRanges );
  face->gasp.numRanges = 0;

  /* freeing the name table */
  if ( sfnt )
    sfnt->free_name( face );

  /* freeing family and style name */
  FT_FREE( face->root.family_name );
  FT_FREE( face->root.style_name );

  /* freeing sbit size table */
  FT_FREE( face->root.available_sizes );
  FT_FREE( face->sbit_strike_map );
  face->root.num_fixed_sizes = 0;

  FT_FREE( face->postscript_name );
  FT_FREE( face->var_postscript_prefix );

  face->sfnt = NULL;
}
