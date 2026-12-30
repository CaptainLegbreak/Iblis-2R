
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
// iblis: differs FreeType prototype; this unit spells the record types its own way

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
// cff_index_get_name from the published source of FreeType 2.9.1 (src/cff/cffload.c, src/base/ftutil.c, src/base/ftstream.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2000-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memcpy(void* pDest, const void* pSource, unsigned long long nSize);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
inline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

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
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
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
#define FT_FRAME_RELEASE( bytes )                                         \
          FT_DEBUG_INNER( FT_Stream_ReleaseFrame( stream,                 \
                                                  (FT_Byte**)&(bytes) ) )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Stream_Operation = 0x55,
  FT_Err_Out_Of_Memory = 0x40
};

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
typedef unsigned __int64 size_t;
typedef unsigned char FT_Byte;
typedef char FT_String;
typedef signed int FT_Int;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct CFF_IndexRec_
{
  FT_Stream stream;             /* 0x000 */
  FT_ULong start;               /* 0x008 */
  FT_UInt hdr_size;             /* 0x00C */
  FT_UInt count;                /* 0x010 */
  FT_Byte off_size;             /* 0x014 */
  unsigned char  unk0x015[0x3]; /* 0x015 */
  FT_ULong data_offset;         /* 0x018 */
  unsigned char  unk0x01C[0x4]; /* 0x01C */
  FT_ULong* offsets;            /* 0x020 */
  FT_Byte* bytes;               /* 0x028 */
} CFF_IndexRec, *CFF_Index;
typedef struct CFF_FontRec_* CFF_Font;
typedef struct CFF_FontRec_
{
  unsigned char  unk0x000[0x8];    /* 0x000 */
  FT_Stream stream;                /* 0x008 */
  FT_Memory memory;                /* 0x010 */
  unsigned char  unk0x018[0x18];   /* 0x018 */
  CFF_IndexRec name_index;         /* 0x030 */
  unsigned char  unk0x060[0x10E0]; /* 0x060 */
} CFF_FontRec;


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

static __forceinline FT_Error FT_Stream_ReadAt(FT_Stream stream, FT_ULong pos, FT_Byte* buffer, FT_ULong count)
{
  FT_Error  error = FT_Err_Ok;
  FT_ULong  read_bytes;

  if ( pos >= stream->size )
  {
    FT_ERROR(( "FT_Stream_ReadAt:"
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
    FT_ERROR(( "FT_Stream_ReadAt:"
               " invalid read; expected %lu bytes, got %lu\n",
               count, read_bytes ));

    error = FT_Err_Invalid_Stream_Operation;
  }

  return error;
}

static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count);

static __forceinline FT_Error FT_Stream_Read(FT_Stream stream, FT_Byte* buffer, FT_ULong count)
{
  return FT_Stream_ReadAt( stream, stream->pos, buffer, count );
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

// 0x000000014096C790
FT_String* sub_000000014096C790(CFF_Font font, FT_UInt element)
{
  CFF_Index   idx = &font->name_index;
  FT_Memory   memory;
  FT_Byte*    bytes;
  FT_ULong    byte_len;
  FT_Error    error;
  FT_String*  name = 0;

  if ( !idx->stream )  /* CFF2 does not include a name index */
    goto Exit;

  memory = idx->stream->memory;

  error = call_14096C560( idx, element, &bytes, &byte_len );
  if ( error )
    goto Exit;

  if ( !FT_ALLOC( name, byte_len + 1 ) )
  {
    if ( byte_len )
      FT_MEM_COPY( name, bytes, byte_len );
    name[byte_len] = 0;
  }
  cff_index_forget_element( idx, &bytes );

Exit:
  return name;
}
