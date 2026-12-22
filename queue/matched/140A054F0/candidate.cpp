// TT_Process_Composite_Glyph from the published source of FreeType 2.9.1 (src/truetype/ttgload.c, src/base/ftstream.c, src/base/ftutil.c, src/truetype/ttinterp.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FT_GLYPHLOADER_CHECK_P( _loader, _count )       \
  ( (_count) == 0                                    || \
    ( (FT_UInt)(_loader)->base.outline.n_points    +    \
      (FT_UInt)(_loader)->current.outline.n_points +    \
      (FT_UInt)(_count) ) <= (_loader)->max_points   )
#define FT_GLYPHLOADER_CHECK_C( _loader, _count )         \
  ( (_count) == 0                                      || \
    ( (FT_UInt)(_loader)->base.outline.n_contours    +    \
      (FT_UInt)(_loader)->current.outline.n_contours +    \
      (FT_UInt)(_count) ) <= (_loader)->max_contours   )
#define FT_GLYPHLOADER_CHECK_POINTS( _loader, _points, _contours ) \
  ( ( FT_GLYPHLOADER_CHECK_P( _loader, _points )   &&              \
      FT_GLYPHLOADER_CHECK_C( _loader, _contours ) )               \
    ? 0                                                            \
    : sub_00000001409D5B90( (_loader),                       \
                                  (FT_UInt)(_points),              \
                                  (FT_UInt)(_contours) ) )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_READ_MACRO( func, type, var )        \
          ( var = (type)func( stream, &error ), \
            error != FT_Err_Ok )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_READ_USHORT( var )     FT_READ_MACRO( FT_Stream_ReadUShort, FT_UShort, var )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
#define FT_MEM_REALLOC( ptr, cursz, newsz )                        \
          FT_ASSIGNP_INNER( ptr, ft_mem_realloc( memory,           \
                                                 1,                \
                                                 (FT_Long)(cursz), \
                                                 (FT_Long)(newsz), \
                                                 (ptr),            \
                                                 &error ) )
#define FT_REALLOC( ptr, cursz, newsz )                           \
          FT_MEM_SET_ERROR( FT_MEM_REALLOC( ptr, cursz, newsz ) )
#define FT_STREAM_READ( buffer, count )                       \
          FT_SET_ERROR( FT_Stream_Read( stream,               \
                                        (FT_Byte*)(buffer),   \
                                        (FT_ULong)(count) ) )
#define FT_CURVE_TAG_TOUCH_X       8
#define FT_CURVE_TAG_TOUCH_Y      16
#define FT_CURVE_TAG_TOUCH_BOTH    ( FT_CURVE_TAG_TOUCH_X | \
                                     FT_CURVE_TAG_TOUCH_Y )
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

enum
{
  FT_Err_Ok = 0,
  tt_coderange_glyph = 3,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Out_Of_Memory = 0x40,
  FT_Err_Too_Many_Hints = 0x16
};

