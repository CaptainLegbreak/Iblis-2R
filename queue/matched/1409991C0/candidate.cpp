
// 0x140966AE0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_140966AE0 {
typedef void* (*Fn_1431FCE20)(void*, int);
typedef struct Object_1431FCE20 Object_1431FCE20;
struct Object_1431FCE20;
struct Object_1431FCE20
{
    char _unk0x00[0x8];
    Fn_1431FCE20 p08;                       // 0x08
};
static __forceinline void* sub_00000001431FCE20(Object_1431FCE20* pArg1, int nArg2, int* pArg3)
{
    int nLocal1 = 0;
    void* pLocal2 = ((void*)0);
    if (nArg2 > 0)
    {
        pLocal2 = pArg1->p08(pArg1, nArg2);
        if (!pLocal2)
            nLocal1 = 64;
    }
    else if (nArg2 < 0)
        nLocal1 = 6;
    *pArg3 = nLocal1;
    return pLocal2;
}
typedef void (*Fn_1431FD090)(void*, void*);
typedef struct Object_1431FD090 Object_1431FD090;
struct Object_1431FD090;
struct Object_1431FD090
{
    char _unk0x00[0x10];
    Fn_1431FD090 p10;                       // 0x10
};
static __forceinline void sub_00000001431FD090(Object_1431FD090* pArg1, void* pArg2)
{
    if (pArg2)
        pArg1->p10(pArg1, pArg2);
}
typedef struct Object_143201610 Object_143201610;
struct Object_143201610
{
    void* p00;                          // 0x00
    unsigned int n08;                   // 0x08
    unsigned int n0C;                   // 0x0C
    char _unk0x10[0x10];
    void* p20;                          // 0x20
    char _unk0x28[0x8];
    void* p30;                          // 0x30
    void* p38;                          // 0x38
    void* p40;                          // 0x40
};
// 0x0000000140966AE0
static __declspec(noinline) int sub_0000000140966AE0(Object_143201610* pArg1, unsigned int nArg2)
{
    int nLocal1 = 0;
    if (pArg1->p20)
    {
        void* pLocal2 = pArg1->p30;
        if (nArg2 > pArg1->n08)
        {
            nLocal1 = 85;
            goto L_32017AD;
        }
        pArg1->p00 = sub_00000001431FCE20((Object_1431FCE20*)pLocal2, nArg2, &nLocal1);
        if (nLocal1)
        {
            goto L_32017AD;
        }
        unsigned int nLocal3 = ((int (*)(void*, int, void*, int))pArg1->p20)(pArg1, pArg1->n0C, pArg1->p00, nArg2);
        if (nLocal3 < nArg2)
        {
                sub_00000001431FD090((Object_1431FD090*)pLocal2, pArg1->p00);
                pArg1->p00 = 0;
            nLocal1 = 85;
        }
        pArg1->p38 = pArg1->p00;
        pArg1->p40 = (char*)pArg1->p38 + nArg2;
        pArg1->n0C += nLocal3;
    }
    else
    {
        if (pArg1->n0C >= pArg1->n08 || pArg1->n08 - pArg1->n0C < nArg2)
        {
            nLocal1 = 85;
        }
        else
        {
            pArg1->p38 = (char*)pArg1->p00 + pArg1->n0C;
            pArg1->p40 = (char*)pArg1->p38 + nArg2;
            pArg1->n0C += nArg2;
        }
    }
L_32017AD:;
    return nLocal1;
}
}

// 0x1409945C0's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_1409945C0 {
// Reads a packed list of point numbers (a count, then runs of byte or word deltas) from a font stream.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

typedef int FT_Error;
typedef int FT_Int;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef unsigned int FT_UInt;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned char FT_Byte;
typedef signed char FT_Char;

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_
{
    void* user;
    void* (*alloc)(FT_Memory memory, long size);
    void (*free)(FT_Memory memory, void* block);
    void* (*realloc)(FT_Memory memory, long cur_size, long new_size, void* block);
};

struct FT_StreamRec;
typedef unsigned long (*FT_Stream_IoFunc)(FT_StreamRec* stream, unsigned long offset, unsigned char* buffer, unsigned long count);

struct FT_StreamRec
{
    unsigned char* base;   // 0x00
    unsigned long size;   // 0x08
    unsigned long pos;   // 0x0C
    void* descriptor;   // 0x10
    void* pathname;   // 0x18
    FT_Stream_IoFunc read;   // 0x20
    void* close;   // 0x28
    FT_Memory memory;   // 0x30
    unsigned char* cursor;   // 0x38
    unsigned char* limit;   // 0x40
};
typedef FT_StreamRec* FT_Stream;

#define FT_INT_MAX 0x7FFFFFFF
#define GX_PT_POINTS_ARE_WORDS 0x80U
#define GX_PT_POINT_RUN_COUNT_MASK 0x7FU
#define ALL_POINTS ((FT_UShort*)~(unsigned long long)0)

static __forceinline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}

