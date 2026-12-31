
// 0x140992BD0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140992BD0 {
struct Rect_140992BD0
{
    int nLeft;                                  // 0x00
    int nTop;                                   // 0x04
    int nRight;                                 // 0x08
    int nBottom;                                // 0x0C
};

struct Info_140992BD0
{
    char pad0x00[0x78];
    int nType;                                  // 0x78
};

struct Owner_140992BD0
{
    char pad0x00[0x90];
    Info_140992BD0* pInfo;                      // 0x90
};

struct State_140992BD0
{
    char pad0x00[0x371];
    bool b371;                                  // 0x371
    char pad0x372[0x04];
    bool b376;                                  // 0x376
};

struct Panel_140992BD0
{
    Owner_140992BD0* pOwner;                    // 0x00
    char pad0x08[0x30];
    int n38;                                    // 0x38
    char pad0x3C[0x08];
    int n44;                                    // 0x44
    int n48;                                    // 0x48
    int n4C;                                    // 0x4C
    char pad0x50[0x08];
    Rect_140992BD0 tRect;                       // 0x58
    char pad0x68[0x80];
    State_140992BD0* pState;                    // 0xE8
    char pad0xF0[0x18];
    int n108;                                   // 0x108
    int n10C;                                   // 0x10C
    Rect_140992BD0 tInner;                      // 0x110
};

// Lays out the panel rect and its inner margins (centred half-width offset for type-40 owners in the right state).
// 0x0000000140992BD0
static __declspec(noinline) void sub_0000000140992BD0(Panel_140992BD0* pPanel)
{
    bool bCentered = pPanel->pOwner->pInfo->nType == 40 && pPanel->pState && pPanel->pState->b371 && pPanel->pState->b376;
    pPanel->tRect.nLeft = pPanel->n38 - pPanel->n48;
    pPanel->tRect.nTop = 0;
    pPanel->tRect.nRight = pPanel->tRect.nLeft + pPanel->n4C;
    pPanel->tRect.nBottom = 0;
    int nOffset = bCentered ? pPanel->n4C / 2 : 0;
    pPanel->tInner.nTop = pPanel->n108 + pPanel->n44;
    pPanel->tInner.nBottom = pPanel->tInner.nTop - pPanel->n10C;
    pPanel->tInner.nLeft = nOffset;
    pPanel->tInner.nRight = nOffset;
}
}
// load_truetype_glyph from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/base/ftcalc.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
__forceinline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_TRACE2( varformat )  FT_TRACE( 2, varformat )
#define FT_IS_NAMED_INSTANCE( face ) \
          ( (face)->face_index & 0x7FFF0000L )
#define FT_FACE( x )          ( (FT_Face)(x) )
#define FT_FACE_FLAG_VARIATION         ( 1L << 15 )
#define FT_IS_VARIATION( face ) \
          ( (face)->face_flags & FT_FACE_FLAG_VARIATION )
#define TT_FACE_FLAG_VAR_HADVANCE  ( 1 << 1 )
#define TT_FACE_FLAG_VAR_VADVANCE  ( 1 << 4 )
#define NULL  0
#define ULONG_MAX 0xffffffffUL
#define FT_ULONG_MAX  ULONG_MAX
#define FT_UINT_TO_POINTER( x ) (void*)(unsigned __int64)(x)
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
#define FT_MEM_NEW( ptr )                        \
          FT_MEM_ALLOC( ptr, sizeof ( *(ptr) ) )
#define FT_NEW( ptr )  FT_MEM_SET_ERROR( FT_MEM_NEW( ptr ) )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_NEW_ARRAY( ptr, count )                              \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,            \
                                                 sizeof ( *(ptr) ), \
                                                 0,                 \
                                                 (FT_Long)(count),  \
                                                 NULL,              \
                                                 &error ) )
