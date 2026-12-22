// FreeType ps_hint_table_alloc (pshinter/pshrec.c) with ps_hint_table_ensure and FT_RENEW_ARRAY (ft_mem_realloc,
// ft_mem_qrealloc, ft_mem_free from ftutil.c) inlined: appends a zeroed hint, growing the table to the next multiple
// of eight.
#include <string.h>

typedef int FT_Error;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef void* FT_Pointer;

#define FT_INT_MAX 0x7FFFFFFF

typedef struct FT_MemoryRec_* FT_Memory;
typedef void* (*FT_Alloc_Func)(FT_Memory memory, long size);
typedef void (*FT_Free_Func)(FT_Memory memory, void* block);
typedef void* (*FT_Realloc_Func)(FT_Memory memory, long cur_size, long new_size, void* block);

struct FT_MemoryRec_
{
    void* user;
    FT_Alloc_Func alloc;
    FT_Free_Func free;
    FT_Realloc_Func realloc;
};

typedef struct PS_HintRec_
{
    FT_Int pos;
    FT_Int len;
    FT_UInt flags;
} PS_HintRec, *PS_Hint;

typedef struct PS_Hint_TableRec_
{
    FT_UInt num_hints;
    FT_UInt max_hints;
    PS_Hint hints;
} PS_Hint_TableRec, *PS_Hint_Table;

static __forceinline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}

static __forceinline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    if (cur_count < 0 || new_count < 0 || item_size < 0)
    {
        error = 6; /* Invalid_Argument */
    }
    else if (new_count == 0 || item_size == 0)
    {
        ft_mem_free(memory, block);
        block = NULL;
    }
    else if (new_count > FT_INT_MAX / item_size)
    {
        error = 10; /* Array_Too_Large */
    }
    else if (cur_count == 0)
    {
        block = memory->alloc(memory, new_count * item_size);
        if (block == NULL)
            error = 0x40; /* Out_Of_Memory */
    }
    else
    {
        FT_Pointer block2;
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;

        block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = 0x40; /* Out_Of_Memory */
        else
            block = block2;
    }

    *p_error = error;
    return block;
}

static __forceinline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (new_count - cur_count) * item_size);

    *p_error = error;
    return block;
}

static __forceinline FT_Error ps_hint_table_ensure(PS_Hint_Table table, FT_UInt count, FT_Memory memory)
{
    FT_UInt old_max = table->max_hints;
    FT_UInt new_max = count;
    FT_Error error = 0;

    if (new_max > old_max)
    {
        /* try to grow the table */
        new_max = (new_max + 7) & ~7U;
        table->hints = (PS_Hint)ft_mem_realloc(memory, sizeof(*table->hints), (FT_Long)old_max, (FT_Long)new_max, table->hints, &error);
        if (!error)
            table->max_hints = new_max;
    }
    return error;
}

// 0x0000000140A02310
FT_Error sub_0000000140A02310(PS_Hint_Table table, FT_Memory memory, PS_Hint* ahint)
{
    FT_Error error = 0;
    FT_UInt count;
    PS_Hint hint = NULL;

    count = table->num_hints;
    count++;

    if (count >= table->max_hints)
    {
        error = ps_hint_table_ensure(table, count, memory);
        if (error)
            goto Exit;
    }

    hint = table->hints + count - 1;
    hint->pos = 0;
    hint->len = 0;
    hint->flags = 0;

    table->num_hints = count;

Exit:
    *ahint = hint;
    return error;
}
