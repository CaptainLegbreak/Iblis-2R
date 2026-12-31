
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

// 0x14096C560's body, in the unit because link-time code generation knew what it does with its arguments and registers
namespace callee_14096C560 {
typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
// FreeType FT_MemoryRec and the inlined ft_mem_free / FT_FREE
struct FT_MemoryRec_FT;
typedef FT_MemoryRec_FT* FT_Memory;
typedef void* (*FT_Alloc_Func)(FT_Memory memory, long size);
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef void* (*FT_Realloc_Func)(FT_Memory memory, long cur_size, long new_size, void* block);
struct FT_MemoryRec_FT
{
    void* user;                             // 0x00
    FT_Alloc_Func alloc;                    // 0x08
    FT_Free_Func free;                      // 0x10
    FT_Realloc_Func realloc;                // 0x18
};
static inline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}
#define FT_MEM_FREE(ptr) do { ft_mem_free(memory, (ptr)); (ptr) = 0; } while (0)
#define FT_FREE(ptr) FT_MEM_FREE(ptr)

extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
// FreeType FT_StreamRec
struct FT_StreamRec_FT;
typedef FT_StreamRec_FT* FT_Stream;
typedef unsigned long (*FT_Stream_IoFunc)(FT_Stream stream, unsigned long offset, unsigned char* buffer, unsigned long count);
struct FT_StreamRec_FT
{
    unsigned char* base;                    // 0x00
    unsigned long size;                     // 0x08
    unsigned long pos;                      // 0x0C
    void* descriptor;                       // 0x10
    void* pathname;                         // 0x18
    FT_Stream_IoFunc read;                  // 0x20
    void* close;                            // 0x28
    FT_Memory memory;                       // 0x30
    unsigned char* cursor;                  // 0x38
    unsigned char* limit;                   // 0x40
};
// FreeType CFF_IndexRec
struct CFF_IndexRec_FT
{
    FT_Stream stream;                       // 0x00
    unsigned long start;                    // 0x08
    unsigned int hdr_size;                  // 0x0C
    unsigned int count;                     // 0x10
    unsigned char off_size;                 // 0x14
    unsigned long data_offset;              // 0x18
    unsigned long data_size;                // 0x1C
    unsigned long* offsets;                 // 0x20
    unsigned char* bytes;                   // 0x28
};
typedef CFF_IndexRec_FT* CFF_Index;
// FreeType FT_Stream_ReleaseFrame (ftstream.c)
static inline void FT_Stream_ReleaseFrame(FT_Stream stream, unsigned char** pbytes)
{
    if (stream && stream->read)
    {
        FT_Memory memory = stream->memory;

        FT_FREE(*pbytes);
    }
    *pbytes = 0;
}
#define FT_FRAME_RELEASE(bytes) FT_Stream_ReleaseFrame(stream, (unsigned char**)&(bytes))
#define FT_ZERO(p) memset((p), 0, sizeof(*(p)))
// FreeType cff_index_done (cffload.c)
static inline void cff_index_done(CFF_Index idx)
{
    if (idx->stream)
    {
        FT_Stream stream = idx->stream;
        FT_Memory memory = stream->memory;

        if (idx->bytes)
            FT_FRAME_RELEASE(idx->bytes);

        FT_FREE(idx->offsets);
        FT_ZERO(idx);
    }
}


FT_Error sub_0000000140966A60(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count);   // 0x0000000140966A60

FT_Error sub_0000000140966AE0(FT_Stream stream, FT_ULong count);   // 0x0000000140966AE0


#define FT_SET_ERROR(expression) ((error = (expression)) != 0)

// FreeType FT_Stream_Seek / FT_Stream_Read / FT_Stream_ExtractFrame (ftstream.c)
static __forceinline FT_Error FT_Stream_Seek(FT_Stream stream, FT_ULong pos)
{
    FT_Error error = 0;

    if (stream->read)
    {
        if (stream->read(stream, pos, 0, 0))
            error = 0x55;
    }
    else if (pos > stream->size)
    {
        error = 0x55;
    }

    if (!error)
        stream->pos = pos;

    return error;
}
static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
    return sub_0000000140966A60(stream, stream->pos, buffer, count);
}
static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes)
{
    FT_Error error;

    error = sub_0000000140966AE0(stream, count);
    if (!error)
    {
        *pbytes = (FT_Byte*)stream->cursor;

        stream->cursor = 0;
        stream->limit = 0;
    }

    return error;
}
#define FT_STREAM_SEEK(position) FT_SET_ERROR(FT_Stream_Seek(stream, position))
#define FT_STREAM_READ(buffer, count) FT_SET_ERROR(FT_Stream_Read(stream, (FT_Byte*)(buffer), count))
#define FT_FRAME_EXTRACT(size, bytes) FT_SET_ERROR(FT_Stream_ExtractFrame(stream, (FT_ULong)(size), (FT_Byte**)(void*)&(bytes)))

// FreeType cff_index_read_offset (cffload.c)
static __forceinline FT_ULong cff_index_read_offset(CFF_Index idx, FT_Error* errorp)
{
    FT_Error error;
    FT_Stream stream = idx->stream;
    FT_Byte tmp[4];
    FT_ULong result = 0;

    if (!FT_STREAM_READ(tmp, idx->off_size))
    {
        FT_Int nn;

        for (nn = 0; nn < idx->off_size; nn++)
            result = (result << 8) | tmp[nn];
    }

    *errorp = error;
    return result;
}