#define FT_NEW_ARRAY( ptr, count )                           \
          FT_MEM_SET_ERROR( FT_MEM_NEW_ARRAY( ptr, count ) )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define ARGS_ARE_XY_VALUES         0x0002
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_LOAD_NO_RECURSE                   ( 1L << 10 )
#define FALSE  0
#define USE_MY_METRICS             0x0200
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define IS_HINTED( flags )  ( ( flags & FT_LOAD_NO_HINTING ) == 0 )
#define WE_HAVE_INSTR              0x0100

enum
{
  FT_Err_Ok = 0,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Composite = 0x15,
  FT_Err_Invalid_Glyph_Index = 0x10,
  FT_Err_Invalid_Table = 8,
  FT_Err_Out_Of_Memory = 0x40
};

typedef signed short FT_Int16;
typedef unsigned int FT_UInt32;
typedef __int64 FT_Int64;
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
typedef struct FT_BBox_
{
  FT_Pos xMin, yMin; /* 0x000 */
  FT_Pos xMax, yMax; /* 0x008 */
} FT_BBox;
typedef struct FT_Outline_
{
  short n_contours;  /* 0x000 */
  short n_points;    /* 0x002 */
  FT_Vector* points; /* 0x008 */
  char* tags;        /* 0x010 */
  short* contours;   /* 0x018 */
  int flags;         /* 0x020 */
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
typedef unsigned char FT_Byte;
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
typedef struct FT_ListNodeRec_* FT_ListNode;
typedef struct FT_ListRec_* FT_List;
typedef struct FT_ListNodeRec_
{
  FT_ListNode prev; /* 0x000 */
  FT_ListNode next; /* 0x008 */
  void* data;       /* 0x010 */
} FT_ListNodeRec;
typedef struct FT_ListRec_
{
  FT_ListNode head; /* 0x000 */
  FT_ListNode tail; /* 0x008 */
} FT_ListRec;
typedef struct FT_Glyph_Metrics_
{
  unsigned char  unk0x000[0x20]; /* 0x000 */
} FT_Glyph_Metrics;
typedef struct FT_FaceRec_* FT_Face;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_GlyphSlotRec_* FT_GlyphSlot;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Long face_index;            /* 0x004 */
  FT_Long face_flags;            /* 0x008 */
  unsigned char  unk0x00C[0x4];  /* 0x00C */
  FT_Long num_glyphs;            /* 0x010 */
  unsigned char  unk0x014[0x44]; /* 0x014 */
  FT_BBox bbox;                  /* 0x058 */
  unsigned char  unk0x068[0x10]; /* 0x068 */
  FT_GlyphSlot glyph;            /* 0x078 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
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
typedef struct FT_SubGlyphRec_* FT_SubGlyph;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  FT_GlyphSlot next;             /* 0x010 */
  unsigned char  unk0x018[0x18]; /* 0x018 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  unsigned char  unk0x050[0x10]; /* 0x050 */
  FT_Glyph_Format format;        /* 0x060 */
  unsigned char  unk0x064[0x34]; /* 0x064 */
  FT_Outline outline;            /* 0x098 */
  FT_UInt num_subglyphs;         /* 0x0C0 */
  unsigned char  unk0x0C4[0x4];  /* 0x0C4 */
  FT_SubGlyph subglyphs;         /* 0x0C8 */
  unsigned char  unk0x0D0[0x28]; /* 0x0D0 */
} FT_GlyphSlotRec;
typedef struct FT_SubGlyphRec_
{
  FT_Int index;                  /* 0x000 */
  FT_UShort flags;               /* 0x004 */
  unsigned char  unk0x006[0x2];  /* 0x006 */
  FT_Int arg1;                   /* 0x008 */
  FT_Int arg2;                   /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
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
  FT_Memory memory;        /* 0x000 */
  FT_UInt max_points;      /* 0x008 */
  FT_UInt max_contours;    /* 0x00C */
  FT_UInt max_subglyphs;   /* 0x010 */
  FT_Bool use_extra;       /* 0x014 */
  FT_GlyphLoadRec base;    /* 0x018 */
  FT_GlyphLoadRec current; /* 0x060 */
  void* other;             /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x1E]; /* 0x000 */
  FT_UShort maxComponentDepth;   /* 0x01E */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_LoaderRec_* TT_Loader;
