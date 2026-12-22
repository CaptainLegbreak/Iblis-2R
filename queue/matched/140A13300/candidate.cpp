// tt_face_done from the published source of FreeType 2.9.1 (src/truetype/ttobjs.c, src/base/ftutil.c, src/base/ftstream.c, src/truetype/ttpload.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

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
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned long FT_ULong;
typedef void (*FT_Generic_Finalizer)( void* object );
typedef struct FT_Generic_
{
  void* data;                     /* 0x000 */
  FT_Generic_Finalizer finalizer; /* 0x008 */
} FT_Generic;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x98]; /* 0x000 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x1F8]; /* 0x0D8 */
  void* sfnt;                     /* 0x2D0 */
  unsigned char  unk0x2D8[0x98];  /* 0x2D8 */
  FT_ULong font_program_size;     /* 0x370 */
  unsigned char  unk0x374[0x4];   /* 0x374 */
  FT_Byte* font_program;          /* 0x378 */
  FT_ULong cvt_program_size;      /* 0x380 */
  unsigned char  unk0x384[0x4];   /* 0x384 */
  FT_Byte* cvt_program;           /* 0x388 */
  FT_ULong cvt_size;              /* 0x390 */
  unsigned char  unk0x394[0x4];   /* 0x394 */
  FT_Short* cvt;                  /* 0x398 */
  unsigned char  unk0x3A0[0x8];   /* 0x3A0 */
  FT_Generic extra;               /* 0x3A8 */
  unsigned char  unk0x3B8[0x18];  /* 0x3B8 */
  GX_Blend blend;                 /* 0x3D0 */
  unsigned char  unk0x3D8[0x1C];  /* 0x3D8 */
  FT_ULong num_locations;         /* 0x3F4 */
  FT_Byte* glyph_locations;       /* 0x3F8 */
  FT_Byte* hdmx_table;            /* 0x400 */
  unsigned char  unk0x408[0x10];  /* 0x408 */
  FT_Byte* hdmx_record_sizes;     /* 0x418 */
  unsigned char  unk0x420[0x70];  /* 0x420 */
} TT_FaceRec;
typedef void (*TT_Done_Face_Func)( TT_Face face );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0x18]; /* 0x000 */
  TT_Done_Face_Func done_face;   /* 0x018 */
  unsigned char  unk0x020[0xD8]; /* 0x020 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef struct GX_BlendRec_  GX_BlendRec;

// tt_done_blend
void sub_0000000140A0CBE0(TT_Face face);   // 0x0000000140A0CBE0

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

static __forceinline void tt_face_done_loca(TT_Face face)
{
  FT_Stream  stream = face->root.stream;

  FT_FRAME_RELEASE( face->glyph_locations );
  face->num_locations = 0;
}

static __forceinline void tt_face_free_hdmx(TT_Face face)
{
  FT_Stream  stream = face->root.stream;
  FT_Memory  memory = stream->memory;

  FT_FREE( face->hdmx_record_sizes );
  FT_FRAME_RELEASE( face->hdmx_table );
}

// 0x0000000140A13300
void sub_0000000140A13300(FT_Face ttface)
{
  TT_Face       face = (TT_Face)ttface;
  FT_Memory     memory;
  FT_Stream     stream;
  SFNT_Service  sfnt;

  if ( !face )
    return;

  memory = ttface->memory;
  stream = ttface->stream;
  sfnt   = (SFNT_Service)face->sfnt;

  /* for `extended TrueType formats' (i.e. compressed versions) */
  if ( face->extra.finalizer )
    face->extra.finalizer( face->extra.data );

  if ( sfnt )
    sfnt->done_face( face );

  /* freeing the locations table */
  tt_face_done_loca( face );

  tt_face_free_hdmx( face );

  /* freeing the CVT */
  FT_FREE( face->cvt );
  face->cvt_size = 0;

  /* freeing the programs */
  FT_FRAME_RELEASE( face->font_program );
  FT_FRAME_RELEASE( face->cvt_program );
  face->font_program_size = 0;
  face->cvt_program_size  = 0;

  sub_0000000140A0CBE0( face );
  face->blend = NULL;
}