static __forceinline void* ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count,
                                           void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    if (cur_count < 0 || new_count < 0 || item_size < 0)
    {
        error = 6;
    }
    else if (new_count == 0 || item_size == 0)
    {
        ft_mem_free(memory, block);
        block = 0;
    }
    else if (new_count > FT_INT_MAX / item_size)
    {
        error = 10;
    }
    else if (cur_count == 0)
    {
        block = memory->alloc(memory, new_count * item_size);
        if (block == 0)
            error = 0x40;
    }
    else
    {
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;
        void* block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = 0x40;
        else
            block = block2;
    }

    *p_error = error;
    return block;
}

static __forceinline void* ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count,
                                          void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && block && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (unsigned long long)((new_count - cur_count) * item_size));

    *p_error = error;
    return block;
}

static __forceinline FT_Char FT_Stream_GetChar(FT_Stream stream)
{
    FT_Char result;

    result = 0;
    if (stream->cursor < stream->limit)
        result = (FT_Char)*stream->cursor++;

    return result;
}

static __forceinline FT_Byte FT_Stream_GetByte(FT_Stream stream)
{
    FT_Byte result;

    result = 0;
    if (stream->cursor < stream->limit)
        result = (FT_Byte)*stream->cursor++;

    return result;
}

static __forceinline FT_UShort FT_Stream_GetUShort(FT_Stream stream)
{
    FT_Byte* p;
    FT_UShort result;

    result = 0;
    p = stream->cursor;
    if (p + 1 < stream->limit)
        result = (FT_UShort)(p += 2, (FT_UShort)((FT_UShort)p[-2] << 8 | (FT_UShort)p[-1]));
    stream->cursor = p;

    return result;
}

// `__restrict` on `point_cnt` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing else here
// overlaps it: the function has four calls and its address is taken nowhere in the image. 0x140998921 and 0x140998B56, in 0x1409985F0
// (the cvt variations), pass the addresses of that function's own locals [rsp+0F0h] and [rsp+0F8h]; 0x1409996A0 and 0x140999922, in
// 0x1409991C0 (the glyph's deltas), pass its locals `spoint_count` ([rsp+60h]) and `point_count` ([rsp+64h]). Those addresses go to these
// calls and to nothing else, so neither the stream, its buffer, the memory record nor the new array `points` can reach them.
// 0x00000001409945C0
static __declspec(noinline) FT_UShort* sub_00000001409945C0(FT_Stream stream, FT_ULong size, FT_UInt* __restrict point_cnt)
{
    FT_UShort* points = 0;
    FT_UInt n;
    FT_UInt runcnt;
    FT_UInt i, j;
    FT_UShort first;
    FT_Memory memory = stream->memory;
    FT_Error error = 0;

    *point_cnt = 0;

    n = FT_Stream_GetByte(stream);
    if (n == 0)
        return ALL_POINTS;

    if (n & GX_PT_POINTS_ARE_WORDS)
    {
        n &= GX_PT_POINT_RUN_COUNT_MASK;
        n <<= 8;
        n |= FT_Stream_GetByte(stream);
    }

    if (n > size)
        return 0;

    // One spare slot, because the loops below can step i twice before testing it.
    if ((points = (FT_UShort*)ft_mem_realloc(memory, sizeof(*points), 0, (FT_Long)(n + 1), 0, &error), error != 0))
        return 0;

    *point_cnt = n;

    first = 0;
    i = 0;
    while (i < n)
    {
        runcnt = FT_Stream_GetByte(stream);
        if (runcnt & GX_PT_POINTS_ARE_WORDS)
        {
            runcnt &= GX_PT_POINT_RUN_COUNT_MASK;
            first += FT_Stream_GetUShort(stream);
            points[i++] = first;

            // The first point is not part of the run count.
            for (j = 0; j < runcnt; j++)
            {
                first += FT_Stream_GetUShort(stream);
                points[i++] = first;
                if (i >= n)
                    break;
            }
        }
        else
        {
            first += FT_Stream_GetByte(stream);
            points[i++] = first;

            for (j = 0; j < runcnt; j++)
            {
                first += FT_Stream_GetByte(stream);
                points[i++] = first;
                if (i >= n)
                    break;
            }
        }
    }

    return points;
}
}
// TT_Vary_Apply_Glyph_Deltas from the published source of FreeType 2.9.1 (src/truetype/ttgxvar.c, src/base/ftutil.c, src/base/ftstream.c, src/base/ftcalc.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 2004-2018 by David Turner, Robert Wilhelm, Werner Lemberg, and George Williams.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
#define FT_TRACE( level, varformat )  do { } while ( 0 )
#define FT_TRACE2( varformat )  FT_TRACE( 2, varformat )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define INT_MAX 2147483647
#define FT_INT_MAX    INT_MAX
#define FT_ASSERT( condition )  do { } while ( 0 )
#define ft_memset   memset
#define FT_MEM_SET( dest, byte, count )               \
          ft_memset( dest, byte, (FT_Offset)(count) )
#define FT_MEM_ZERO( dest, count )  FT_MEM_SET( dest, 0, count )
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
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define FT_DEBUG_INNER( exp )       (exp)
#define FT_MEM_QALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_qalloc( memory,          \
                                                (FT_Long)(size), \
                                                &error ) )
