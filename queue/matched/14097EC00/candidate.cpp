typedef unsigned char FT_Byte;
typedef int FT_Int;
typedef int FT_Error;
typedef long FT_Long;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef unsigned long long FT_Offset;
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
// FreeType ft_mem_qrealloc / ft_mem_realloc (ftutil.c)
static inline void* ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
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
    else if (new_count > 0x7FFFFFFF / item_size)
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
        void* block2;
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;

        block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = 0x40;
        else
            block = block2;
    }

    *p_error = error;
    return block;
}
static inline void* ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (new_count - cur_count) * item_size);

    *p_error = error;
    return block;
}
#define FT_MEM_SET_ERROR(cond) ((cond), error != 0)
#define FT_NEW_ARRAY(ptr, count) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, sizeof(*(ptr)), 0, (FT_Long)(count), 0, &error))



// FreeType PS_Table_FuncsRec (psaux.h)
struct PS_Table_FuncsRec_FT
{
    void* init;                             // 0x00
    void* done;                             // 0x08
    void* add;                              // 0x10
    void* release;                          // 0x18
};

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
    PS_Table_FuncsRec_FT funcs;             // 0x40
};
typedef PS_TableRec_FT* PS_Table;

// FreeType ps_table_funcs (psauxmod.c)
extern const PS_Table_FuncsRec_FT g_000000014157E450;   // 0x000000014157E450

// FreeType ps_table_new (psobjs.c)
// 0x000000014097EC00
FT_Error sub_000000014097EC00(PS_Table table, FT_Int count, FT_Memory memory)
{
    FT_Error error;

    table->memory = memory;
    if (FT_NEW_ARRAY(table->elements, count) ||
        FT_NEW_ARRAY(table->lengths, count))
        goto Exit;

    table->max_elems = count;
    table->init = 0xDEADBEEFUL;
    table->num_elems = 0;
    table->block = 0;
    table->capacity = 0;
    table->cursor = 0;

    *(PS_Table_FuncsRec_FT*)&table->funcs = g_000000014157E450;

Exit:
    if (error)
        FT_FREE(table->elements);

    return error;
}
