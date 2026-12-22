// tt_face_build_cmaps from the published source of FreeType 2.9.1 (src/sfnt/ttcmap.c, src/base/ftobjs.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

#include <setjmp.h>
extern "C" int __cdecl _setjmp(jmp_buf _Buf);   // 0x00000001415AAA30

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_DRIVER( x )   FT_FACE( x )->driver
#define FT_FACE_LIBRARY( x )  FT_FACE_DRIVER( x )->root.library
#define FT_UNUSED( arg )  ( (arg) = (arg) )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define TT_NEXT_USHORT  FT_NEXT_USHORT
#define FT_ERROR( varformat )  do { } while ( 0 )
#define TT_PEEK_USHORT  FT_PEEK_USHORT
#define FT_UINT32( x )  ( (FT_UInt32)(x) )
#define FT_BYTE_U32( p, i, s )  ( FT_UINT32( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_ULONG( p )  FT_UINT32( FT_BYTE_U32( p, 0, 24 ) | \
                                       FT_BYTE_U32( p, 1, 16 ) | \
                                       FT_BYTE_U32( p, 2,  8 ) | \
                                       FT_BYTE_U32( p, 3,  0 ) )
#define FT_NEXT_ULONG( buffer )                                           \
          ( (unsigned long)( buffer += 4, FT_PEEK_ULONG( buffer - 4 ) ) )
#define TT_NEXT_ULONG   FT_NEXT_ULONG
#define TT_CMAP_CLASSES_GET          tt_cmap_classes
#define FT_VALIDATOR( x )  ( (FT_Validator)( x ) )
#define ft_jmp_buf  jmp_buf
#define ft_setjmp( b ) setjmp( *(ft_jmp_buf*) &(b) )
#define NULL  0
#define FT_FACE_MEMORY( x )   FT_FACE( x )->memory
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_ALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_alloc( memory,          \
                                               (FT_Long)(size), \
                                               &error ) )
#define FT_ALLOC( ptr, size )                           \
          FT_MEM_SET_ERROR( FT_MEM_ALLOC( ptr, size ) )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_RENEW_ARRAY( ptr, cursz, newsz )                     \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 (FT_Long)(cursz),  \
                                                 (FT_Long)(newsz),  \
                                                 (ptr),             \
                                                 &error ) )
#define FT_RENEW_ARRAY( ptr, curcnt, newcnt )                           \
          FT_MEM_SET_ERROR( FT_MEM_RENEW_ARRAY( ptr, curcnt, newcnt ) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE0( varformat )  FT_TRACE( 0, varformat )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Table = 8,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
typedef void* (*FT_Realloc_Func)( FT_Memory memory, long cur_size, long new_size, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  FT_Realloc_Func realloc;      /* 0x018 */
};
typedef unsigned char FT_Byte;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_DriverRec_* FT_Driver;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_CharMapRec_* FT_CharMap;
typedef enum FT_Encoding_
  {
    FT_ENCODING_NONE = ( ( (FT_UInt32)(0) << 24 ) | ( (FT_UInt32)(0) << 16 ) | ( (FT_UInt32)(0) << 8 ) | (FT_UInt32)(0) ),
    FT_ENCODING_MS_SYMBOL = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('y') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('b') ),
    FT_ENCODING_UNICODE = ( ( (FT_UInt32)('u') << 24 ) | ( (FT_UInt32)('n') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('c') ),
    FT_ENCODING_SJIS = ( ( (FT_UInt32)('s') << 24 ) | ( (FT_UInt32)('j') << 16 ) | ( (FT_UInt32)('i') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_PRC = ( ( (FT_UInt32)('g') << 24 ) | ( (FT_UInt32)('b') << 16 ) | ( (FT_UInt32)(' ') << 8 ) | (FT_UInt32)(' ') ),
    FT_ENCODING_BIG5 = ( ( (FT_UInt32)('b') << 24 ) | ( (FT_UInt32)('i') << 16 ) | ( (FT_UInt32)('g') << 8 ) | (FT_UInt32)('5') ),
    FT_ENCODING_WANSUNG = ( ( (FT_UInt32)('w') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('n') << 8 ) | (FT_UInt32)('s') ),
    FT_ENCODING_JOHAB = ( ( (FT_UInt32)('j') << 24 ) | ( (FT_UInt32)('o') << 16 ) | ( (FT_UInt32)('h') << 8 ) | (FT_UInt32)('a') ),
    FT_ENCODING_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_SJIS = FT_ENCODING_SJIS,
    FT_ENCODING_MS_GB2312 = FT_ENCODING_PRC,
    FT_ENCODING_MS_BIG5 = FT_ENCODING_BIG5,
    FT_ENCODING_MS_WANSUNG = FT_ENCODING_WANSUNG,
    FT_ENCODING_MS_JOHAB = FT_ENCODING_JOHAB,
    FT_ENCODING_ADOBE_STANDARD = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('O') << 8 ) | (FT_UInt32)('B') ),
    FT_ENCODING_ADOBE_EXPERT = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('E') ),
    FT_ENCODING_ADOBE_CUSTOM = ( ( (FT_UInt32)('A') << 24 ) | ( (FT_UInt32)('D') << 16 ) | ( (FT_UInt32)('B') << 8 ) | (FT_UInt32)('C') ),
    FT_ENCODING_ADOBE_LATIN_1 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('1') ),
    FT_ENCODING_OLD_LATIN_2 = ( ( (FT_UInt32)('l') << 24 ) | ( (FT_UInt32)('a') << 16 ) | ( (FT_UInt32)('t') << 8 ) | (FT_UInt32)('2') ),
    FT_ENCODING_APPLE_ROMAN = ( ( (FT_UInt32)('a') << 24 ) | ( (FT_UInt32)('r') << 16 ) | ( (FT_UInt32)('m') << 8 ) | (FT_UInt32)('n') )
  } FT_Encoding;