#define FT_QALLOC( ptr, size )                           \
          FT_MEM_SET_ERROR( FT_MEM_QALLOC( ptr, size ) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FRAME_ENTER( size )                                           \
          FT_SET_ERROR(                                                  \
            FT_DEBUG_INNER( call_140966AE0( stream,                \
                                                  (FT_ULong)(size) ) ) )
#define FT_Stream_FTell( stream )                         \
          (FT_ULong)( (stream)->cursor - (stream)->base )
#define FT_GET_MACRO( func, type )        ( (type)func( stream ) )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_GET_USHORT()     FT_GET_MACRO( FT_Stream_GetUShort, FT_UShort )
#define FT_Stream_SeekSet( stream, off )                               \
          (stream)->cursor =                                           \
            ( (off) < (FT_ULong)( (stream)->limit - (stream)->base ) ) \
                        ? (stream)->base + (off)                       \
                        : (stream)->limit
#define FT_UNUSED( arg )  (void)(arg)
#define FT_GET_BYTE()       FT_GET_MACRO( FT_Stream_GetChar, FT_Byte )
#define ALL_POINTS  (FT_UShort*)~(FT_PtrDist)0
#define GX_PT_POINTS_ARE_WORDS      0x80U
#define GX_PT_POINT_RUN_COUNT_MASK  0x7FU
#define FT_TRACE1( varformat )  FT_TRACE( 1, varformat )
#define FT_TRACE5( varformat )  FT_TRACE( 5, varformat )
#define FT_TRACE6( varformat )  FT_TRACE( 6, varformat )
#define FT_GET_SHORT()      FT_GET_MACRO( FT_Stream_GetUShort, FT_Short )
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define FT_MIN( a, b )  ( (a) < (b) ? (a) : (b) )
#define FT_MAX( a, b )  ( (a) > (b) ? (a) : (b) )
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
#define GX_DT_DELTA_RUN_COUNT_MASK  0x3FU
#define GX_DT_DELTAS_ARE_ZERO       0x80U
#define GX_DT_DELTAS_ARE_WORDS      0x40U
#define FT_GET_CHAR()       FT_GET_MACRO( FT_Stream_GetChar, FT_Char )
#define FT_TRACE7( varformat )  FT_TRACE( 7, varformat )
#define TT_FACE_FLAG_VAR_LSB       ( 1 << 2 )
#define TT_FACE_FLAG_VAR_HADVANCE  ( 1 << 1 )
#define TT_FACE_FLAG_VAR_TSB       ( 1 << 5 )
#define TT_FACE_FLAG_VAR_VADVANCE  ( 1 << 4 )
#define FALSE  0
#define TRUE   1
#define FT_FRAME_EXIT()                                   \
          FT_DEBUG_INNER( FT_Stream_ExitFrame( stream ) )

enum
{
  FT_Err_Ok = 0,
  GX_TC_TUPLE_COUNT_MASK = 0xfff,
  GX_TC_TUPLES_SHARE_POINT_NUMBERS = 0x8000,
  GX_TI_TUPLE_INDEX_MASK = 0xfff,
  GX_TI_PRIVATE_POINT_NUMBERS = 0x2000,
  GX_TI_INTERMEDIATE_TUPLE = 0x4000,
  GX_TI_EMBEDDED_TUPLE_COORD = 0x8000,
  FT_Err_Array_Too_Large = 0xa,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Invalid_Table = 8,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned short FT_UInt16;
typedef unsigned int FT_UInt32;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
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
  unsigned char* cursor;         /* 0x038 */
  unsigned char* limit;          /* 0x040 */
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
  unsigned char  unk0x002[0x6]; /* 0x002 */
  FT_Vector* points;            /* 0x008 */
  unsigned char  unk0x010[0x8]; /* 0x010 */
  short* contours;              /* 0x018 */
  unsigned char  unk0x020[0x8]; /* 0x020 */
} FT_Outline;
typedef unsigned __int64 size_t;
typedef __int64 ptrdiff_t;
typedef unsigned char FT_Bool;
typedef signed char FT_Char;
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
typedef ptrdiff_t FT_PtrDist;
typedef struct FT_SizeRec_* FT_Size;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x80]; /* 0x000 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x30]; /* 0x0A8 */
} FT_FaceRec;
typedef struct FT_SizeRec_  FT_SizeRec;
typedef struct GX_BlendRec_ *GX_Blend;
typedef struct TT_FaceRec_* TT_Face;
typedef struct TT_FaceRec_
{
  FT_FaceRec root;                /* 0x000 */
  unsigned char  unk0x0D8[0x2F1]; /* 0x0D8 */
  FT_Bool doblend;                /* 0x3C9 */
  unsigned char  unk0x3CA[0x6];   /* 0x3CA */
  GX_Blend blend;                 /* 0x3D0 */
  FT_UInt32 variation_support;    /* 0x3D8 */
  unsigned char  unk0x3DC[0xB4];  /* 0x3DC */
} TT_FaceRec;
typedef struct GX_BlendRec_
{
  FT_UInt num_axis;              /* 0x000 */
  unsigned char  unk0x004[0xC];  /* 0x004 */
  FT_Fixed* normalizedcoords;    /* 0x010 */
  unsigned char  unk0x018[0x50]; /* 0x018 */
  FT_UInt tuplecount;            /* 0x068 */
  unsigned char  unk0x06C[0x4];  /* 0x06C */
  FT_Fixed* tuplecoords;         /* 0x070 */
  FT_UInt gv_glyphcnt;           /* 0x078 */
  unsigned char  unk0x07C[0x4];  /* 0x07C */
  FT_ULong* glyphoffsets;        /* 0x080 */
  FT_ULong gvar_size;            /* 0x088 */
  unsigned char  unk0x08C[0x4];  /* 0x08C */
} GX_BlendRec;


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

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos);