// FreeType cff_index_access_element (cffload.c)
// 0x000000014096C560
static __declspec(noinline) FT_Error sub_000000014096C560(CFF_Index idx, FT_UInt element, FT_Byte** pbytes, FT_ULong* pbyte_len)
{
    FT_Error error = 0;

    if (idx && idx->count > element)
    {
        FT_Stream stream = idx->stream;
        FT_ULong off1, off2 = 0;

        if (!idx->offsets)
        {
            FT_ULong pos = element * idx->off_size;

            if (FT_STREAM_SEEK(idx->start + idx->hdr_size + pos))
                goto Exit;

            off1 = cff_index_read_offset(idx, &error);
            if (error)
                goto Exit;

            if (off1 != 0)
            {
                do
                {
                    element++;
                    off2 = cff_index_read_offset(idx, &error);

                } while (off2 == 0 && element < idx->count);
            }
        }
        else
        {
            off1 = idx->offsets[element];
            if (off1)
            {
                do
                {
                    element++;
                    off2 = idx->offsets[element];

                } while (off2 == 0 && element < idx->count);
            }
        }

        if (off2 > stream->size + 1 ||
            idx->data_offset > stream->size - off2 + 1)
        {
            off2 = stream->size - idx->data_offset + 1;
        }

        if (off1 && off2 > off1)
        {
            *pbyte_len = off2 - off1;

            if (idx->bytes)
            {
                *pbytes = idx->bytes + off1 - 1;
            }
            else
            {
                if (FT_STREAM_SEEK(idx->data_offset + off1 - 1) ||
                    FT_FRAME_EXTRACT(off2 - off1, *pbytes))
                    goto Exit;
            }
        }
        else
        {
            *pbytes = 0;
            *pbyte_len = 0;
        }
    }
    else
        error = 6;

Exit:
    return error;
}
}
// p + n written over a small view: it only settles which operand the compiler takes as the base
template <class T> struct AdvView { T* p; unsigned long long n; __forceinline T* end() const { return p + n; } };
template <class T, class N> __forceinline T* AdvG(T* p, N n) { const AdvView<T> t = { p, (unsigned long long)n }; return t.end(); }
// cff_slot_load from the published source of FreeType 2.9.1 (src/cff/cffgload.c, src/base/ftutil.c, src/base/ftstream.c, src/cff/cffload.c, src/base/ftcalc.c, src/base/ftoutln.c, src/smooth/ftgrays.c, src/base/ftobjs.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);

template <typename T>
__forceinline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define FALSE  0
#define FT_LOAD_NO_RECURSE                   ( 1L << 10 )
#define FT_LOAD_NO_SCALE                     ( 1L << 0 )
#define FT_LOAD_NO_HINTING                   ( 1L << 1 )
#define FT_LOAD_NO_BITMAP                    ( 1L << 3 )
#define FT_LOAD_VERTICAL_LAYOUT              ( 1L << 4 )
#define FT_BOOL( x )  ( (FT_Bool)( x ) )
#define FT_LOAD_SBITS_ONLY                   ( 1L << 14 )
#define FT_UINT16( x )  ( (FT_UInt16)(x) )
#define FT_BYTE_( p, i )  ( ((const FT_Byte*)(p))[(i)] )
#define FT_BYTE_U16( p, i, s )  ( FT_UINT16( FT_BYTE_( p, i ) ) << (s) )
#define FT_PEEK_USHORT( p )  FT_UINT16( FT_BYTE_U16( p, 0, 8 ) | \
                                        FT_BYTE_U16( p, 1, 0 ) )
#define FT_NEXT_USHORT( buffer )                                            \
          ( (unsigned short)( buffer += 2, FT_PEEK_USHORT( buffer - 2 ) ) )
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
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
#define TRUE   1
#define FT_LOAD_TARGET_MODE( x )  ( (FT_Render_Mode)( ( (x) >> 16 ) & 15 ) )
#define FT_SET_ERROR( expression ) \
          ( ( error = (expression) ) != 0 )
#define FT_ERROR( varformat )  do { } while ( 0 )
#define FT_STREAM_SEEK( position )                               \
          FT_SET_ERROR( FT_Stream_Seek( stream,                  \
                                        (FT_ULong)(position) ) )
#define ft_memcpy   memcpy
#define FT_MEM_COPY( dest, source, count )              \
          ft_memcpy( dest, source, (FT_Offset)(count) )
#define FT_STREAM_READ( buffer, count )                       \
          FT_SET_ERROR( FT_Stream_Read( stream,               \
                                        (FT_Byte*)(buffer),   \
                                        (FT_ULong)(count) ) )
#define FT_DEBUG_INNER( exp )       (exp)
#define FT_ASSERT( condition )  do { } while ( 0 )
#define FT_MEM_SET_ERROR( cond )  ( (cond), error != 0 )
#define FT_ASSIGNP( p, val )  (p) = cplusplus_typeof( (p), (val) )
#define FT_ASSIGNP_INNER( p, exp )  FT_ASSIGNP( p, exp )
#define NULL  0
#define FT_MEM_QALLOC( ptr, size )                               \
          FT_ASSIGNP_INNER( ptr, ft_mem_qalloc( memory,          \
                                                (FT_Long)(size), \
                                                &error ) )
#define FT_QALLOC( ptr, size )                           \
          FT_MEM_SET_ERROR( FT_MEM_QALLOC( ptr, size ) )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )
#define FT_FRAME_EXTRACT( size, bytes )                                       \
          FT_SET_ERROR(                                                       \
            FT_DEBUG_INNER( FT_Stream_ExtractFrame( stream,                   \
                                                    (FT_ULong)(size),         \
                                                    (FT_Byte**)&(bytes) ) ) )
#define FT_UNUSED( arg )  (void)(arg)
#define FT_FRAME_RELEASE( bytes )                                         \
          FT_DEBUG_INNER( FT_Stream_ReleaseFrame( stream,                 \
                                                  (FT_Byte**)&(bytes) ) )