typedef struct FT_CharMapRec_
{
  FT_Face face;          /* 0x000 */
  FT_Encoding encoding;  /* 0x008 */
  FT_UShort platform_id; /* 0x00C */
  FT_UShort encoding_id; /* 0x00E */
} FT_CharMapRec;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Long num_glyphs;            /* 0x010 */
  unsigned char  unk0x014[0x24]; /* 0x014 */
  FT_Int num_charmaps;           /* 0x038 */
  unsigned char  unk0x03C[0x4];  /* 0x03C */
  FT_CharMap* charmaps;          /* 0x040 */
  unsigned char  unk0x048[0x38]; /* 0x048 */
  FT_Size size;                  /* 0x080 */
  FT_CharMap charmap;            /* 0x088 */
  FT_Driver driver;              /* 0x090 */
  FT_Memory memory;              /* 0x098 */
  unsigned char  unk0x0A0[0x38]; /* 0x0A0 */
} FT_FaceRec;
typedef struct FT_SizeRec_
{
  FT_Face face;                  /* 0x000 */
  unsigned char  unk0x008[0x38]; /* 0x008 */
} FT_SizeRec;
typedef struct FT_Module_Class_
{
  unsigned char  unk0x000[0x38]; /* 0x000 */
} FT_Module_Class;
typedef struct FT_Driver_ClassRec_
{
  FT_Module_Class root;          /* 0x000 */
  unsigned char  unk0x038[0x70]; /* 0x038 */
} FT_Driver_ClassRec, *FT_Driver_Class;
typedef struct FT_CMapRec_* FT_CMap;
typedef const struct FT_CMap_ClassRec_* FT_CMap_Class;
typedef struct FT_CMapRec_
{
  FT_CharMapRec charmap; /* 0x000 */
  FT_CMap_Class clazz;   /* 0x010 */
} FT_CMapRec;
typedef FT_Error (*FT_CMap_InitFunc)( FT_CMap cmap, FT_Pointer init_data );
typedef void (*FT_CMap_DoneFunc)( FT_CMap cmap );
typedef struct FT_CMap_ClassRec_
{
  FT_ULong size;                 /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  FT_CMap_InitFunc init;         /* 0x008 */
  FT_CMap_DoneFunc done;         /* 0x010 */
  unsigned char  unk0x018[0x38]; /* 0x018 */
} FT_CMap_ClassRec;
typedef struct FT_ModuleRec_
{
  FT_Module_Class* clazz; /* 0x000 */
  FT_Library library;     /* 0x008 */
  FT_Memory memory;       /* 0x010 */
} FT_ModuleRec;
typedef struct FT_DriverRec_
{
  FT_ModuleRec root;             /* 0x000 */
  FT_Driver_Class clazz;         /* 0x018 */
  unsigned char  unk0x020[0x18]; /* 0x020 */
} FT_DriverRec;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;               /* 0x000 */
  unsigned char  unk0x008[0x158]; /* 0x008 */
} FT_LibraryRec;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_UShort numGlyphs;           /* 0x004 */
  unsigned char  unk0x006[0x1A]; /* 0x006 */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x98];  /* 0x0D8 */
  TT_MaxProfile max_profile;      /* 0x170 */
  unsigned char  unk0x190[0x100]; /* 0x190 */
  FT_Byte* cmap_table;            /* 0x290 */
  FT_ULong cmap_size;             /* 0x298 */
  unsigned char  unk0x29C[0x1F4]; /* 0x29C */
} TT_FaceRec;
typedef struct FT_ValidatorRec_ volatile* FT_Validator;
typedef enum FT_ValidationLevel_
  {
    FT_VALIDATE_DEFAULT = 0,
    FT_VALIDATE_TIGHT,
    FT_VALIDATE_PARANOID
  } FT_ValidationLevel;