static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
  FT_Error  error = FT_Err_Ok;

  if ( stream->read )
  {
    if ( stream->read( stream, pos, 0, 0 ) )
    {
      FT_ERROR(( "FT_Stream_Seek:"
                 " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
                 pos, stream->size ));

      error = FT_Err_Invalid_Stream_Operation;
    }
  }
  /* note that seeking to the first position after the file is valid */
  else if ( pos > stream->size )
  {
    FT_ERROR(( "FT_Stream_Seek:"
               " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
               pos, stream->size ));

    error = FT_Err_Invalid_Stream_Operation;
  }

  if ( !error )
    stream->pos = pos;

  return error;
}

static __forceinline FT_Pointer ft_mem_qalloc(FT_Memory memory, FT_Long size, FT_Error *p_error);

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

// FT_Stream_EnterFrame

__forceinline FT_Error call_140966AE0(FT_Stream a0, FT_ULong a1) { return (FT_Error)callee_140966AE0::sub_0000000140966AE0((callee_140966AE0::Object_143201610*)a0, (unsigned int)a1); }


static __forceinline FT_UShort FT_Stream_GetUShort(FT_Stream stream)
{
  FT_Byte*   p;
  FT_UShort  result;

  FT_ASSERT( stream && stream->cursor );

  result         = 0;
  p              = stream->cursor;
  if ( p + 1 < stream->limit )
    result       = FT_NEXT_USHORT( p );
  stream->cursor = p;

  return result;
}

static __forceinline FT_Char FT_Stream_GetChar(FT_Stream stream)
{
  FT_Char  result;

  FT_ASSERT( stream && stream->cursor );

  result = 0;
  if ( stream->cursor < stream->limit )
    result = (FT_Char)*stream->cursor++;

  return result;
}

// ft_var_readpackedpoints
__forceinline FT_UShort* call_1409945C0(FT_Stream a0, FT_ULong a1, FT_UInt * a2) { return (FT_UShort*)callee_1409945C0::sub_00000001409945C0((callee_1409945C0::FT_Stream)a0, (callee_1409945C0::FT_ULong)a1, (callee_1409945C0::FT_UInt* )a2); }


// FT_MulDiv
// 0x0000000140962BD0
static __declspec(noinline) FT_Long sub_0000000140962BD0(FT_Long a_, FT_Long b_, FT_Long c_)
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

