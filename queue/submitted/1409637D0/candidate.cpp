// FT_Stream_New from the published source of FreeType 2.9.1 (src/base/ftobjs.c, src/base/ftutil.c),
// with its record types cut down to the fields used here. It is FreeType's own code, not a reconstruction.
// Copyright 1996-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// Copyright 2002-2018 by David Turner, Robert Wilhelm, and Werner Lemberg.
// This file is part of the FreeType project, and may only be used, modified, and distributed under the terms of the
// FreeType project license (NOTICE-FreeType.txt).

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

template <typename T>
__forceinline T* cplusplus_typeof( T*, void* v ) { return static_cast<T*>( v ); }

#define NULL  0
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
#define FT_OPEN_MEMORY    0x1
#define FT_BEGIN_STMNT  do {
#define FT_END_STMNT    } while ( 0 )
#define FT_MEM_FREE( ptr )                \
          FT_BEGIN_STMNT                  \
            ft_mem_free( memory, (ptr) ); \
            (ptr) = NULL;                 \
          FT_END_STMNT
#define FT_FREE( ptr )  FT_MEM_FREE( ptr )

enum
{
  FT_Err_Ok = 0,
  FT_Err_Invalid_Argument = 6,
  FT_Err_Invalid_Library_Handle = 0x21,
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
typedef void (*FT_Stream_CloseFunc)( FT_Stream stream );
typedef struct FT_StreamRec_
{
  unsigned char* base;           /* 0x000 */
  unsigned long size;            /* 0x008 */
  unsigned long pos;             /* 0x00C */
  unsigned char  unk0x010[0x10]; /* 0x010 */
  FT_Stream_IoFunc read;         /* 0x020 */
  FT_Stream_CloseFunc close;     /* 0x028 */
  FT_Memory memory;              /* 0x030 */
  unsigned char* cursor;         /* 0x038 */
  unsigned char  unk0x040[0x8];  /* 0x040 */
} FT_StreamRec;
typedef unsigned __int64 size_t;
typedef unsigned char FT_Byte;
typedef unsigned int FT_UInt;
typedef signed long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
typedef void* FT_Pointer;
typedef size_t FT_Offset;
typedef struct FT_LibraryRec_ *FT_Library;
typedef struct FT_Open_Args_
{
  FT_UInt flags;                 /* 0x000 */
  unsigned char  unk0x004[0x4];  /* 0x004 */
  const FT_Byte* memory_base;    /* 0x008 */
  FT_Long memory_size;           /* 0x010 */
  unsigned char  unk0x014[0x2C]; /* 0x014 */
} FT_Open_Args;
typedef struct FT_LibraryRec_
{
  FT_Memory memory;               /* 0x000 */
  unsigned char  unk0x008[0x158]; /* 0x008 */
} FT_LibraryRec;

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


static __forceinline void ft_mem_free(FT_Memory memory, const void *P);

static __forceinline void ft_mem_free(FT_Memory memory, const void *P)
{
  if ( P )
    memory->free( memory, (void*)P );
}

// `__restrict` on `args` is not in FreeType's source; it says what link-time code generation knew. Proof that nothing written here overlaps
// `args`: the function has one call, 0x140964A62 in 0x140964A00 (ft_open_face_internal), and its address is taken nowhere in the image. That
// caller passes on its own `args`, and it too has one call, 0x140663C66 in 0x140663A80, and no taken address: there `args` is a local record
// (`lea rdx, [rsp+30h]` at 0x140663C4E). What is written here is the stream record that has just been allocated, and *astream, which is
// 0x140964A00's own local ([rsp+98h]).
// 0x00000001409637D0
FT_Error sub_00000001409637D0(FT_Library library, const FT_Open_Args* __restrict args, FT_Stream *astream)
{
  FT_Error   error;
  FT_Memory  memory;
  FT_Stream  stream = NULL;

  *astream = NULL;

  if ( !library )
    return FT_Err_Invalid_Library_Handle;

  if ( !args )
    return FT_Err_Invalid_Argument;

  memory = library->memory;

  if ( FT_NEW( stream ) )
    goto Exit;

  stream->memory = memory;

  if ( args->flags & FT_OPEN_MEMORY )
  {
    /* create a memory-based stream: FT_Stream_OpenMemory written out here */
    stream->base   = (FT_Byte*)args->memory_base;
    stream->size   = (FT_ULong)args->memory_size;
    stream->pos    = 0;
    stream->cursor = NULL;
    stream->read   = NULL;
    stream->close  = NULL;
  }

  else
    error = FT_Err_Invalid_Argument;

  if ( error )
    FT_FREE( stream );
  else
    stream->memory = memory;  /* just to be certain */

  *astream = stream;

Exit:
  return error;
}