typedef struct FT_ValidatorRec_
{
  jmp_buf jump_buffer;      /* 0x000 */
  const FT_Byte* base;      /* 0x100 */
  const FT_Byte* limit;     /* 0x108 */
  FT_ValidationLevel level; /* 0x110 */
  FT_Error error;           /* 0x114 */
} FT_ValidatorRec;
typedef struct TT_CMapRec_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
  FT_Int flags;                  /* 0x020 */
  unsigned char  unk0x024[0x4];  /* 0x024 */
} TT_CMapRec, *TT_CMap;
typedef const struct TT_CMap_ClassRec_* TT_CMap_Class;
typedef FT_Error (*TT_CMap_ValidateFunc)( FT_Byte* data, FT_Validator valid );
typedef struct TT_CMap_ClassRec_
{
  FT_CMap_ClassRec clazz;        /* 0x000 */
  FT_UInt format;                /* 0x050 */
  unsigned char  unk0x054[0x4];  /* 0x054 */
  TT_CMap_ValidateFunc validate; /* 0x058 */
  unsigned char  unk0x060[0x8];  /* 0x060 */
} TT_CMap_ClassRec;
typedef struct TT_ValidatorRec_
{
  FT_ValidatorRec validator;    /* 0x000 */
  FT_UInt num_glyphs;           /* 0x118 */
  unsigned char  unk0x11C[0x4]; /* 0x11C */
} TT_ValidatorRec, *TT_Validator;

extern const TT_CMap_Class tt_cmap_classes[];   // 0x000000014165FBD0

static __forceinline void ft_validator_init(FT_Validator valid, const FT_Byte* base, const FT_Byte* limit, FT_ValidationLevel level)
{
  valid->base  = base;
  valid->limit = limit;
  valid->level = level;
  valid->error = FT_Err_Ok;
}

static __forceinline FT_Pointer ft_mem_qalloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error = FT_Err_Ok;
  FT_Pointer  block = NULL;

  if ( size > 0 )
  {
    block = memory->alloc( memory, size );
    if ( !block )
      error = FT_Err_Out_Of_Memory;
  }
  else if ( size < 0 )
  {
    /* may help catch/prevent security issues */
    error = FT_Err_Invalid_Argument;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  /* Note that we now accept `item_size == 0' as a valid parameter, in
   * order to cover very weird cases where an ALLOC_MULT macro would be
   * called.
   */
  if ( cur_count < 0 || new_count < 0 || item_size < 0 )
  {
    /* may help catch/prevent nasty security issues */
    error = FT_Err_Invalid_Argument;
  }
  else if ( new_count == 0 || item_size == 0 )
  {
    ft_mem_free( memory, block );
    block = NULL;
  }
  else if ( new_count > FT_INT_MAX / item_size )
  {
    error = FT_Err_Array_Too_Large;
  }
  else if ( cur_count == 0 )
  {
    FT_ASSERT( !block );

    block = memory->alloc( memory, new_count * item_size );
    if ( block == NULL )
      error = FT_Err_Out_Of_Memory;
  }
  else
  {
    FT_Pointer  block2;
    FT_Long     cur_size = cur_count * item_size;
    FT_Long     new_size = new_count * item_size;

    block2 = memory->realloc( memory, cur_size, new_size, block );
    if ( !block2 )
      error = FT_Err_Out_Of_Memory;
    else
      block = block2;
  }

  *p_error = error;
  return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error)
{
  FT_Error  error = FT_Err_Ok;

  block = ft_mem_qrealloc( memory, item_size,
                           cur_count, new_count, block, &error );
  if ( !error && new_count > cur_count )
    FT_MEM_ZERO( (char*)block + cur_count * item_size,
                 ( new_count - cur_count ) * item_size );

  *p_error = error;
  return block;
}

static __forceinline void ft_cmap_done_internal(FT_CMap cmap)
{
  FT_CMap_Class  clazz  = cmap->clazz;
  FT_Face        face   = cmap->charmap.face;
  FT_Memory      memory = FT_FACE_MEMORY( face );

  if ( clazz->done )
    clazz->done( cmap );

  FT_FREE( cmap );
}