typedef unsigned __int64 size_t;
typedef unsigned short FT_UInt16;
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
typedef unsigned long (*FT_Stream_IoFunc)( FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count );
typedef struct FT_StreamRec_
{
  unsigned char* base;           /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Stream_IoFunc read;         /* 0x020 */
  unsigned char  unk0x028[0x8];  /* 0x028 */
  FT_Memory memory;              /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_StreamRec;
typedef signed long FT_Pos;
typedef struct FT_Vector_
{
  FT_Pos x; /* 0x000 */
  FT_Pos y; /* 0x004 */
} FT_Vector;
typedef struct FT_Outline_
{
  short n_contours;             /* 0x000 */
  short n_points;               /* 0x002 */
  unsigned char  unk0x004[0x4]; /* 0x004 */
  FT_Vector* points;            /* 0x008 */
  char* tags;                   /* 0x010 */
  short* contours;              /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} FT_Outline;
typedef unsigned char FT_Bool;
typedef unsigned char FT_Byte;
typedef signed short FT_Short;
typedef unsigned short FT_UShort;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef signed short FT_F2Dot14;
typedef signed long FT_Fixed;
typedef int FT_Error;
typedef void* FT_Pointer;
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
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x20]; /* 0x010 */
  FT_Glyph_Metrics metrics;      /* 0x030 */
  unsigned char  unk0x050[0x48]; /* 0x050 */
  FT_Outline outline;            /* 0x098 */
  unsigned char  unk0x0C0[0x10]; /* 0x0C0 */
  void* control_data;            /* 0x0D0 */
  long control_len;              /* 0x0D8 */
  unsigned char  unk0x0DC[0x1C]; /* 0x0DC */
} FT_GlyphSlotRec;
typedef struct FT_GlyphLoadRec_
{
  FT_Outline outline;            /* 0x000 */
  FT_Vector* extra_points;       /* 0x028 */
  FT_Vector* extra_points2;      /* 0x030 */
  unsigned char  unk0x038[0x10]; /* 0x038 */
} FT_GlyphLoadRec, *FT_GlyphLoad;
typedef struct FT_GlyphLoaderRec_
{
  FT_Memory memory;             /* 0x000 */
  FT_UInt max_points;           /* 0x008 */
  FT_UInt max_contours;         /* 0x00C */
  unsigned char  unk0x010[0x8]; /* 0x010 */
  FT_GlyphLoadRec base;         /* 0x018 */
  FT_GlyphLoadRec current;      /* 0x060 */
  unsigned char  unk0x0A8[0x8]; /* 0x0A8 */
} FT_GlyphLoaderRec, *FT_GlyphLoader;
typedef struct FT_DriverRec_  FT_DriverRec;
typedef struct TT_MaxProfile_
{
  unsigned char  unk0x000[0x1A];   /* 0x000 */
  FT_UShort maxSizeOfInstructions; /* 0x01A */
  unsigned char  unk0x01C[0x4];    /* 0x01C */
} TT_MaxProfile;
typedef struct TT_FaceRec_* TT_Face;
typedef FT_Error (*TT_Interpreter)( void* exec_context );
typedef struct TT_LoaderRec_* TT_Loader;
typedef struct TT_FaceRec_
{
  unsigned char  unk0x000[0x170]; /* 0x000 */
  TT_MaxProfile max_profile;      /* 0x170 */
  unsigned char  unk0x190[0x210]; /* 0x190 */
  TT_Interpreter interpreter;     /* 0x3A0 */
  unsigned char  unk0x3A8[0xE8];  /* 0x3A8 */
} TT_FaceRec;
typedef struct TT_GlyphZoneRec_
{
  FT_Memory memory;             /* 0x000 */
  FT_UShort max_points;         /* 0x008 */
  FT_Short max_contours;        /* 0x00A */
  FT_UShort n_points;           /* 0x00C */
  FT_Short n_contours;          /* 0x00E */
  FT_Vector* org;               /* 0x010 */
  FT_Vector* cur;               /* 0x018 */
  FT_Vector* orus;              /* 0x020 */
  FT_Byte* tags;                /* 0x028 */
  FT_UShort* contours;          /* 0x030 */
  FT_UShort first_point;        /* 0x038 */
  unsigned char  unk0x03A[0x6]; /* 0x03A */
} TT_GlyphZoneRec, *TT_GlyphZone;
typedef struct TT_ExecContextRec_* TT_ExecContext;
typedef struct TT_SizeRec_* TT_Size;
typedef struct TT_LoaderRec_
{
  TT_Face face;                  /* 0x000 */
  TT_Size size;                  /* 0x008 */
  FT_GlyphSlot glyph;            /* 0x010 */
  FT_GlyphLoader gloader;        /* 0x018 */
  unsigned char  unk0x020[0x8];  /* 0x020 */
  FT_Stream stream;              /* 0x028 */
  FT_Int byte_len;               /* 0x030 */
  FT_Short n_contours;           /* 0x034 */
  unsigned char  unk0x036[0x22]; /* 0x036 */
  FT_Vector pp1;                 /* 0x058 */
  FT_Vector pp2;                 /* 0x060 */
  TT_GlyphZoneRec base;          /* 0x068 */
  TT_GlyphZoneRec zone;          /* 0x0A8 */
  TT_ExecContext exec;           /* 0x0E8 */
  unsigned char  unk0x0F0[0x8];  /* 0x0F0 */
  FT_ULong ins_pos;              /* 0x0F8 */
  unsigned char  unk0x0FC[0x14]; /* 0x0FC */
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
  FT_Memory memory;                             /* 0x010 */
  unsigned char  unk0x018[0x4];                 /* 0x018 */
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
  unsigned char  unk0x218[0x18];                /* 0x218 */
  FT_UInt glyphSize;                            /* 0x230 */
  unsigned char  unk0x234[0x4];                 /* 0x234 */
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

// FT_GlyphLoader_CheckPoints
FT_Error sub_00000001409D5B90(FT_GlyphLoader loader, FT_UInt n_points, FT_UInt n_contours);   // 0x00000001409D5B90
// iblis: differs FreeType 2.9 declares it with these types; the ABI is the same
// FT_Stream_ReadAt
FT_Error sub_00000001409D9670(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x00000001409D9670
// iblis: differs FreeType prototype; this unit spells the record types its own way
// memset
void* memset(void*, int, size_t);   // 0x0000000141571240
// memcpy
void* memcpy(void*, const void*, size_t);   // 0x00000001415714E0

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
  FT_Error  error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {

      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  /* note that seeking to the first position after the file is valid */
  else if ( pos > stream->size )
  {

    error = FT_Err_Invalid_Stream_Operation;
  }

  if ( !error )
    stream->pos = pos;

  return error;
}

static __forceinline FT_UShort FT_Stream_ReadUShort(FT_Stream stream, FT_Error* error)
{
  FT_Byte    reads[2];
  FT_Byte*   p      = 0;
  FT_UShort  result = 0;

  *error = FT_Err_Ok;

  if ( stream->pos + 1 < stream->size )
  {
    if ( stream->read )
    {
      if ( stream->read( stream, stream->pos, reads, 2L ) != 2L )
        goto Fail;

      p = reads;
    }
    else
      p = stream->base + stream->pos;

    if ( p )
      result = FT_NEXT_USHORT( p );
  }
  else
    goto Fail;

  stream->pos += 2;

  return result;

Fail:
  *error = FT_Err_Invalid_Stream_Operation;

  return 0;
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

// Update_Max
// 0x0000000140A0CEA0
static __declspec(noinline) FT_Error sub_0000000140A0CEA0(FT_Memory memory, FT_ULong* size, FT_ULong multiplier, void* _pbuff, FT_ULong new_max)
{
  FT_Error  error;
  void**    pbuff = (void**)_pbuff;

  if ( *size < new_max )
  {
    if ( FT_REALLOC( *pbuff, *size * multiplier, new_max * multiplier ) )
      return error;
    *size = new_max;
  }

  return FT_Err_Ok;
}

static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
  return sub_00000001409D9670( stream, stream->pos, buffer, count );
}

static __forceinline void tt_prepare_zone(TT_GlyphZone zone, FT_GlyphLoad load, FT_UInt start_point, FT_UInt start_contour)
{
  zone->n_points    = (FT_UShort)load->outline.n_points -
                        (FT_UShort)start_point;
  zone->n_contours  = load->outline.n_contours -
                        (FT_Short)start_contour;
  zone->org         = load->extra_points + start_point;
  zone->cur         = load->outline.points + start_point;
  zone->orus        = load->extra_points2 + start_point;
  zone->tags        = (FT_Byte*)load->outline.tags + start_point;
  zone->contours    = (FT_UShort*)load->outline.contours + start_contour;
  zone->first_point = (FT_UShort)start_point;
}

static __forceinline void TT_Set_CodeRange(TT_ExecContext exec, FT_Int range, void* base, FT_Long length)
{

  exec->codeRangeTable[range - 1].base = (FT_Byte*)base;
  exec->codeRangeTable[range - 1].size = length;
}

static __forceinline void TT_Goto_CodeRange(TT_ExecContext exec, FT_Int range, FT_Long IP)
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

static __forceinline FT_Error TT_Run_Context(TT_ExecContext exec)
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

// TT_Hint_Glyph
// 0x0000000140A04C70
static __declspec(noinline) FT_Error sub_0000000140A04C70(TT_Loader loader, FT_Bool is_composite)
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

// 0x0000000140A054F0
FT_Error sub_0000000140A054F0(TT_Loader loader, FT_UInt start_point, FT_UInt start_contour)
{
  FT_Error     error;
  FT_Outline*  outline;
  FT_UInt      i;

  outline = &loader->gloader->base.outline;

  /* make room for phantom points */
  error = FT_GLYPHLOADER_CHECK_POINTS( loader->gloader,
                                       outline->n_points + 4,
                                       0 );
  if ( error )
    return error;

  outline->points[outline->n_points    ] = loader->pp1;
  outline->points[outline->n_points + 1] = loader->pp2;
  outline->points[outline->n_points + 2] = loader->pp3;
  outline->points[outline->n_points + 3] = loader->pp4;

  outline->tags[outline->n_points    ] = 0;
  outline->tags[outline->n_points + 1] = 0;
  outline->tags[outline->n_points + 2] = 0;
  outline->tags[outline->n_points + 3] = 0;

  {
    FT_Stream  stream = loader->stream;
    FT_UShort  n_ins, max_ins;
    FT_ULong   tmp;

    /* TT_Load_Composite_Glyph only gives us the offset of instructions */
    /* so we read them here                                             */
    if ( FT_STREAM_SEEK( loader->ins_pos ) ||
         FT_READ_USHORT( n_ins )           )
      return error;

    /* check it */
    max_ins = loader->face->max_profile.maxSizeOfInstructions;
    if ( n_ins > max_ins )
    {
      /* don't trust `maxSizeOfInstructions'; */
      /* only do a rough safety check         */
      if ( (FT_Int)n_ins > loader->byte_len )
      {
        return FT_Err_Too_Many_Hints;
      }

      tmp   = loader->exec->glyphSize;
      error = sub_0000000140A0CEA0( loader->exec->memory,
                          &tmp,
                          sizeof ( FT_Byte ),
                          (void*)&loader->exec->glyphIns,
                          n_ins );

      loader->exec->glyphSize = (FT_UShort)tmp;
      if ( error )
        return error;
    }
    else if ( n_ins == 0 )
      return FT_Err_Ok;

    if ( FT_STREAM_READ( loader->exec->glyphIns, n_ins ) )
      return error;

    loader->glyph->control_data = loader->exec->glyphIns;
    loader->glyph->control_len  = n_ins;
  }

  tt_prepare_zone( &loader->zone, &loader->gloader->base,
                   start_point, start_contour );

  /* Some points are likely touched during execution of  */
  /* instructions on components.  So let's untouch them. */
  for ( i = 0; i < loader->zone.n_points; i++ )
    loader->zone.tags[i] &= ~FT_CURVE_TAG_TOUCH_BOTH;

  loader->zone.n_points += 4;

  return sub_0000000140A04C70( loader, 1 );
}