typedef FT_Error (*TT_Loader_StartGlyphFunc)( TT_Loader loader, FT_UInt glyph_index, FT_ULong offset, FT_UInt byte_count );
typedef FT_Error (*TT_Loader_ReadGlyphFunc)( TT_Loader loader );
typedef void (*TT_Loader_EndGlyphFunc)( TT_Loader loader );
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                              /* 0x000 */
  unsigned char  unk0x0D8[0x98];                /* 0x0D8 */
  TT_MaxProfile max_profile;                    /* 0x170 */
  unsigned char  unk0x190[0x118];               /* 0x190 */
  TT_Loader_StartGlyphFunc access_glyph_frame;  /* 0x2A8 */
  TT_Loader_EndGlyphFunc forget_glyph_frame;    /* 0x2B0 */
  TT_Loader_ReadGlyphFunc read_glyph_header;    /* 0x2B8 */
  TT_Loader_ReadGlyphFunc read_simple_glyph;    /* 0x2C0 */
  TT_Loader_ReadGlyphFunc read_composite_glyph; /* 0x2C8 */
  unsigned char  unk0x2D0[0xF4];                /* 0x2D0 */
  FT_ULong glyf_offset;                         /* 0x3C4 */
  unsigned char  unk0x3C8[0x10];                /* 0x3C8 */
  FT_UInt32 variation_support;                  /* 0x3D8 */
  unsigned char  unk0x3DC[0xB4];                /* 0x3DC */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  FT_Memory memory;              /* 0x000 */
  unsigned char  unk0x008[0x4];  /* 0x008 */
  FT_UShort n_points;            /* 0x00C */
  FT_Short n_contours;           /* 0x00E */
  unsigned char  unk0x010[0x18]; /* 0x010 */
  FT_Byte* tags;                 /* 0x028 */
  FT_UShort* contours;           /* 0x030 */
  unsigned char  unk0x038[0x8];  /* 0x038 */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_LoaderRec_
{
  TT_Face face;                  /* 0x000 */
  TT_Size size;                  /* 0x008 */
  FT_GlyphSlot glyph;            /* 0x010 */
  FT_GlyphLoader gloader;        /* 0x018 */
  FT_ULong load_flags;           /* 0x020 */
  FT_UInt glyph_index;           /* 0x024 */
  FT_Stream stream;              /* 0x028 */
  FT_Int byte_len;               /* 0x030 */
  FT_Short n_contours;           /* 0x034 */
  unsigned char  unk0x036[0x2];  /* 0x036 */
  FT_BBox bbox;                  /* 0x038 */
  unsigned char  unk0x048[0x8];  /* 0x048 */
  FT_Int linear;                 /* 0x050 */
  unsigned char  unk0x054[0x4];  /* 0x054 */
  FT_Vector pp1;                 /* 0x058 */
  FT_Vector pp2;                 /* 0x060 */
  TT_GlyphZoneRec base;          /* 0x068 */
  unsigned char  unk0x0A8[0x50]; /* 0x0A8 */
  FT_ULong ins_pos;              /* 0x0F8 */
  unsigned char  unk0x0FC[0x10]; /* 0x0FC */
  FT_Int vadvance;               /* 0x10C */
  FT_Vector pp3;                 /* 0x110 */
  FT_Vector pp4;                 /* 0x118 */
  unsigned char  unk0x120[0x10]; /* 0x120 */
  FT_ListRec composites;         /* 0x130 */
} TT_LoaderRec;
typedef struct TT_SizeRec_
{
  FT_SizeRec root;                /* 0x000 */
  FT_Size_Metrics* metrics;       /* 0x040 */
  unsigned char  unk0x048[0x158]; /* 0x048 */
} TT_SizeRec;