#define FT_LOAD_ADVANCE_ONLY                 ( 1L << 8 )
#define FT_ERR_EQ( x, e )                                        \
          ( FT_ERROR_BASE( x ) == FT_ERROR_BASE( FT_Err_##e ) )
#define FT_ERROR_BASE( x )    ( (x) & 0xFF )
#define FT_OUTLINE_HIGH_PRECISION   0x100
#define FT_OUTLINE_REVERSE_FILL     0x4
#define ADD_LONG( a, b )                             \
          (FT_Long)( (FT_ULong)(a) + (FT_ULong)(b) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Glyph_Too_Big = 0xa4,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Out_Of_Memory = 0x40
};

typedef unsigned short FT_UInt16;
typedef signed int FT_Int32;
typedef __int64 FT_Int64;
typedef unsigned __int64 FT_UInt64;
typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)( FT_Memory memory, long size );
typedef void (*FT_Free_Func)( FT_Memory memory, void* block );
struct FT_MemoryRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_Alloc_Func alloc;          /* 0x008 */
  FT_Free_Func free;            /* 0x010 */
  unsigned char  unk0x018[0x8]; /* 0x018 */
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
typedef struct FT_BBox_
{
  FT_Pos xMin, yMin; /* 0x000 */
  FT_Pos xMax, yMax; /* 0x008 */
} FT_BBox;
typedef struct FT_Bitmap_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  unsigned int width;            /* 0x004 */
  unsigned char  unk0x008[0x20]; /* 0x008 */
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
typedef struct FT_Matrix_
{
  FT_Fixed xx, xy; /* 0x000 */
  FT_Fixed yx, yy; /* 0x008 */
} FT_Matrix;
typedef struct FT_Generic_
{
  void* data;                   /* 0x000 */
  unsigned char  unk0x008[0x8]; /* 0x008 */
} FT_Generic;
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
typedef struct FT_Face_InternalRec_* FT_Face_Internal;
typedef struct FT_FaceRec_
{
  unsigned char  unk0x000[0x10]; /* 0x000 */
  FT_Long num_glyphs;            /* 0x010 */
  unsigned char  unk0x014[0x5A]; /* 0x014 */
  FT_Short height;               /* 0x06E */
  unsigned char  unk0x070[0x10]; /* 0x070 */
  FT_Size size;                  /* 0x080 */
  unsigned char  unk0x088[0x10]; /* 0x088 */
  FT_Memory memory;              /* 0x098 */
  FT_Stream stream;              /* 0x0A0 */
  unsigned char  unk0x0A8[0x28]; /* 0x0A8 */
  FT_Face_Internal internal;     /* 0x0D0 */
} FT_FaceRec;
typedef struct FT_Size_InternalRec_* FT_Size_Internal;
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
  unsigned char  unk0x034[0x4];  /* 0x034 */
  FT_Size_Internal internal;     /* 0x038 */
} FT_SizeRec;
typedef struct FT_Slot_InternalRec_* FT_Slot_Internal;
typedef struct FT_GlyphSlotRec_
{
  unsigned char  unk0x000[0x8];  /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x20]; /* 0x010 */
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
  unsigned char  unk0x0C0[0x10]; /* 0x0C0 */
  void* control_data;            /* 0x0D0 */
  long control_len;              /* 0x0D8 */
  unsigned char  unk0x0DC[0x14]; /* 0x0DC */
  FT_Slot_Internal internal;     /* 0x0F0 */
} FT_GlyphSlotRec;
typedef enum FT_Render_Mode_
  {
    FT_RENDER_MODE_NORMAL = 0,
    FT_RENDER_MODE_LIGHT,
    FT_RENDER_MODE_MONO,
    FT_RENDER_MODE_LCD,
    FT_RENDER_MODE_LCD_V,
    FT_RENDER_MODE_MAX
  } FT_Render_Mode;