// ft_var_apply_tuple
// 0x0000000140996E90
static __declspec(noinline) FT_Fixed sub_0000000140996E90(GX_Blend blend, FT_UShort tupleIndex, FT_Fixed* tuple_coords, FT_Fixed* im_start_coords, FT_Fixed* im_end_coords)
{
  FT_UInt   i;
  FT_Fixed  apply = 0x10000L;

  for ( i = 0; i < blend->num_axis; i++ )
  {
    FT_TRACE6(( "    axis coordinate %d (%.5f):\n",
                i, blend->normalizedcoords[i] / 65536.0 ));
    if ( !( tupleIndex & GX_TI_INTERMEDIATE_TUPLE ) )
      FT_TRACE6(( "      intermediate coordinates %d (%.5f, %.5f):\n",
                  i,
                  im_start_coords[i] / 65536.0,
                  im_end_coords[i] / 65536.0 ));

    /* It's not clear why (for intermediate tuples) we don't need     */
    /* to check against start/end -- the documentation says we don't. */
    /* Similarly, it's unclear why we don't need to scale along the   */
    /* axis.                                                          */

    if ( tuple_coords[i] == 0 )
    {
      FT_TRACE6(( "      tuple coordinate is zero, ignored\n", i ));
      continue;
    }

    if ( blend->normalizedcoords[i] == 0 )
    {
      FT_TRACE6(( "      axis coordinate is zero, stop\n" ));
      apply = 0;
      break;
    }

    if ( blend->normalizedcoords[i] == tuple_coords[i] )
    {
      FT_TRACE6(( "      tuple coordinate value %.5f fits perfectly\n",
                  tuple_coords[i] / 65536.0 ));
      /* `apply' does not change */
      continue;
    }

    if ( !( tupleIndex & GX_TI_INTERMEDIATE_TUPLE ) )
    {
      /* not an intermediate tuple */

      if ( blend->normalizedcoords[i] < FT_MIN( 0, tuple_coords[i] ) ||
           blend->normalizedcoords[i] > FT_MAX( 0, tuple_coords[i] ) )
      {
        FT_TRACE6(( "      tuple coordinate value %.5f is exceeded, stop\n",
                    tuple_coords[i] / 65536.0 ));
        apply = 0;
        break;
      }

      FT_TRACE6(( "      tuple coordinate value %.5f fits\n",
                  tuple_coords[i] / 65536.0 ));
      apply = sub_0000000140962BD0( apply,
                         blend->normalizedcoords[i],
                         tuple_coords[i] );
    }
    else
    {
      /* intermediate tuple */

      if ( blend->normalizedcoords[i] < im_start_coords[i] ||
           blend->normalizedcoords[i] > im_end_coords[i]   )
      {
        FT_TRACE6(( "      intermediate tuple range [%.5f;%.5f] is exceeded,"
                    " stop\n",
                    im_start_coords[i] / 65536.0,
                    im_end_coords[i] / 65536.0 ));
        apply = 0;
        break;
      }

      else if ( blend->normalizedcoords[i] < tuple_coords[i] )
      {
        FT_TRACE6(( "      intermediate tuple range [%.5f;%.5f] fits\n",
                    im_start_coords[i] / 65536.0,
                    im_end_coords[i] / 65536.0 ));
        apply = sub_0000000140962BD0( apply,
                           blend->normalizedcoords[i] - im_start_coords[i],
                           tuple_coords[i] - im_start_coords[i] );
      }

      else
      {
        FT_TRACE6(( "      intermediate tuple range [%.5f;%.5f] fits\n",
                    im_start_coords[i] / 65536.0,
                    im_end_coords[i] / 65536.0 ));
        apply = sub_0000000140962BD0( apply,
                           im_end_coords[i] - blend->normalizedcoords[i],
                           im_end_coords[i] - tuple_coords[i] );
      }
    }
  }

  FT_TRACE6(( "    apply factor is %.5f\n", apply / 65536.0 ));

  return apply;
}

