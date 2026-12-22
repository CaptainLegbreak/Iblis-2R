// cff_font_done from the published source of FreeType 2.9.1 (src/cff/cffload.c, src/base/ftutil.c, src/base/ftstream.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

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
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_ZERO( p )  FT_MEM_ZERO( p, sizeof ( *(p) ) )

typedef unsigned __int64 size_t;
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
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef size_t FT_Offset;
typedef void (*FT_Generic_Finalizer)( void* object );
typedef struct FT_Generic_
{
  void* data;                     /* 0x000 */
  FT_Generic_Finalizer finalizer; /* 0x008 */
} FT_Generic;
typedef struct PS_FontInfoRec_  PS_FontInfoRec;
typedef struct PS_FontExtraRec_  PS_FontExtraRec;
typedef struct CFF_IndexRec_
{
  FT_Stream stream;             /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
  FT_UInt count;                /* 0x010 */
  unsigned char  unk0x014[0x8]; /* 0x014 */
  FT_ULong data_size;           /* 0x01C */
  FT_ULong* offsets;            /* 0x020 */
  FT_Byte* bytes;               /* 0x028 */
} CFF_IndexRec, *CFF_Index;
typedef struct CFF_EncodingRec_
{
  FT_UInt format;                 /* 0x000 */
  FT_ULong offset;                /* 0x004 */
  FT_UInt count;                  /* 0x008 */
  FT_UShort sids [256];           /* 0x00C */
  unsigned char  unk0x20C[0x200]; /* 0x20C */
} CFF_EncodingRec, *CFF_Encoding;
typedef struct CFF_CharsetRec_
{
  FT_UInt format;               /* 0x000 */
  FT_ULong offset;              /* 0x004 */
  FT_UShort* sids;              /* 0x008 */
  FT_UShort* cids;              /* 0x010 */
  FT_UInt max_cid;              /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
} CFF_CharsetRec, *CFF_Charset;
typedef struct CFF_VStoreRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} CFF_VStoreRec, *CFF_VStore;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_FDSelectRec_
{
  FT_Byte format;               /* 0x000 */
  unsigned char  unk0x001[0x3]; /* 0x001 */
  FT_UInt range_count;          /* 0x004 */
  FT_Byte* data;                /* 0x008 */
  FT_UInt data_size;            /* 0x010 */
  unsigned char  unk0x014[0xC]; /* 0x014 */
} CFF_FDSelectRec, *CFF_FDSelect;
typedef struct CFF_SubFontRec_
{
  unsigned char  unk0x000[0x2D0]; /* 0x000 */
} CFF_SubFontRec;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x8];    /* 0x000 */
  FT_Stream stream;                /* 0x008 */
  FT_Memory memory;                /* 0x010 */
  unsigned char  unk0x018[0x18];   /* 0x018 */
  CFF_IndexRec name_index;         /* 0x030 */
  unsigned char  unk0x060[0x30];   /* 0x060 */
  CFF_IndexRec global_subrs_index; /* 0x090 */
  CFF_EncodingRec encoding;        /* 0x0C0 */
  unsigned char  unk0x4CC[0x4];    /* 0x4CC */
  CFF_CharsetRec charset;          /* 0x4D0 */
  CFF_IndexRec charstrings_index;  /* 0x4F0 */
  CFF_IndexRec font_dict_index;    /* 0x520 */
  unsigned char  unk0x550[0x60];   /* 0x550 */
  FT_String* font_name;            /* 0x5B0 */
  FT_Byte** global_subrs;          /* 0x5B8 */
  unsigned char  unk0x5C0[0x8];    /* 0x5C0 */
  FT_Byte** strings;               /* 0x5C8 */
  FT_Byte* string_pool;            /* 0x5D0 */
  unsigned char  unk0x5D8[0x8];    /* 0x5D8 */
  CFF_SubFontRec top_font;         /* 0x5E0 */
  FT_UInt num_subfonts;            /* 0x8B0 */
  unsigned char  unk0x8B4[0x4];    /* 0x8B4 */
  CFF_SubFont subfonts[256];       /* 0x8B8 */
  CFF_FDSelectRec fd_select;       /* 0x10B8 */
  unsigned char  unk0x10D8[0x18];  /* 0x10D8 */
  PS_FontInfoRec* font_info;       /* 0x10F0 */
  unsigned char  unk0x10F8[0x10];  /* 0x10F8 */
  FT_Generic cf2_instance;         /* 0x1108 */
  CFF_VStoreRec vstore;            /* 0x1118 */
  PS_FontExtraRec* font_extra;     /* 0x1138 */
} CFF_FontRec;

// cff_vstore_done
void sub_00000001409DFDE0(CFF_VStoreRec* vstore, FT_Memory memory);   // 0x00000001409DFDE0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// cff_subfont_done
void sub_00000001409E1F00(FT_Memory memory, CFF_SubFont subfont);   // 0x00000001409E1F00
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same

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

static __forceinline void cff_index_done(CFF_Index idx)
{
  if ( idx->stream )
  {
    FT_Stream  stream = idx->stream;
    FT_Memory  memory = stream->memory;

    if ( idx->bytes )
      FT_FRAME_RELEASE( idx->bytes );

    FT_FREE( idx->offsets );
    FT_ZERO( idx );
  }
}

static __forceinline void cff_encoding_done(CFF_Encoding encoding)
{
  encoding->format = 0;
  encoding->offset = 0;
  encoding->count  = 0;
}

static __forceinline void cff_charset_free_cids(CFF_Charset charset, FT_Memory memory)
{
  FT_FREE( charset->cids );
  charset->max_cid = 0;
}

static __forceinline void cff_charset_done(CFF_Charset charset, FT_Stream stream)
{
  FT_Memory  memory = stream->memory;

  cff_charset_free_cids( charset, memory );

  FT_FREE( charset->sids );
  charset->format = 0;
  charset->offset = 0;
}

static __forceinline void CFF_Done_FD_Select(CFF_FDSelect fdselect, FT_Stream stream)
{
  if ( fdselect->data )
    FT_FRAME_RELEASE( fdselect->data );

  fdselect->data_size   = 0;
  fdselect->format      = 0;
  fdselect->range_count = 0;
}

// 0x00000001409E28F0
void sub_00000001409E28F0(CFF_Font font)
{
  FT_Memory  memory = font->memory;
  FT_UInt    idx;

  cff_index_done( &font->global_subrs_index );
  cff_index_done( &font->font_dict_index );
  cff_index_done( &font->name_index );
  cff_index_done( &font->charstrings_index );

  /* release font dictionaries, but only if working with */
  /* a CID keyed CFF font or a CFF2 font                 */
  if ( font->num_subfonts > 0 )
  {
    for ( idx = 0; idx < font->num_subfonts; idx++ )
      sub_00000001409E1F00( memory, font->subfonts[idx] );

    /* the subfonts array has been allocated as a single block */
    FT_FREE( font->subfonts[0] );
  }

  cff_encoding_done( &font->encoding );
  cff_charset_done( &font->charset, font->stream );
  sub_00000001409DFDE0( &font->vstore, memory );

  sub_00000001409E1F00( memory, &font->top_font );

  CFF_Done_FD_Select( &font->fd_select, font->stream );

  FT_FREE( font->font_info );

  FT_FREE( font->font_name );
  FT_FREE( font->global_subrs );
  FT_FREE( font->strings );
  FT_FREE( font->string_pool );

  if ( font->cf2_instance.finalizer )
  {
    font->cf2_instance.finalizer( font->cf2_instance.data );
    FT_FREE( font->cf2_instance.data );
  }

  FT_FREE( font->font_extra );
}