typedef struct FT_Face_InternalRec_  FT_Face_InternalRec;
typedef struct FT_Slot_InternalRec_
{
  unsigned char  unk0x000[0x8]; /* 0x000 */
  FT_UInt flags;                /* 0x008 */
  FT_Bool glyph_transformed;    /* 0x00C */
  unsigned char  unk0x00D[0x3]; /* 0x00D */
  FT_Matrix glyph_matrix;       /* 0x010 */
  FT_Vector glyph_delta;        /* 0x020 */
  unsigned char  unk0x028[0x8]; /* 0x028 */
} FT_GlyphSlot_InternalRec;
typedef struct FT_Size_InternalRec_  FT_Size_InternalRec;
typedef struct CFF_IndexRec_
{
  FT_Stream stream;             /* 0x000 */
  FT_ULong start;               /* 0x008 */
  FT_UInt hdr_size;             /* 0x00C */
  FT_UInt count;                /* 0x010 */
  FT_Byte off_size;             /* 0x014 */
  unsigned char  unk0x015[0x3]; /* 0x015 */
  FT_ULong data_offset;         /* 0x018 */
  FT_ULong data_size;           /* 0x01C */
  FT_ULong* offsets;            /* 0x020 */
  FT_Byte* bytes;               /* 0x028 */
} CFF_IndexRec, *CFF_Index;
typedef struct CFF_CharsetRec_
{
  FT_UInt format;               /* 0x000 */
  unsigned char  unk0x004[0xC]; /* 0x004 */
  FT_UShort* cids;              /* 0x010 */
  FT_UInt max_cid;              /* 0x018 */
  FT_UInt num_glyphs;           /* 0x01C */
} CFF_CharsetRec, *CFF_Charset;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_FontRecDictRec_
{
  FT_UInt version;               /* 0x000 */
  unsigned char  unk0x004[0x2C]; /* 0x004 */
  FT_Matrix font_matrix;         /* 0x030 */
  unsigned char  unk0x040[0x4];  /* 0x040 */
  FT_ULong units_per_em;         /* 0x044 */
  FT_Vector font_offset;         /* 0x048 */
  unsigned char  unk0x050[0x34]; /* 0x050 */
  FT_UInt cid_registry;          /* 0x084 */
  unsigned char  unk0x088[0x34]; /* 0x088 */
} CFF_FontRecDictRec, *CFF_FontRecDict;
typedef struct CFF_SubFontRec_* CFF_SubFont;
typedef struct CFF_FDSelectRec_
{
  FT_Byte format;               /* 0x000 */
  unsigned char  unk0x001[0x7]; /* 0x001 */
  FT_Byte* data;                /* 0x008 */
  FT_UInt data_size;            /* 0x010 */
  FT_UInt cache_first;          /* 0x014 */
  FT_UInt cache_count;          /* 0x018 */
  FT_Byte cache_fd;             /* 0x01C */
  unsigned char  unk0x01D[0x3]; /* 0x01D */
} CFF_FDSelectRec, *CFF_FDSelect;
typedef struct CFF_SubFontRec_
{
  CFF_FontRecDictRec font_dict;   /* 0x000 */
  unsigned char  unk0x0BC[0x214]; /* 0x0BC */
} CFF_SubFontRec;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x8];   /* 0x000 */
  FT_Stream stream;               /* 0x008 */
  FT_Memory memory;               /* 0x010 */
  unsigned char  unk0x018[0x8];   /* 0x018 */
  FT_UInt num_glyphs;             /* 0x020 */
  unsigned char  unk0x024[0x4AC]; /* 0x024 */
  CFF_CharsetRec charset;         /* 0x4D0 */
  CFF_IndexRec charstrings_index; /* 0x4F0 */
  unsigned char  unk0x520[0xC0];  /* 0x520 */
  CFF_SubFontRec top_font;        /* 0x5E0 */
  FT_UInt num_subfonts;           /* 0x8B0 */
  unsigned char  unk0x8B4[0x4];   /* 0x8B4 */
  CFF_SubFont subfonts[256];      /* 0x8B8 */
  CFF_FDSelectRec fd_select;      /* 0x10B8 */
  unsigned char  unk0x10D8[0x68]; /* 0x10D8 */
} CFF_FontRec;
typedef struct TT_HoriHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  unsigned char  unk0x008[0x1A]; /* 0x008 */
  FT_UShort number_Of_HMetrics;  /* 0x022 */
  unsigned char  unk0x024[0x14]; /* 0x024 */
} TT_HoriHeader;
typedef struct TT_VertHeader_
{
  unsigned char  unk0x000[0x4];  /* 0x000 */
  FT_Short Ascender;             /* 0x004 */
  FT_Short Descender;            /* 0x006 */
  unsigned char  unk0x008[0x1A]; /* 0x008 */
  FT_UShort number_Of_VMetrics;  /* 0x022 */
  unsigned char  unk0x024[0x14]; /* 0x024 */
} TT_VertHeader;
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
typedef struct TT_FaceRec_
{
  FT_FaceRec root;               /* 0x000 */
  unsigned char  unk0x0D8[0x60]; /* 0x0D8 */
  TT_HoriHeader horizontal;      /* 0x138 */
  unsigned char  unk0x170[0x20]; /* 0x170 */
  FT_Bool vertical_info;         /* 0x190 */
  unsigned char  unk0x191[0x7];  /* 0x191 */
  TT_VertHeader vertical;        /* 0x198 */
  unsigned char  unk0x1D0[0x38]; /* 0x1D0 */
  TT_OS2 os2;                    /* 0x208 */
  unsigned char  unk0x270[0x60]; /* 0x270 */
  void* sfnt;                    /* 0x2D0 */
  unsigned char  unk0x2D8[0x18]; /* 0x2D8 */
  void* psaux;                   /* 0x2F0 */
  unsigned char  unk0x2F8[0xB0]; /* 0x2F8 */
  FT_Generic extra;              /* 0x3A8 */
  unsigned char  unk0x3B8[0xD8]; /* 0x3B8 */
} TT_FaceRec;
typedef TT_Face CFF_Face;
typedef struct CFF_SizeRec_
{
  FT_SizeRec root;              /* 0x000 */
  FT_ULong strike_index;        /* 0x040 */
  unsigned char  unk0x044[0x4]; /* 0x044 */
} CFF_SizeRec, *CFF_Size;
typedef struct CFF_GlyphSlotRec_
{
  FT_GlyphSlotRec root;         /* 0x000 */
  FT_Bool hint;                 /* 0x0F8 */
  FT_Bool scaled;               /* 0x0F9 */
  unsigned char  unk0x0FA[0x2]; /* 0x0FA */
  FT_Fixed x_scale;             /* 0x0FC */
  FT_Fixed y_scale;             /* 0x100 */
  unsigned char  unk0x104[0x4]; /* 0x104 */
} CFF_GlyphSlotRec, *CFF_GlyphSlot;
typedef FT_Error (*TT_Load_SBit_Image_Func)( TT_Face face, FT_ULong strike_index, FT_UInt glyph_index, FT_UInt load_flags, FT_Stream stream, FT_Bitmap *amap, TT_SBit_MetricsRec *ametrics );
typedef void (*TT_Get_Metrics_Func)( TT_Face face, FT_Bool vertical, FT_UInt gindex, FT_Short* abearing, FT_UShort* aadvance );
typedef FT_Error (*TT_Load_Table_Func)( TT_Face face, FT_Stream stream );
typedef struct SFNT_Interface_
{
  unsigned char  unk0x000[0x90];           /* 0x000 */
  TT_Load_SBit_Image_Func load_sbit_image; /* 0x090 */
  unsigned char  unk0x098[0x28];           /* 0x098 */
  TT_Load_Table_Func load_eblc;            /* 0x0C0 */
  unsigned char  unk0x0C8[0x18];           /* 0x0C8 */
  TT_Get_Metrics_Func get_metrics;         /* 0x0E0 */
  unsigned char  unk0x0E8[0x10];           /* 0x0E8 */
} SFNT_Interface;
typedef SFNT_Interface* SFNT_Service;
typedef struct PS_Builder_ PS_Builder;
typedef struct PS_Builder_FuncsRec_
{
  void (*init)( PS_Builder* ps_builder, void* builder, FT_Bool is_t1 ); /* 0x000 */
  void (*done)( PS_Builder* builder );             /* 0x008 */
} PS_Builder_FuncsRec;
struct PS_Builder_
{
  FT_Memory memory;              /* 0x000 */
  FT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Outline* base;              /* 0x020 */
  unsigned char  unk0x028[0x18]; /* 0x028 */
  FT_Vector* left_bearing;       /* 0x040 */
  unsigned char  unk0x048[0x12]; /* 0x048 */
  FT_Bool no_recurse;            /* 0x05A */
  unsigned char  unk0x05B[0x5];  /* 0x05B */
  PS_Builder_FuncsRec funcs;     /* 0x060 */
};
typedef FT_Error (*CFF_Decoder_Get_Glyph_Callback)( TT_Face face, FT_UInt glyph_index, FT_Byte** pointer, FT_ULong* length );
typedef void (*CFF_Decoder_Free_Glyph_Callback)( TT_Face face, FT_Byte** pointer, FT_ULong length );
typedef struct PS_Decoder_
{
  PS_Builder builder;             /* 0x000 */
  unsigned char  unk0x070[0x2C8]; /* 0x070 */
  FT_Pos* glyph_width;            /* 0x338 */
  FT_Bool width_only;             /* 0x340 */
  unsigned char  unk0x341[0x2F];  /* 0x341 */
  FT_UInt num_glyphs;             /* 0x370 */
  unsigned char  unk0x374[0x3C];  /* 0x374 */
  FT_Matrix font_matrix;          /* 0x3B0 */
  FT_Vector font_offset;          /* 0x3C0 */
  unsigned char  unk0x3C8[0x18];  /* 0x3C8 */
} PS_Decoder;
typedef struct CFF_Builder_ CFF_Builder;
typedef struct CFF_Builder_FuncsRec_
{
  void (*init)( CFF_Builder* builder, TT_Face face, CFF_Size size, CFF_GlyphSlot glyph, FT_Bool hinting ); /* 0x000 */
  void (*done)( CFF_Builder* builder );            /* 0x008 */
  unsigned char  unk0x010[0x30];                   /* 0x010 */
} CFF_Builder_FuncsRec;
struct CFF_Builder_
{
  FT_Memory memory;              /* 0x000 */
  TT_Face face;                  /* 0x008 */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Outline* base;              /* 0x020 */
  unsigned char  unk0x028[0x10]; /* 0x028 */
  FT_Vector left_bearing;        /* 0x038 */
  unsigned char  unk0x040[0x1A]; /* 0x040 */
  FT_Bool no_recurse;            /* 0x05A */
  unsigned char  unk0x05B[0x5];  /* 0x05B */
  void* hints_funcs;             /* 0x060 */
  unsigned char  unk0x068[0x8];  /* 0x068 */
  CFF_Builder_FuncsRec funcs;    /* 0x070 */
};
typedef struct CFF_Decoder_
{
  CFF_Builder builder;            /* 0x000 */
  unsigned char  unk0x0B0[0x2B8]; /* 0x0B0 */
  FT_Pos glyph_width;             /* 0x368 */
  unsigned char  unk0x36C[0x5];   /* 0x36C */
  FT_Bool width_only;             /* 0x371 */
  unsigned char  unk0x372[0xAE];  /* 0x372 */
  FT_UInt num_glyphs;             /* 0x420 */
  unsigned char  unk0x424[0x24];  /* 0x424 */
} CFF_Decoder;
typedef const struct CFF_Decoder_FuncsRec_* CFF_Decoder_Funcs;
typedef struct CFF_Decoder_FuncsRec_
{
  void (*init)( CFF_Decoder* decoder, TT_Face face, CFF_Size size, CFF_GlyphSlot slot, FT_Bool hinting, FT_Render_Mode hint_mode, CFF_Decoder_Get_Glyph_Callback get_callback, CFF_Decoder_Free_Glyph_Callback free_callback ); /* 0x000 */
  FT_Error (*prepare)( CFF_Decoder* decoder, CFF_Size size, FT_UInt glyph_index ); /* 0x008 */
  FT_Error (*parse_charstrings)( PS_Decoder* decoder, FT_Byte* charstring_base, FT_ULong charstring_len ); /* 0x010 */
} CFF_Decoder_FuncsRec;
typedef struct PSAux_ServiceRec_
{
  unsigned char  unk0x000[0x30];                   /* 0x000 */
  void (*ps_decoder_init)( PS_Decoder* ps_decoder, void* decoder, FT_Bool is_t1 ); /* 0x030 */
  unsigned char  unk0x038[0x18];                   /* 0x038 */
  const CFF_Decoder_FuncsRec* cff_decoder_funcs;   /* 0x050 */
} PSAux_ServiceRec, *PSAux_Service;


