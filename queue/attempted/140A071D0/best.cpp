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
    unsigned char* base;            // 0x00
    unsigned long size;             // 0x08
    unsigned long pos;              // 0x0C
    void* descriptor;               // 0x10
    void* pathname;                 // 0x18
    FT_Stream_IoFunc read;          // 0x20
    void* close;                    // 0x28
    FT_Memory memory;               // 0x30
    unsigned char* cursor;          // 0x38
    unsigned char* limit;           // 0x40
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

// 0x0000000140A071D0
FT_UShort* sub_0000000140A071D0(FT_Stream stream, FT_ULong size, FT_UInt* point_cnt)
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