// FT_CMap_New
// 0x00000001409D8670
static __declspec(noinline) FT_Error sub_00000001409D8670(FT_CMap_Class clazz, FT_Pointer init_data, FT_CharMap charmap, FT_CMap *acmap)
{
  FT_Error   error = FT_Err_Ok;
  FT_Face    face;
  FT_Memory  memory;
  FT_CMap    cmap = NULL;

  if ( !clazz || !charmap || !charmap->face )
    return FT_Err_Invalid_Argument;

  face   = charmap->face;
  memory = FT_FACE_MEMORY( face );

  if ( !FT_ALLOC( cmap, clazz->size ) )
  {
    cmap->charmap = *charmap;
    cmap->clazz   = clazz;

    if ( clazz->init )
    {
      error = clazz->init( cmap, init_data );
      if ( error )
        goto Fail;
    }

    /* add it to our list of charmaps */
    if ( FT_RENEW_ARRAY( face->charmaps,
                         face->num_charmaps,
                         face->num_charmaps + 1 ) )
      goto Fail;

    face->charmaps[face->num_charmaps++] = (FT_CharMap)cmap;
  }

Exit:
  if ( acmap )
    *acmap = cmap;

  return error;

Fail:
  ft_cmap_done_internal( cmap );
  cmap = NULL;
  goto Exit;
}

// 0x00000001409EC000
FT_Error sub_00000001409EC000(TT_Face face)
{
  FT_Byte*           table = face->cmap_table;
  FT_Byte*           limit = table + face->cmap_size;
  FT_UInt volatile   num_cmaps;
  FT_Byte* volatile  p     = table;
  FT_Library         library = FT_FACE_LIBRARY( face );

  FT_UNUSED( library );

  if ( !p || p + 4 > limit )
    return FT_Err_Invalid_Table;

  /* only recognize format 0 */
  if ( TT_NEXT_USHORT( p ) != 0 )
  {
    FT_ERROR(( "sub_00000001409EC000:"
               " unsupported `cmap' table format = %d\n",
               TT_PEEK_USHORT( p - 2 ) ));
    return FT_Err_Invalid_Table;
  }

  num_cmaps = TT_NEXT_USHORT( p );

  for ( ; num_cmaps > 0 && p + 8 <= limit; num_cmaps-- )
  {
    FT_CharMapRec  charmap;
    FT_UInt32      offset;

    charmap.platform_id = TT_NEXT_USHORT( p );
    charmap.encoding_id = TT_NEXT_USHORT( p );
    charmap.face        = FT_FACE( face );
    charmap.encoding    = FT_ENCODING_NONE;  /* will be filled later */
    offset              = TT_NEXT_ULONG( p );

    if ( offset && offset <= face->cmap_size - 2 )
    {
      FT_Byte* volatile              cmap   = table + offset;
      volatile FT_UInt               format = TT_PEEK_USHORT( cmap );
      const TT_CMap_Class* volatile  pclazz = TT_CMAP_CLASSES_GET;
      TT_CMap_Class volatile         clazz;

      for ( ; *pclazz; pclazz++ )
      {
        clazz = *pclazz;
        if ( clazz->format == format )
        {
          volatile TT_ValidatorRec  valid;
          volatile FT_Error         error = FT_Err_Ok;

          ft_validator_init( FT_VALIDATOR( &valid ), cmap, limit,
                             FT_VALIDATE_DEFAULT );

          valid.num_glyphs = (FT_UInt)face->max_profile.numGlyphs;

          if ( ft_setjmp( FT_VALIDATOR( &valid )->jump_buffer) == 0 )
          {
            /* validate this cmap sub-table */
            error = clazz->validate( cmap, FT_VALIDATOR( &valid ) );
          }

          if ( !valid.validator.error )
          {
            FT_CMap  ttcmap;

            /* It might make sense to store the single variation         */
            /* selector cmap somewhere special.  But it would have to be */
            /* in the public FT_FaceRec, and we can't change that.       */

            if ( !sub_00000001409D8670( (FT_CMap_Class)clazz,
                               cmap, &charmap, &ttcmap ) )
            {
              /* it is simpler to directly set `flags' than adding */
              /* a parameter to sub_00000001409D8670                        */
              ((TT_CMap)ttcmap)->flags = (FT_Int)error;
            }
          }
          else
          {
            FT_TRACE0(( "sub_00000001409EC000:"
                        " broken cmap sub-table ignored\n" ));
          }
          break;
        }
      }

      if ( !*pclazz )
      {
        FT_TRACE0(( "sub_00000001409EC000:"
                    " unsupported cmap sub-table ignored\n" ));
      }
    }
  }

  return FT_Err_Ok;
}