static __forceinline FT_UInt cff_charset_cid_to_gindex(CFF_Charset charset, FT_UInt cid)
{
  FT_UInt  result = 0;

  if ( cid <= charset->max_cid )
    result = charset->cids[cid];

  return result;
}

static __forceinline FT_Byte cff_fd_select_get(CFF_FDSelect fdselect, FT_UInt glyph_index)
{
  FT_Byte  fd = 0;

  /* if there is no FDSelect, return zero               */
  /* Note: CFF2 with just one Font Dict has no FDSelect */
  if ( !fdselect->data )
    goto Exit;

  switch ( fdselect->format )
  {
  case 0:
    fd = fdselect->data[glyph_index];
    break;

  case 3:
    /* first, compare to the cache */
    if ( (FT_UInt)( glyph_index - fdselect->cache_first ) <
                      fdselect->cache_count )
    {
      fd = fdselect->cache_fd;
      break;
    }

    /* then, look up the ranges array */
    {
      FT_Byte*  p       = fdselect->data;
      FT_Byte*  p_limit = AdvG(p, fdselect->data_size);
      FT_Byte   fd2;
      FT_UInt   first, limit;

      first = FT_NEXT_USHORT( p );
      do
      {
        if ( glyph_index < first )
          break;

        fd2   = *p++;
        limit = FT_NEXT_USHORT( p );

        if ( glyph_index < limit )
        {
          fd = fd2;

          /* update cache */
          fdselect->cache_first = first;
          fdselect->cache_count = limit - first;
          fdselect->cache_fd    = fd2;
          break;
        }
        first = limit;

      } while ( p < p_limit );
    }
    break;

  default:
    ;
  }

Exit:
  return fd;
}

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

// FT_Stream_ReadAt
// 0x0000000140966A60
static __declspec(noinline) FT_Error sub_0000000140966A60(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count)
{
  FT_Error  error = FT_Err_Ok;
  FT_ULong  read_bytes;

  if ( pos >= stream->size )
  {
    FT_ERROR(( "sub_0000000140966A60:"
               " invalid i/o; pos = 0x%lx, size = 0x%lx\n",
               pos, stream->size ));

    return FT_Err_Invalid_Stream_Operation;
  }

  if ( stream->read )
    read_bytes = stream->read( stream, pos, buffer, count );
  else
  {
    read_bytes = stream->size - pos;
    if ( read_bytes > count )
      read_bytes = count;

    FT_MEM_COPY( buffer, stream->base + pos, read_bytes );
  }

  stream->pos = pos + read_bytes;

  if ( read_bytes < count )
  {
    FT_ERROR(( "sub_0000000140966A60:"
               " invalid read; expected %lu bytes, got %lu\n",
               count, read_bytes ));

    error = FT_Err_Invalid_Stream_Operation;
  }

  return error;
}

static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count);

static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
  return sub_0000000140966A60( stream, stream->pos, buffer, count );
}

static __forceinline FT_ULong cff_index_read_offset(CFF_Index idx, FT_Error *errorp)
{
  FT_Error   error;
  FT_Stream  stream = idx->stream;
  FT_Byte    tmp[4];
  FT_ULong   result = 0;

  if ( !FT_STREAM_READ( tmp, idx->off_size ) )
  {
    FT_Int  nn;

    for ( nn = 0; nn < idx->off_size; nn++ )
      result = ( result << 8 ) | tmp[nn];
  }

  *errorp = error;
  return result;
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

static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

// FT_Stream_EnterFrame
__forceinline FT_Error call_140966AE0(FT_Stream a0, FT_ULong a1) { return (FT_Error)callee_140966AE0::sub_0000000140966AE0((callee_140966AE0::Object_143201610*)a0, (unsigned int)a1); }


static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes);

static __forceinline FT_Error FT_Stream_ExtractFrame(FT_Stream stream, FT_ULong count, FT_Byte** pbytes)
{
  FT_Error  error;

  error = call_140966AE0( stream, count );
  if ( !error )
  {
    *pbytes = (FT_Byte*)stream->cursor;

    /* equivalent to FT_Stream_ExitFrame(), with no memory block release */
    stream->cursor = NULL;
    stream->limit  = NULL;
  }

  return error;
}

// cff_index_access_element
__forceinline FT_Error call_14096C560(CFF_Index a0, FT_UInt a1, FT_Byte** a2, FT_ULong* a3) { return (FT_Error)callee_14096C560::sub_000000014096C560((callee_14096C560::CFF_Index)a0, (callee_14096C560::FT_UInt)a1, (callee_14096C560::FT_Byte**)a2, (callee_14096C560::FT_ULong*)a3); }


static __forceinline FT_Error cff_get_glyph_data(TT_Face face, FT_UInt glyph_index, FT_Byte** pointer, FT_ULong* length)
{

  {
    CFF_Font  cff = (CFF_Font)(face->extra.data);

    return call_14096C560( &cff->charstrings_index, glyph_index,
                                     pointer, length );
  }
}