// FT_GlyphLoader_Add
void sub_00000001409635E0(FT_GlyphLoader loader);   // 0x00000001409635E0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// tt_get_metrics
FT_Error sub_0000000140991690(TT_Loader loader, FT_UInt glyph_index);   // 0x0000000140991690
// iblis: differs FreeType prototype; this unit spells the record types its own way
// TT_Process_Simple_Glyph
FT_Error sub_0000000140992460(TT_Loader loader);   // 0x0000000140992460
// iblis: differs FreeType prototype; this unit spells the record types its own way
// TT_Process_Composite_Component
FT_Error sub_00000001409926E0(TT_Loader loader, FT_SubGlyph subglyph, FT_UInt start_point, FT_UInt num_base_points);   // 0x00000001409926E0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// TT_Process_Composite_Glyph
FT_Error sub_00000001409928E0(TT_Loader loader, FT_UInt start_point, FT_UInt start_contour);   // 0x00000001409928E0
// tt_loader_set_pp
__forceinline void call_140992BD0(TT_Loader a0) { callee_140992BD0::sub_0000000140992BD0((callee_140992BD0::Panel_140992BD0*)a0); }
FT_Error sub_0000000140992C70(TT_Loader loader, FT_UInt glyph_index, FT_UInt recurse_count, FT_Bool header_only);   // 0x0000000140992C70
// TT_Vary_Apply_Glyph_Deltas
FT_Error sub_00000001409991C0(TT_Face face, FT_UInt glyph_index, FT_Outline* outline, FT_UInt n_points);   // 0x00000001409991C0
// iblis: differs FreeType prototype; this unit spells the record types its own way
// tt_face_get_location
FT_ULong sub_00000001409A1620(TT_Face face, FT_UInt gindex, FT_UInt *asize);   // 0x00000001409A1620
// iblis: differs FreeType prototype; this unit spells the record types its own way

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline FT_ListNode ft_list_get_node_at(FT_List list, FT_UInt idx)
{
  FT_ListNode  cur;

  if ( !list )
    return NULL;

  for ( cur = list->head; cur; cur = cur->next )
  {
    if ( !idx )
      return cur;

    idx--;
  }

  return NULL;
}

static __forceinline FT_ListNode FT_List_Find(FT_List list, void* data)
{
  FT_ListNode  cur;

  if ( !list )
    return NULL;

  cur = list->head;
  while ( cur )
  {
    if ( cur->data == data )
      return cur;

    cur = cur->next;
  }

  return NULL;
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

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error);

static __forceinline FT_Pointer ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error *p_error)
{
  FT_Error    error;
  FT_Pointer  block = ft_mem_qalloc( memory, size, &error );

  if ( !error && size > 0 )
    FT_MEM_ZERO( block, size );

  *p_error = error;
  return block;
}

static __forceinline void FT_List_Add(FT_List list, FT_ListNode node)
{
  FT_ListNode  before;

  if ( !list || !node )
    return;

  before = list->tail;

  node->next = NULL;
  node->prev = before;

  if ( before )
    before->next = node;
  else
    list->head = node;

  list->tail = node;
}

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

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

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error *p_error);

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

