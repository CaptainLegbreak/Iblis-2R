typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_Offset;
typedef long long FT_PtrDist;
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
// FreeType ft_mem_qalloc / ft_mem_alloc (ftutil.c), inlined by LTCG
static __forceinline void* ft_mem_qalloc(FT_Memory memory, long size, int* p_error)
{
    int error = 0;
    void* block = 0;
    if (size > 0)
    {
        block = memory->alloc(memory, size);
        if (!block)
            error = 0x40;
    }
    else if (size < 0)
        error = 6;
    *p_error = error;
    return block;
}
static __forceinline void* ft_mem_alloc(FT_Memory memory, long size, int* p_error)
{
    int error;
    void* block = ft_mem_qalloc(memory, size, &error);
    if (!error && size > 0)
        memset(block, 0, (unsigned long long)size);
    *p_error = error;
    return block;
}
#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_ALLOC(ptr, size) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_alloc(memory, (long)(size), &error))

extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)
#define FT_MEM_COPY(dest, source, count) memcpy(dest, source, (unsigned long long)(count))

// FreeType PS_TableRec (psaux.h)
struct PS_TableRec_FT
{
    FT_Byte* block;                         // 0x00
    FT_Offset cursor;                       // 0x08
    FT_Offset capacity;                     // 0x10
    FT_ULong init;                          // 0x18
    FT_Int max_elems;                       // 0x1C
    FT_Int num_elems;                       // 0x20
    FT_Byte** elements;                     // 0x28
    FT_UInt* lengths;                       // 0x30
    FT_Memory memory;                       // 0x38
    void* funcs;                            // 0x40
};
typedef PS_TableRec_FT* PS_Table;

// FreeType shift_elements (psobjs.c)
static __forceinline void shift_elements(PS_Table table, FT_Byte* old_base)
{
    FT_PtrDist delta = table->block - old_base;
    FT_Byte** offset = table->elements;
    FT_Byte** limit = offset + table->max_elems;

    for (; offset < limit; offset++)
    {
        if (offset[0])
            offset[0] += delta;
    }
}

// FreeType ps_table_done (psobjs.c)
// 0x000000014097EEE0
void sub_000000014097EEE0(PS_Table table)
{
    FT_Memory memory = table->memory;
    FT_Error error;
    FT_Byte* old_base = table->block;

    /* should never fail, because rec.cursor <= rec.size */
    if (!old_base)
        return;

    if (FT_ALLOC(table->block, table->cursor))
        return;
    FT_MEM_COPY(table->block, old_base, table->cursor);
    shift_elements(table, old_base);

    table->capacity = table->cursor;
    FT_FREE(old_base);

    (void)error;
}