static __forceinline void FT_Stream_ReleaseFrame(FT_Stream stream, FT_Byte** pbytes);

static __forceinline void FT_Stream_ReleaseFrame(FT_Stream stream, FT_Byte** pbytes)
{
  if ( stream && stream->read )
  {
    FT_Memory  memory = stream->memory;

    FT_FREE( *pbytes );
  }
  *pbytes = NULL;
}

static __forceinline void cff_index_forget_element(CFF_Index idx, FT_Byte** pbytes)
{
  if ( idx->bytes == 0 )
  {
    FT_Stream  stream = idx->stream;

    FT_FRAME_RELEASE( *pbytes );
  }
}

static __forceinline void cff_free_glyph_data(TT_Face face, FT_Byte** pointer, FT_ULong length)
{
  FT_UNUSED( length );

  {
    CFF_Font  cff = (CFF_Font)(face->extra.data);

    cff_index_forget_element( &cff->charstrings_index, pointer );
  }
}

static __forceinline FT_Long FT_MulFix(FT_Long a_, FT_Long b_)
{

  FT_Int64  ab = (FT_Int64)a_ * (FT_Int64)b_;

  /* this requires arithmetic right shift of signed numbers */
  return (FT_Long)( ( ab + 0x8000L - ( ab < 0 ) ) >> 16 );

}

// FT_Vector_Transform
// 0x0000000140966770
static __declspec(noinline) void sub_0000000140966770(FT_Vector* vector, const FT_Matrix* matrix)
{
  FT_Pos  xz, yz;

  if ( !vector || !matrix )
    return;

  xz = FT_MulFix( vector->x, matrix->xx ) +
       FT_MulFix( vector->y, matrix->xy );

  yz = FT_MulFix( vector->x, matrix->yx ) +
       FT_MulFix( vector->y, matrix->yy );

  vector->x = xz;
  vector->y = yz;
}