// ft_var_readpackeddeltas
// 0x00000001409947D0
static __declspec(noinline) FT_Short* sub_00000001409947D0(FT_Stream stream, FT_ULong size, FT_UInt delta_cnt)
{
  FT_Short  *deltas = NULL;
  FT_UInt    runcnt, cnt;
  FT_UInt    i, j;
  FT_Memory  memory = stream->memory;
  FT_Error   error  = FT_Err_Ok;

  FT_UNUSED( error );

  if ( delta_cnt > size )
  {
    FT_TRACE1(( "sub_00000001409947D0: number of points too large\n" ));
    return NULL;
  }

  if ( FT_NEW_ARRAY( deltas, delta_cnt ) )
    return NULL;

  i = 0;
  while ( i < delta_cnt )
  {
    runcnt = FT_GET_BYTE();
    cnt    = runcnt & GX_DT_DELTA_RUN_COUNT_MASK;

    if ( runcnt & GX_DT_DELTAS_ARE_ZERO )
    {
      /* `runcnt' zeroes get added */
      for ( j = 0; j <= cnt && i < delta_cnt; j++ )
        deltas[i++] = 0;
    }
    else if ( runcnt & GX_DT_DELTAS_ARE_WORDS )
    {
      /* `runcnt' shorts from the stack */
      for ( j = 0; j <= cnt && i < delta_cnt; j++ )
        deltas[i++] = FT_GET_SHORT();
    }
    else
    {
      /* `runcnt' signed bytes from the stack */
      for ( j = 0; j <= cnt && i < delta_cnt; j++ )
        deltas[i++] = FT_GET_CHAR();
    }

    if ( j <= cnt )
    {
      /* bad format */
      FT_FREE( deltas );
      return NULL;
    }
  }

  return deltas;
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

static __forceinline FT_Long FT_DivFix(FT_Long a_, FT_Long b_)
{
  FT_Int     s = 1;
  FT_UInt64  a, b, q;
  FT_Long    q_;

  a = (FT_UInt64)a_;
  b = (FT_UInt64)b_;

  FT_MOVE_SIGN( a_, a, s );
  FT_MOVE_SIGN( b_, b, s );

  q = b > 0 ? ( ( a << 16 ) + ( b >> 1 ) ) / b
            : 0x7FFFFFFFUL;

  q_ = (FT_Long)q;

  return s < 0 ? NEG_LONG( q_ ) : q_;
}

// tt_delta_interpolate
// 0x0000000140998DF0
static __declspec(noinline) void sub_0000000140998DF0(int p1, int p2, int ref1, int ref2, FT_Vector* in_points, FT_Vector* out_points)
{
  int  p, i;

  FT_Pos  out, in1, in2, out1, out2, d1, d2;

  if ( p1 > p2 )
    return;

  /* handle both horizontal and vertical coordinates */
  for ( i = 0; i <= 1; i++ )
  {
    /* shift array pointers so that we can access `foo.y' as `foo.x' */
    in_points  = (FT_Vector*)( (FT_Pos*)in_points + i );
    out_points = (FT_Vector*)( (FT_Pos*)out_points + i );

    if ( in_points[ref1].x > in_points[ref2].x )
    {
      p    = ref1;
      ref1 = ref2;
      ref2 = p;
    }

    in1  = in_points[ref1].x;
    in2  = in_points[ref2].x;
    out1 = out_points[ref1].x;
    out2 = out_points[ref2].x;
    d1   = out1 - in1;
    d2   = out2 - in2;

    /* If the reference points have the same coordinate but different */
    /* delta, inferred delta is zero.  Otherwise interpolate.         */
    if ( in1 != in2 || out1 == out2 )
    {
      FT_Fixed  scale = in1 != in2 ? FT_DivFix( out2 - out1, in2 - in1 )
                                   : 0;

      for ( p = p1; p <= p2; p++ )
      {
        out = in_points[p].x;

        if ( out <= in1 )
          out += d1;
        else if ( out >= in2 )
          out += d2;
        else
          out = out1 + FT_MulFix( out - in1, scale );

        out_points[p].x = out;
      }
    }
  }
}

static __forceinline void tt_delta_shift(int p1, int p2, int ref, FT_Vector* in_points, FT_Vector* out_points)
{
  int        p;
  FT_Vector  delta;

  delta.x = out_points[ref].x - in_points[ref].x;
  delta.y = out_points[ref].y - in_points[ref].y;

  if ( delta.x == 0 && delta.y == 0 )
    return;

  for ( p = p1; p < ref; p++ )
  {
    out_points[p].x += delta.x;
    out_points[p].y += delta.y;
  }

  for ( p = ref + 1; p <= p2; p++ )
  {
    out_points[p].x += delta.x;
    out_points[p].y += delta.y;
  }
}

// tt_interpolate_deltas
// 0x0000000140998FD0
static __declspec(noinline) void sub_0000000140998FD0(FT_Outline* outline, FT_Vector* out_points, FT_Vector* in_points, FT_Bool* has_delta)
{
  FT_Int  first_point;
  FT_Int  end_point;

  FT_Int  first_delta;
  FT_Int  cur_delta;

  FT_Int    point;
  FT_Short  contour;

  /* ignore empty outlines */
  if ( !outline->n_contours )
    return;

  contour = 0;
  point   = 0;

  do
  {
    end_point   = outline->contours[contour];
    first_point = point;

    /* search first point that has a delta */
    while ( point <= end_point && !has_delta[point] )
      point++;

    if ( point <= end_point )
    {
      first_delta = point;
      cur_delta   = point;

      point++;

      while ( point <= end_point )
      {
        /* search next point that has a delta  */
        /* and interpolate intermediate points */
        if ( has_delta[point] )
        {
          sub_0000000140998DF0( cur_delta + 1,
                                point - 1,
                                cur_delta,
                                point,
                                in_points,
                                out_points );
          cur_delta = point;
        }

        point++;
      }

      /* shift contour if we only have a single delta */
      if ( cur_delta == first_delta )
        tt_delta_shift( first_point,
                        end_point,
                        cur_delta,
                        in_points,
                        out_points );
      else
      {
        /* otherwise handle remaining points       */
        /* at the end and beginning of the contour */
        sub_0000000140998DF0( cur_delta + 1,
                              end_point,
                              cur_delta,
                              first_delta,
                              in_points,
                              out_points );

        if ( first_delta > 0 )
          sub_0000000140998DF0( first_point,
                                first_delta - 1,
                                cur_delta,
                                first_delta,
                                in_points,
                                out_points );
      }
    }
    contour++;

  } while ( contour < outline->n_contours );
}

static __forceinline void FT_Stream_ExitFrame(FT_Stream stream);

static __forceinline void FT_Stream_ExitFrame(FT_Stream stream)
{
  /* IMPORTANT: The assertion stream->cursor != 0 was removed, given    */
  /*            that it is possible to access a frame of length 0 in    */
  /*            some weird fonts (usually, when accessing an array of   */
  /*            0 records, like in some strange kern tables).           */
  /*                                                                    */
  /*  In this case, the loader code handles the 0-length table          */
  /*  gracefully; however, stream.cursor is really set to 0 by the      */
  /*  call_140966AE0() call, and this is not an error.            */
  /*                                                                    */
  FT_ASSERT( stream );

  if ( stream->read )
  {
    FT_Memory  memory = stream->memory;

    FT_FREE( stream->base );
  }
  stream->cursor = NULL;
  stream->limit  = NULL;
}

// 0x00000001409991C0
FT_Error sub_00000001409991C0(TT_Face face, FT_UInt glyph_index, FT_Outline* outline, FT_UInt n_points)
{
  FT_Stream   stream = face->root.stream;
  FT_Memory   memory = stream->memory;
  GX_Blend    blend  = face->blend;

  FT_Vector*  points_org = NULL;
  FT_Vector*  points_out = NULL;
  FT_Bool*    has_delta  = NULL;

  FT_Error    error;
  FT_ULong    glyph_start;
  FT_UInt     tupleCount;
  FT_ULong    offsetToData;
  FT_ULong    here;
  FT_UInt     i, j;
  FT_Fixed*   tuple_coords    = NULL;
  FT_Fixed*   im_start_coords = NULL;
  FT_Fixed*   im_end_coords   = NULL;
  FT_UInt     point_count, spoint_count = 0;
  FT_UShort*  sharedpoints = NULL;
  FT_UShort*  localpoints  = NULL;
  FT_UShort*  points;
  FT_Short    *deltas_x, *deltas_y;

  if ( !face->doblend || !blend )
    return FT_Err_Invalid_Argument;

  if ( glyph_index >= blend->gv_glyphcnt      ||
       blend->glyphoffsets[glyph_index] ==
         blend->glyphoffsets[glyph_index + 1] )
  {
    FT_TRACE2(( "sub_00000001409991C0:"
                " no variation data for this glyph\n" ));
    return FT_Err_Ok;
  }

  if ( FT_NEW_ARRAY( points_org, n_points ) ||
       FT_NEW_ARRAY( points_out, n_points ) ||
       FT_NEW_ARRAY( has_delta, n_points )  )
    goto Fail1;

  if ( FT_STREAM_SEEK( blend->glyphoffsets[glyph_index] )   ||
       FT_FRAME_ENTER( blend->glyphoffsets[glyph_index + 1] -
                         blend->glyphoffsets[glyph_index] ) )
    goto Fail1;

  glyph_start = FT_Stream_FTell( stream );

  /* each set of glyph variation data is formatted similarly to `cvar' */

  if ( FT_NEW_ARRAY( tuple_coords, blend->num_axis )    ||
       FT_NEW_ARRAY( im_start_coords, blend->num_axis ) ||
       FT_NEW_ARRAY( im_end_coords, blend->num_axis )   )
    goto Fail2;

  tupleCount   = FT_GET_USHORT();
  offsetToData = FT_GET_USHORT();

  /* rough sanity test */
  if ( offsetToData + ( tupleCount & GX_TC_TUPLE_COUNT_MASK ) * 4 >
         blend->gvar_size )
  {
    FT_TRACE2(( "sub_00000001409991C0:"
                " invalid glyph variation array header\n" ));

    error = FT_Err_Invalid_Table;
    goto Fail2;
  }

  offsetToData += glyph_start;

  if ( tupleCount & GX_TC_TUPLES_SHARE_POINT_NUMBERS )
  {
    here = FT_Stream_FTell( stream );

    FT_Stream_SeekSet( stream, offsetToData );

    sharedpoints = call_1409945C0( stream,
                                            blend->gvar_size,
                                            &spoint_count );
    offsetToData = FT_Stream_FTell( stream );

    FT_Stream_SeekSet( stream, here );
  }

  FT_TRACE5(( "gvar: there %s %d tuple%s:\n",
              ( tupleCount & GX_TC_TUPLE_COUNT_MASK ) == 1 ? "is" : "are",
              tupleCount & GX_TC_TUPLE_COUNT_MASK,
              ( tupleCount & GX_TC_TUPLE_COUNT_MASK ) == 1 ? "" : "s" ));

  for ( j = 0; j < n_points; j++ )
    points_org[j] = outline->points[j];

  for ( i = 0; i < ( tupleCount & GX_TC_TUPLE_COUNT_MASK ); i++ )
  {
    FT_UInt   tupleDataSize;
    FT_UInt   tupleIndex;
    FT_Fixed  apply;

    FT_TRACE6(( "  tuple %d:\n", i ));

    tupleDataSize = FT_GET_USHORT();
    tupleIndex    = FT_GET_USHORT();

    if ( tupleIndex & GX_TI_EMBEDDED_TUPLE_COORD )
    {
      for ( j = 0; j < blend->num_axis; j++ )
        tuple_coords[j] = FT_GET_SHORT() * 4;   /* convert from        */
                                                /* short frac to fixed */
    }
    else if ( ( tupleIndex & GX_TI_TUPLE_INDEX_MASK ) >= blend->tuplecount )
    {
      FT_TRACE2(( "sub_00000001409991C0:"
                  " invalid tuple index\n" ));

      error = FT_Err_Invalid_Table;
      goto Fail2;
    }
    else
      FT_MEM_COPY(
        tuple_coords,
        &blend->tuplecoords[( tupleIndex & 0xFFF ) * blend->num_axis],
        blend->num_axis * sizeof ( FT_Fixed ) );

    if ( tupleIndex & GX_TI_INTERMEDIATE_TUPLE )
    {
      for ( j = 0; j < blend->num_axis; j++ )
        im_start_coords[j] = FT_GET_SHORT() * 4;
      for ( j = 0; j < blend->num_axis; j++ )
        im_end_coords[j] = FT_GET_SHORT() * 4;
    }

    apply = sub_0000000140996E90( blend,
                                (FT_UShort)tupleIndex,
                                tuple_coords,
                                im_start_coords,
                                im_end_coords );

    if ( apply == 0 )              /* tuple isn't active for our blend */
    {
      offsetToData += tupleDataSize;
      continue;
    }

    here = FT_Stream_FTell( stream );

    FT_Stream_SeekSet( stream, offsetToData );

    if ( tupleIndex & GX_TI_PRIVATE_POINT_NUMBERS )
    {
      localpoints = call_1409945C0( stream,
                                             blend->gvar_size,
                                             &point_count );
      points      = localpoints;
    }
    else
    {
      points      = sharedpoints;
      point_count = spoint_count;
    }

    deltas_x = sub_00000001409947D0( stream,
                                        blend->gvar_size,
                                        point_count == 0 ? n_points
                                                         : point_count );
    deltas_y = sub_00000001409947D0( stream,
                                        blend->gvar_size,
                                        point_count == 0 ? n_points
                                                         : point_count );

    if ( !points || !deltas_y || !deltas_x )
      ; /* failure, ignore it */

    else if ( points == ALL_POINTS )
    {

      FT_TRACE7(( "    point deltas:\n" ));

      /* this means that there are deltas for every point in the glyph */
      for ( j = 0; j < n_points; j++ )
      {
        FT_Pos  delta_x = FT_MulFix( deltas_x[j], apply );
        FT_Pos  delta_y = FT_MulFix( deltas_y[j], apply );

        if ( j < n_points - 4 )
        {
          outline->points[j].x += delta_x;
          outline->points[j].y += delta_y;
        }
        else
        {
          /* To avoid double adjustment of advance width or height, */
          /* adjust phantom points only if there is no HVAR or VVAR */
          /* support, respectively.                                 */
          if ( j == ( n_points - 4 )        &&
               !( face->variation_support &
                  TT_FACE_FLAG_VAR_LSB    ) )
            outline->points[j].x += delta_x;

          else if ( j == ( n_points - 3 )          &&
                    !( face->variation_support   &
                       TT_FACE_FLAG_VAR_HADVANCE ) )
            outline->points[j].x += delta_x;

          else if ( j == ( n_points - 2 )        &&
                    !( face->variation_support &
                       TT_FACE_FLAG_VAR_TSB    ) )
            outline->points[j].y += delta_y;

          else if ( j == ( n_points - 1 )          &&
                    !( face->variation_support   &
                       TT_FACE_FLAG_VAR_VADVANCE ) )
            outline->points[j].y += delta_y;
        }

      }

    }

    else
    {

      /* we have to interpolate the missing deltas similar to the */
      /* IUP bytecode instruction                                 */
      for ( j = 0; j < n_points; j++ )
      {
        has_delta[j]  = FALSE;
        points_out[j] = points_org[j];
      }

      for ( j = 0; j < point_count; j++ )
      {
        FT_UShort  idx = points[j];

        if ( idx >= n_points )
          continue;

        has_delta[idx] = TRUE;

        points_out[idx].x += FT_MulFix( deltas_x[j], apply );
        points_out[idx].y += FT_MulFix( deltas_y[j], apply );
      }

      /* no need to handle phantom points here,      */
      /* since solitary points can't be interpolated */
      sub_0000000140998FD0( outline,
                             points_out,
                             points_org,
                             has_delta );

      FT_TRACE7(( "    point deltas:\n" ));

      for ( j = 0; j < n_points; j++ )
      {
        FT_Pos  delta_x = points_out[j].x - points_org[j].x;
        FT_Pos  delta_y = points_out[j].y - points_org[j].y;

        if ( j < n_points - 4 )
        {
          outline->points[j].x += delta_x;
          outline->points[j].y += delta_y;
        }
        else
        {
          /* To avoid double adjustment of advance width or height, */
          /* adjust phantom points only if there is no HVAR or VVAR */
          /* support, respectively.                                 */
          if ( j == ( n_points - 4 )        &&
               !( face->variation_support &
                  TT_FACE_FLAG_VAR_LSB    ) )
            outline->points[j].x += delta_x;

          else if ( j == ( n_points - 3 )          &&
                    !( face->variation_support   &
                       TT_FACE_FLAG_VAR_HADVANCE ) )
            outline->points[j].x += delta_x;

          else if ( j == ( n_points - 2 )        &&
                    !( face->variation_support &
                       TT_FACE_FLAG_VAR_TSB    ) )
            outline->points[j].y += delta_y;

          else if ( j == ( n_points - 1 )          &&
                    !( face->variation_support   &
                       TT_FACE_FLAG_VAR_VADVANCE ) )
            outline->points[j].y += delta_y;
        }

      }

    }

    if ( localpoints != ALL_POINTS )
      FT_FREE( localpoints );
    FT_FREE( deltas_x );
    FT_FREE( deltas_y );

    offsetToData += tupleDataSize;

    FT_Stream_SeekSet( stream, here );
  }

  FT_TRACE5(( "\n" ));

Fail2:
  if ( sharedpoints != ALL_POINTS )
    FT_FREE( sharedpoints );
  FT_FREE( tuple_coords );
  FT_FREE( im_start_coords );
  FT_FREE( im_end_coords );

  FT_FRAME_EXIT();

Fail1:
  FT_FREE( points_org );
  FT_FREE( points_out );
  FT_FREE( has_delta );

  return error;
}