// 0x0000000140992C70
FT_Error sub_0000000140992C70(TT_Loader loader, FT_UInt glyph_index, FT_UInt recurse_count, FT_Bool header_only)
{
  FT_Error        error        = FT_Err_Ok;
  FT_Fixed        x_scale, y_scale;
  FT_ULong        offset;
  TT_Face         face         = loader->face;
  FT_GlyphLoader  gloader      = loader->gloader;
  FT_Bool         opened_frame = 0;

  /* some fonts have an incorrect value of `maxComponentDepth' */
  if ( recurse_count > face->max_profile.maxComponentDepth )
  {
    FT_TRACE1(( "sub_0000000140992C70: maxComponentDepth set to %d\n",
                recurse_count ));
    face->max_profile.maxComponentDepth = (FT_UShort)recurse_count;
  }

  /* check glyph index */
  if ( glyph_index >= (FT_UInt)face->root.num_glyphs )
  {
    error = FT_Err_Invalid_Glyph_Index;
    goto Exit;
  }

  loader->glyph_index = glyph_index;

  if ( ( loader->load_flags & FT_LOAD_NO_SCALE ) == 0 )
  {
    x_scale = loader->size->metrics->x_scale;
    y_scale = loader->size->metrics->y_scale;
  }
  else
  {
    x_scale = 0x10000L;
    y_scale = 0x10000L;
  }

  /* Set `offset' to the start of the glyph relative to the start of */
  /* the `glyf' table, and `byte_len' to the length of the glyph in  */
  /* bytes.                                                          */

    offset = sub_00000001409A1620( face, glyph_index,
                                   (FT_UInt*)&loader->byte_len );

  if ( loader->byte_len > 0 )
  {
    if ( !face->glyf_offset )
    {
      FT_TRACE2(( "no `glyf' table but non-zero `loca' entry\n" ));
      error = FT_Err_Invalid_Table;
      goto Exit;
    }

    error = face->access_glyph_frame( loader, glyph_index,
                                      face->glyf_offset + offset,
                                      (FT_UInt)loader->byte_len );
    if ( error )
      goto Exit;

    opened_frame = 1;

    /* read glyph header first */
    error = face->read_glyph_header( loader );
    if ( error )
      goto Exit;

    /* the metrics must be computed after loading the glyph header */
    /* since we need the glyph's `yMax' value in case the vertical */
    /* metrics must be emulated                                    */
    error = sub_0000000140991690( loader, glyph_index );
    if ( error )
      goto Exit;

    if ( header_only )
      goto Exit;
  }

  if ( loader->byte_len == 0 || loader->n_contours == 0 )
  {
    loader->bbox.xMin = 0;
    loader->bbox.xMax = 0;
    loader->bbox.yMin = 0;
    loader->bbox.yMax = 0;

    error = sub_0000000140991690( loader, glyph_index );
    if ( error )
      goto Exit;

    if ( header_only )
      goto Exit;

    /* must initialize points before (possibly) overriding */
    /* glyph metrics from the incremental interface        */
    call_140992BD0( loader );

    if ( FT_IS_NAMED_INSTANCE( FT_FACE( face ) ) ||
         FT_IS_VARIATION( FT_FACE( face ) )      )
    {
      /* a small outline structure with four elements for */
      /* communication with `sub_00000001409991C0'  */
      FT_Vector   points[4];
      char        tags[4]     = { 1, 1, 1, 1 };
      short       contours[4] = { 0, 1, 2, 3 };
      FT_Outline  outline;

      points[0].x = loader->pp1.x;
      points[0].y = loader->pp1.y;
      points[1].x = loader->pp2.x;
      points[1].y = loader->pp2.y;

      points[2].x = loader->pp3.x;
      points[2].y = loader->pp3.y;
      points[3].x = loader->pp4.x;
      points[3].y = loader->pp4.y;

      outline.n_points   = 4;
      outline.n_contours = 4;
      outline.points     = points;
      outline.tags       = tags;
      outline.contours   = contours;

      /* this must be done before scaling */
      error = sub_00000001409991C0( loader->face,
                                          glyph_index,
                                          &outline,
                                          (FT_UInt)outline.n_points );
      if ( error )
        goto Exit;

      loader->pp1.x = points[0].x;
      loader->pp1.y = points[0].y;
      loader->pp2.x = points[1].x;
      loader->pp2.y = points[1].y;

      loader->pp3.x = points[2].x;
      loader->pp3.y = points[2].y;
      loader->pp4.x = points[3].x;
      loader->pp4.y = points[3].y;

      /* recalculate linear horizontal and vertical advances */
      /* if we don't have HVAR and VVAR, respectively        */
      if ( !( loader->face->variation_support & TT_FACE_FLAG_VAR_HADVANCE ) )
        loader->linear = loader->pp2.x - loader->pp1.x;
      if ( !( loader->face->variation_support & TT_FACE_FLAG_VAR_VADVANCE ) )
        loader->vadvance = loader->pp4.x - loader->pp3.x;
    }

    /* scale phantom points, if necessary; */
    /* they get rounded in `TT_Hint_Glyph' */
    if ( ( loader->load_flags & FT_LOAD_NO_SCALE ) == 0 )
    {
      loader->pp1.x = FT_MulFix( loader->pp1.x, x_scale );
      loader->pp2.x = FT_MulFix( loader->pp2.x, x_scale );
      /* pp1.y and pp2.y are always zero */

      loader->pp3.x = FT_MulFix( loader->pp3.x, x_scale );
      loader->pp3.y = FT_MulFix( loader->pp3.y, y_scale );
      loader->pp4.x = FT_MulFix( loader->pp4.x, x_scale );
      loader->pp4.y = FT_MulFix( loader->pp4.y, y_scale );
    }

    error = FT_Err_Ok;
    goto Exit;
  }

  /* must initialize phantom points before (possibly) overriding */
  /* glyph metrics from the incremental interface                */
  call_140992BD0( loader );

  /***********************************************************************/
  /***********************************************************************/
  /***********************************************************************/

  /* if it is a simple glyph, load it */

  if ( loader->n_contours > 0 )
  {
    error = face->read_simple_glyph( loader );
    if ( error )
      goto Exit;

    /* all data have been read */
    face->forget_glyph_frame( loader );
    opened_frame = 0;

    error = sub_0000000140992460( loader );
    if ( error )
      goto Exit;

    sub_00000001409635E0( gloader );
  }

  /***********************************************************************/
  /***********************************************************************/
  /***********************************************************************/

  /* otherwise, load a composite! */
  else if ( loader->n_contours < 0 )
  {
    FT_Memory  memory = face->root.memory;

    FT_UInt   start_point;
    FT_UInt   start_contour;
    FT_ULong  ins_pos;  /* position of composite instructions, if any */

    FT_ListNode  node, node2;

    /* normalize the `n_contours' value */
    loader->n_contours = -1;

    /*
     * We store the glyph index directly in the `node->data' pointer,
     * following the glib solution (cf. macro `GUINT_TO_POINTER') with a
     * double cast to make this portable.  Note, however, that this needs
     * pointers with a width of at least 32 bits.
     */

    /* clear the nodes filled by sibling chains */
    node = ft_list_get_node_at( &loader->composites, recurse_count );
    for ( node2 = node; node2; node2 = node2->next )
      node2->data = (void*)FT_ULONG_MAX;

    /* check whether we already have a composite glyph with this index */
    if ( FT_List_Find( &loader->composites,
                       FT_UINT_TO_POINTER( glyph_index ) ) )
    {
      FT_TRACE1(( "TT_Load_Composite_Glyph:"
                  " infinite recursion detected\n" ));
      error = FT_Err_Invalid_Composite;
      goto Exit;
    }

    else if ( node )
      node->data = FT_UINT_TO_POINTER( glyph_index );

    else
    {
      if ( FT_NEW( node ) )
        goto Exit;
      node->data = FT_UINT_TO_POINTER( glyph_index );
      FT_List_Add( &loader->composites, node );
    }

    start_point   = (FT_UInt)gloader->base.outline.n_points;
    start_contour = (FT_UInt)gloader->base.outline.n_contours;

    /* for each subglyph, read composite header */
    error = face->read_composite_glyph( loader );
    if ( error )
      goto Exit;

    /* store the offset of instructions */
    ins_pos = loader->ins_pos;

    /* all data we need are read */
    face->forget_glyph_frame( loader );
    opened_frame = 0;

    if ( FT_IS_NAMED_INSTANCE( FT_FACE( face ) ) ||
         FT_IS_VARIATION( FT_FACE( face ) )      )
    {
      short        i, limit;
      FT_SubGlyph  subglyph;

      FT_Outline  outline;
      FT_Vector*  points   = NULL;
      // non-original: an empty loop that leaves no code; it settles the order of base and index in one byte store
      if (points) { for (int nOnce = 1; nOnce; --nOnce) { } }
      char*       tags     = NULL;
      short*      contours = NULL;

      limit = (short)gloader->current.num_subglyphs;

      /* construct an outline structure for              */
      /* communication with `sub_00000001409991C0' */
      outline.n_points   = (short)( gloader->current.num_subglyphs + 4 );
      outline.n_contours = outline.n_points;

      outline.points   = NULL;
      outline.tags     = NULL;
      outline.contours = NULL;

      if ( FT_NEW_ARRAY( points, outline.n_points )   ||
           FT_NEW_ARRAY( tags, outline.n_points )     ||
           FT_NEW_ARRAY( contours, outline.n_points ) )
        goto Exit1;

      subglyph = gloader->current.subglyphs;

      for ( i = 0; i < limit; i++, subglyph++ )
      {
        /* applying deltas for anchor points doesn't make sense, */
        /* but we don't have to specially check this since       */
        /* unused delta values are zero anyways                  */
        points[i].x = subglyph->arg1;
        points[i].y = subglyph->arg2;
        tags[i]     = 1;
        contours[i] = i;
      }

      points[i].x = loader->pp1.x;
      points[i].y = loader->pp1.y;
      tags[i]     = 1;
      contours[i] = i;

      i++;
      points[i].x = loader->pp2.x;
      points[i].y = loader->pp2.y;
      tags[i]     = 1;
      contours[i] = i;

      i++;
      points[i].x = loader->pp3.x;
      points[i].y = loader->pp3.y;
      tags[i]     = 1;
      contours[i] = i;

      i++;
      points[i].x = loader->pp4.x;
      points[i].y = loader->pp4.y;
      tags[i]     = 1;
      contours[i] = i;

      outline.points   = points;
      outline.tags     = tags;
      outline.contours = contours;

      /* this call provides additional offsets */
      /* for each component's translation      */
      if ( FT_SET_ERROR( sub_00000001409991C0(
                           face,
                           glyph_index,
                           &outline,
                           (FT_UInt)outline.n_points ) ) )
        goto Exit1;

      subglyph = gloader->current.subglyphs;

      for ( i = 0; i < limit; i++, subglyph++ )
      {
        if ( subglyph->flags & ARGS_ARE_XY_VALUES )
        {
          subglyph->arg1 = (FT_Int16)points[i].x;
          subglyph->arg2 = (FT_Int16)points[i].y;
        }
      }

      loader->pp1.x = points[i + 0].x;
      loader->pp1.y = points[i + 0].y;
      loader->pp2.x = points[i + 1].x;
      loader->pp2.y = points[i + 1].y;

      loader->pp3.x = points[i + 2].x;
      loader->pp3.y = points[i + 2].y;
      loader->pp4.x = points[i + 3].x;
      loader->pp4.y = points[i + 3].y;

      /* recalculate linear horizontal and vertical advances */
      /* if we don't have HVAR and VVAR, respectively        */
      if ( !( face->variation_support & TT_FACE_FLAG_VAR_HADVANCE ) )
        loader->linear = loader->pp2.x - loader->pp1.x;
      if ( !( face->variation_support & TT_FACE_FLAG_VAR_VADVANCE ) )
        loader->vadvance = loader->pp4.x - loader->pp3.x;

    Exit1:
      FT_FREE( outline.points );
      FT_FREE( outline.tags );
      FT_FREE( outline.contours );

      if ( error )
        goto Exit;
    }

    /* scale phantom points, if necessary; */
    /* they get rounded in `TT_Hint_Glyph' */
    if ( ( loader->load_flags & FT_LOAD_NO_SCALE ) == 0 )
    {
      loader->pp1.x = FT_MulFix( loader->pp1.x, x_scale );
      loader->pp2.x = FT_MulFix( loader->pp2.x, x_scale );
      /* pp1.y and pp2.y are always zero */

      loader->pp3.x = FT_MulFix( loader->pp3.x, x_scale );
      loader->pp3.y = FT_MulFix( loader->pp3.y, y_scale );
      loader->pp4.x = FT_MulFix( loader->pp4.x, x_scale );
      loader->pp4.y = FT_MulFix( loader->pp4.y, y_scale );
    }

    /* if the flag FT_LOAD_NO_RECURSE is set, we return the subglyph */
    /* `as is' in the glyph slot (the client application will be     */
    /* responsible for interpreting these data)...                   */
    if ( loader->load_flags & FT_LOAD_NO_RECURSE )
    {
      sub_00000001409635E0( gloader );
      loader->glyph->format = FT_GLYPH_FORMAT_COMPOSITE;

      goto Exit;
    }

    /*********************************************************************/
    /*********************************************************************/
    /*********************************************************************/

    {
      FT_UInt      n, num_base_points;
      FT_SubGlyph  subglyph       = NULL;

      FT_UInt      num_points     = start_point;
      FT_UInt      num_subglyphs  = gloader->current.num_subglyphs;
      FT_UInt      num_base_subgs = gloader->base.num_subglyphs;

      FT_Stream    old_stream     = loader->stream;
      FT_Int       old_byte_len   = loader->byte_len;

      sub_00000001409635E0( gloader );

      /* read each subglyph independently */
      for ( n = 0; n < num_subglyphs; n++ )
      {
        FT_Vector  pp[4];

        FT_Int  linear_hadvance;
        FT_Int  linear_vadvance;

        /* Each time we call sub_0000000140992C70 in this loop, the   */
        /* value of `gloader.base.subglyphs' can change due to table */
        /* reallocations.  We thus need to recompute the subglyph    */
        /* pointer on each iteration.                                */
        subglyph = gloader->base.subglyphs + num_base_subgs + n;

        pp[0] = loader->pp1;
        pp[1] = loader->pp2;
        pp[2] = loader->pp3;
        pp[3] = loader->pp4;

        linear_hadvance = loader->linear;
        linear_vadvance = loader->vadvance;

        num_base_points = (FT_UInt)gloader->base.outline.n_points;

        error = sub_0000000140992C70( loader,
                                     (FT_UInt)subglyph->index,
                                     recurse_count + 1,
                                     FALSE );
        if ( error )
          goto Exit;

        /* restore subglyph pointer */
        subglyph = gloader->base.subglyphs + num_base_subgs + n;

        /* restore phantom points if necessary */
        if ( !( subglyph->flags & USE_MY_METRICS ) )
        {
          loader->pp1 = pp[0];
          loader->pp2 = pp[1];
          loader->pp3 = pp[2];
          loader->pp4 = pp[3];

          loader->linear   = linear_hadvance;
          loader->vadvance = linear_vadvance;
        }

        num_points = (FT_UInt)gloader->base.outline.n_points;

        if ( num_points == num_base_points )
          continue;

        /* gloader->base.outline consists of three parts:               */
        /* 0 -(1)-> start_point -(2)-> num_base_points -(3)-> n_points. */
        /*                                                              */
        /* (1): exists from the beginning                               */
        /* (2): components that have been loaded so far                 */
        /* (3): the newly loaded component                              */
        error = sub_00000001409926E0( loader,
                                                subglyph,
                                                start_point,
                                                num_base_points );
        if ( error )
          goto Exit;
      }

      loader->stream   = old_stream;
      loader->byte_len = old_byte_len;

      /* process the glyph */
      loader->ins_pos = ins_pos;
      if ( IS_HINTED( loader->load_flags ) &&
           subglyph->flags & WE_HAVE_INSTR &&
           num_points > start_point )
      {
        error = sub_00000001409928E0( loader,
                                            start_point,
                                            start_contour );
        if ( error )
          goto Exit;
      }
    }
  }

  /***********************************************************************/
  /***********************************************************************/
  /***********************************************************************/

Exit:

  if ( opened_frame )
    face->forget_glyph_frame( loader );

  return error;
}