static __forceinline void FT_Outline_Transform(const FT_Outline* outline, const FT_Matrix* matrix)
{
  FT_Vector*  vec;
  FT_Vector*  limit;

  if ( !outline || !matrix )
    return;

  vec   = outline->points;
  limit = vec + outline->n_points;

  for ( ; vec < limit; vec++ )
    sub_0000000140966770( vec, matrix );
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

static __forceinline void FT_Outline_Get_CBox(const FT_Outline* outline, FT_BBox *acbox)
{
  FT_Pos  xMin, yMin, xMax, yMax;

  if ( outline && acbox )
  {
    if ( outline->n_points == 0 )
    {
      xMin = 0;
      yMin = 0;
      xMax = 0;
      yMax = 0;
    }
    else
    {
      FT_Vector*  vec   = outline->points;
      FT_Vector*  limit = vec + outline->n_points;

      xMin = xMax = vec->x;
      yMin = yMax = vec->y;
      vec++;

      for ( ; vec < limit; vec++ )
      {
        FT_Pos  x, y;

        x = vec->x;
        if ( x < xMin ) xMin = x;
        if ( x > xMax ) xMax = x;

        y = vec->y;
        if ( y < yMin ) yMin = y;
        if ( y > yMax ) yMax = y;
      }
    }
    acbox->xMin = xMin;
    acbox->xMax = xMax;
    acbox->yMin = yMin;
    acbox->yMax = yMax;
  }
}

static __forceinline void ft_synthesize_vertical_metrics(FT_Glyph_Metrics* metrics, FT_Pos advance)
{
  FT_Pos  height = metrics->height;

  /* compensate for glyph with bbox above/below the baseline */
  if ( metrics->horiBearingY < 0 )
  {
    if ( height < metrics->horiBearingY )
      height = metrics->horiBearingY;
  }
  else if ( metrics->horiBearingY > 0 )
    height -= metrics->horiBearingY;

  /* the factor 1.2 is a heuristical value */
  if ( !advance )
    advance = height * 12 / 10;

  metrics->vertBearingX = metrics->horiBearingX - metrics->horiAdvance / 2;
  metrics->vertBearingY = ( advance - height ) / 2;
  metrics->vertAdvance  = advance;
}

// 0x0000000140969CF0
FT_Error sub_0000000140969CF0(CFF_GlyphSlot glyph, CFF_Size size, FT_UInt glyph_index, FT_Int32 load_flags)
{
  FT_Error     error;
  CFF_Decoder  decoder;
  PS_Decoder   psdecoder;
  TT_Face      face = (TT_Face)glyph->root.face;
  FT_Bool      hinting, scaled, force_scaling;
  CFF_Font     cff  = (CFF_Font)face->extra.data;

  PSAux_Service            psaux         = (PSAux_Service)face->psaux;
  const CFF_Decoder_Funcs  decoder_funcs = psaux->cff_decoder_funcs;

  FT_Matrix    font_matrix;
  FT_Vector    font_offset;

  force_scaling = FALSE;

  /* in a CID-keyed font, consider `glyph_index' as a CID and map */
  /* it immediately to the real glyph_index -- if it isn't a      */
  /* subsetted font, glyph_indices and CIDs are identical, though */
  if ( cff->top_font.font_dict.cid_registry != 0xFFFFU &&
       cff->charset.cids                               )
  {
    /* don't handle CID 0 (.notdef) which is directly mapped to GID 0 */
    if ( glyph_index != 0 )
    {
      glyph_index = cff_charset_cid_to_gindex( &cff->charset,
                                               glyph_index );
      if ( glyph_index == 0 )
        return FT_Err_Invalid_Argument;
    }
  }
  else if ( glyph_index >= cff->num_glyphs )
    return FT_Err_Invalid_Argument;

  if ( load_flags & FT_LOAD_NO_RECURSE )
    load_flags |= FT_LOAD_NO_SCALE | FT_LOAD_NO_HINTING;

  glyph->x_scale = 0x10000L;
  glyph->y_scale = 0x10000L;
  if ( size )
  {
    glyph->x_scale = size->root.metrics.x_scale;
    glyph->y_scale = size->root.metrics.y_scale;
  }

  /* try to load embedded bitmap if any              */
  /*                                                 */
  /* XXX: The convention should be emphasized in     */
  /*      the documents because it can be confusing. */
  if ( size )
  {
    CFF_Face      cff_face = (CFF_Face)size->root.face;
    SFNT_Service  sfnt     = (SFNT_Service)cff_face->sfnt;
    FT_Stream     stream   = cff_face->root.stream;

    if ( size->strike_index != 0xFFFFFFFFUL      &&
         sfnt->load_eblc                         &&
         ( load_flags & FT_LOAD_NO_BITMAP ) == 0 )
    {
      TT_SBit_MetricsRec  metrics;

      error = sfnt->load_sbit_image( face,
                                     size->strike_index,
                                     glyph_index,
                                     (FT_UInt)load_flags,
                                     stream,
                                     &glyph->root.bitmap,
                                     &metrics );

      if ( !error )
      {
        FT_Bool    has_vertical_info;
        FT_UShort  advance;
        FT_Short   dummy;

        glyph->root.outline.n_points   = 0;
        glyph->root.outline.n_contours = 0;

        glyph->root.metrics.width  = (FT_Pos)metrics.width  << 6;
        glyph->root.metrics.height = (FT_Pos)metrics.height << 6;

        glyph->root.metrics.horiBearingX = (FT_Pos)metrics.horiBearingX << 6;
        glyph->root.metrics.horiBearingY = (FT_Pos)metrics.horiBearingY << 6;
        glyph->root.metrics.horiAdvance  = (FT_Pos)metrics.horiAdvance  << 6;

        glyph->root.metrics.vertBearingX = (FT_Pos)metrics.vertBearingX << 6;
        glyph->root.metrics.vertBearingY = (FT_Pos)metrics.vertBearingY << 6;
        glyph->root.metrics.vertAdvance  = (FT_Pos)metrics.vertAdvance  << 6;

        glyph->root.format = FT_GLYPH_FORMAT_BITMAP;

        if ( load_flags & FT_LOAD_VERTICAL_LAYOUT )
        {
          glyph->root.bitmap_left = metrics.vertBearingX;
          glyph->root.bitmap_top  = metrics.vertBearingY;
        }
        else
        {
          glyph->root.bitmap_left = metrics.horiBearingX;
          glyph->root.bitmap_top  = metrics.horiBearingY;
        }

        /* compute linear advance widths */

        (void)( (SFNT_Service)face->sfnt )->get_metrics( face, 0,
                                                         glyph_index,
                                                         &dummy,
                                                         &advance );
        glyph->root.linearHoriAdvance = advance;

        has_vertical_info = FT_BOOL(
                              face->vertical_info                   &&
                              face->vertical.number_Of_VMetrics > 0 );

        /* get the vertical metrics from the vmtx table if we have one */
        if ( has_vertical_info )
        {
          (void)( (SFNT_Service)face->sfnt )->get_metrics( face, 1,
                                                           glyph_index,
                                                           &dummy,
                                                           &advance );
          glyph->root.linearVertAdvance = advance;
        }
        else
        {
          /* make up vertical ones */
          if ( face->os2.version != 0xFFFFU )
            glyph->root.linearVertAdvance = (FT_Pos)
              ( face->os2.sTypoAscender - face->os2.sTypoDescender );
          else
            glyph->root.linearVertAdvance = (FT_Pos)
              ( face->horizontal.Ascender - face->horizontal.Descender );
        }

        return error;
      }
    }
  }

  /* return immediately if we only want the embedded bitmaps */
  if ( load_flags & FT_LOAD_SBITS_ONLY )
    return FT_Err_Invalid_Argument;

  /* if we have a CID subfont, use its matrix (which has already */
  /* been multiplied with the root matrix)                       */

  /* this scaling is only relevant if the PS hinter isn't active */
  if ( cff->num_subfonts )
  {
    FT_Long  top_upm, sub_upm;
    FT_Byte  fd_index = cff_fd_select_get( &cff->fd_select,
                                           glyph_index );

    if ( fd_index >= cff->num_subfonts )
      fd_index = (FT_Byte)( cff->num_subfonts - 1 );

    top_upm = (FT_Long)cff->top_font.font_dict.units_per_em;
    sub_upm = (FT_Long)cff->subfonts[fd_index]->font_dict.units_per_em;

    font_matrix = cff->subfonts[fd_index]->font_dict.font_matrix;
    font_offset = cff->subfonts[fd_index]->font_dict.font_offset;

    if ( top_upm != sub_upm )
    {
      glyph->x_scale = sub_0000000140962BD0( glyph->x_scale, top_upm, sub_upm );
      glyph->y_scale = sub_0000000140962BD0( glyph->y_scale, top_upm, sub_upm );

      force_scaling = TRUE;
    }
  }
  else
  {
    font_matrix = cff->top_font.font_dict.font_matrix;
    font_offset = cff->top_font.font_dict.font_offset;
  }

  glyph->root.outline.n_points   = 0;
  glyph->root.outline.n_contours = 0;

  /* top-level code ensures that FT_LOAD_NO_HINTING is set */
  /* if FT_LOAD_NO_SCALE is active                         */
  hinting = FT_BOOL( ( load_flags & FT_LOAD_NO_HINTING ) == 0 );
  scaled  = FT_BOOL( ( load_flags & FT_LOAD_NO_SCALE   ) == 0 );

  glyph->hint        = hinting;
  glyph->scaled      = scaled;
  glyph->root.format = FT_GLYPH_FORMAT_OUTLINE;  /* by default */

  {

    FT_Byte*  charstring;
    FT_ULong  charstring_len;

      // non-original: an empty loop that leaves no code; it settles which registers one comparison of two shorts uses
    if (glyph) { for (int nOnce = 1; nOnce; --nOnce) { } }
    decoder_funcs->init( &decoder, face, size, glyph, hinting,
                         FT_LOAD_TARGET_MODE( load_flags ),
                         cff_get_glyph_data,
                         cff_free_glyph_data );

    /* this is for pure CFFs */
    if ( load_flags & FT_LOAD_ADVANCE_ONLY )
      decoder.width_only = TRUE;

    decoder.builder.no_recurse =
      (FT_Bool)( load_flags & FT_LOAD_NO_RECURSE );

    /* now load the unscaled outline */
    error = cff_get_glyph_data( face, glyph_index,
                                &charstring, &charstring_len );
    if ( error )
      goto Glyph_Build_Finished;

    error = decoder_funcs->prepare( &decoder, size, glyph_index );
    if ( error )
      goto Glyph_Build_Finished;

    {
      psaux->ps_decoder_init( &psdecoder, &decoder, FALSE );

      error = decoder_funcs->parse_charstrings( &psdecoder,
                                                charstring,
                                                charstring_len );

      /* Adobe's engine uses 16.16 numbers everywhere;              */
      /* as a consequence, glyphs larger than 2000ppem get rejected */
      if ( FT_ERR_EQ( error, Glyph_Too_Big ) )
      {
        /* this time, we retry unhinted and scale up the glyph later on */
        /* (the engine uses and sets the hardcoded value 0x10000 / 64 = */
        /* 0x400 for both `x_scale' and `y_scale' in this case)         */
        hinting       = FALSE;
        force_scaling = TRUE;
        glyph->hint   = hinting;

        error = decoder_funcs->parse_charstrings( &psdecoder,
                                                  charstring,
                                                  charstring_len );
      }
    }

    cff_free_glyph_data( face, &charstring, charstring_len );

    if ( error )
      goto Glyph_Build_Finished;

    /* We set control_data and control_len if charstrings is loaded. */
    /* See how charstring loads at call_14096C560() in     */
    /* cffload.c.                                                    */
    {
      CFF_Index  csindex = &cff->charstrings_index;

      if ( csindex->offsets )
      {
        glyph->root.control_data = csindex->bytes +
                                   csindex->offsets[glyph_index] - 1;
        glyph->root.control_len  = (FT_Long)charstring_len;
      }
    }

Glyph_Build_Finished:
    /* save new glyph tables, if no error */
    if ( !error )
      decoder.builder.funcs.done( &decoder.builder );
    /* XXX: anything to do for broken glyph entry? */
  }

  if ( !error )
  {
    /* Now, set the metrics -- this is rather simple, as   */
    /* the left side bearing is the xMin, and the top side */
    /* bearing the yMax.                                   */

    /* For composite glyphs, return only left side bearing and */
    /* advance width.                                          */
    if ( load_flags & FT_LOAD_NO_RECURSE )
    {
      FT_Slot_Internal  internal = glyph->root.internal;

      glyph->root.metrics.horiBearingX = decoder.builder.left_bearing.x;
      glyph->root.metrics.horiAdvance  = decoder.glyph_width;
      internal->glyph_matrix           = font_matrix;
      internal->glyph_delta            = font_offset;
      internal->glyph_transformed      = 1;
    }
    else
    {
      FT_BBox            cbox;
      FT_Glyph_Metrics*  metrics = &glyph->root.metrics;
      FT_Bool            has_vertical_info;

      if ( face->horizontal.number_Of_HMetrics )
      {
        FT_Short   horiBearingX = 0;
        FT_UShort  horiAdvance  = 0;

        ( (SFNT_Service)face->sfnt )->get_metrics( face, 0,
                                                   glyph_index,
                                                   &horiBearingX,
                                                   &horiAdvance );
        metrics->horiAdvance          = horiAdvance;
        metrics->horiBearingX         = horiBearingX;
        glyph->root.linearHoriAdvance = horiAdvance;
      }
      else
      {
        /* copy the _unscaled_ advance width */
        metrics->horiAdvance          = decoder.glyph_width;
        glyph->root.linearHoriAdvance = decoder.glyph_width;
      }

      glyph->root.internal->glyph_transformed = 0;

      has_vertical_info = FT_BOOL( face->vertical_info                   &&
                                   face->vertical.number_Of_VMetrics > 0 );

      /* get the vertical metrics from the vmtx table if we have one */
      if ( has_vertical_info )
      {
        FT_Short   vertBearingY = 0;
        FT_UShort  vertAdvance  = 0;

        ( (SFNT_Service)face->sfnt )->get_metrics( face, 1,
                                                   glyph_index,
                                                   &vertBearingY,
                                                   &vertAdvance );
        metrics->vertBearingY = vertBearingY;
        metrics->vertAdvance  = vertAdvance;
      }
      else
      {
        /* make up vertical ones */
        if ( face->os2.version != 0xFFFFU )
          metrics->vertAdvance = (FT_Pos)( face->os2.sTypoAscender -
                                           face->os2.sTypoDescender );
        else
          metrics->vertAdvance = (FT_Pos)( face->horizontal.Ascender -
                                           face->horizontal.Descender );
      }

      // non-original: an empty loop that leaves no code; it settles the order of the loads in the products behind it
      if (metrics) { for (int nOnce = 1; nOnce; --nOnce) { } }
      glyph->root.linearVertAdvance = metrics->vertAdvance;

      glyph->root.format = FT_GLYPH_FORMAT_OUTLINE;

      glyph->root.outline.flags = 0;
      if ( size && size->root.metrics.y_ppem < 24 )
        glyph->root.outline.flags |= FT_OUTLINE_HIGH_PRECISION;

      glyph->root.outline.flags |= FT_OUTLINE_REVERSE_FILL;

      /* apply the font matrix, if any */
      if ( font_matrix.xx != 0x10000L || font_matrix.yy != 0x10000L ||
           font_matrix.xy != 0        || font_matrix.yx != 0        )
      {
        FT_Outline_Transform( &glyph->root.outline, &font_matrix );

        metrics->horiAdvance = FT_MulFix( metrics->horiAdvance,
                                          font_matrix.xx );
        metrics->vertAdvance = FT_MulFix( metrics->vertAdvance,
                                          font_matrix.yy );
      }

      if ( font_offset.x || font_offset.y )
      {
        FT_Outline_Translate( &glyph->root.outline,
                              font_offset.x,
                              font_offset.y );

        metrics->horiAdvance += font_offset.x;
        metrics->vertAdvance += font_offset.y;
      }

      if ( ( load_flags & FT_LOAD_NO_SCALE ) == 0 || force_scaling )
      {
        /* scale the outline and the metrics */
        FT_Int       n;
        FT_Outline*  cur     = &glyph->root.outline;
        FT_Vector*   vec     = cur->points;
        FT_Fixed     x_scale = glyph->x_scale;
        FT_Fixed     y_scale = glyph->y_scale;

        /* First of all, scale the points */
        if ( !hinting || !decoder.builder.hints_funcs )
          for ( n = cur->n_points; n > 0; n--, vec++ )
          {
            vec->x = FT_MulFix( vec->x, x_scale );
            vec->y = FT_MulFix( vec->y, y_scale );
          }

        /* Then scale the metrics */
        metrics->horiAdvance = FT_MulFix( metrics->horiAdvance, x_scale );
        metrics->vertAdvance = FT_MulFix( metrics->vertAdvance, y_scale );
      }

      /* compute the other metrics */
      FT_Outline_Get_CBox( &glyph->root.outline, &cbox );

      metrics->width  = cbox.xMax - cbox.xMin;
      metrics->height = cbox.yMax - cbox.yMin;

      metrics->horiBearingX = cbox.xMin;
      metrics->horiBearingY = cbox.yMax;

      if ( has_vertical_info )
        metrics->vertBearingX = metrics->horiBearingX -
                                  metrics->horiAdvance / 2;
      else
      {
        if ( load_flags & FT_LOAD_VERTICAL_LAYOUT )
          ft_synthesize_vertical_metrics( metrics,
                                          metrics->vertAdvance );
      }
    }
  }

  return error;
}
