extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

typedef int FT_Error;
typedef long FT_Long;
typedef unsigned int FT_UInt;
typedef unsigned char FT_Byte;

typedef struct FT_MemoryRec_* FT_Memory;
struct FT_MemoryRec_
{
    void* user;
    void* (*alloc)(FT_Memory memory, long size);
    void (*free)(FT_Memory memory, void* block);
    void* (*realloc)(FT_Memory memory, long cur_size, long new_size, void* block);
};

struct PS_MaskRec_
{
    FT_UInt num_bits;
    FT_UInt max_bits;
    FT_Byte* bytes;
    FT_UInt end_point;
};
typedef PS_MaskRec_* PS_Mask;

struct PS_Mask_TableRec_
{
    FT_UInt num_masks;
    FT_UInt max_masks;
    PS_Mask masks;
};
typedef PS_Mask_TableRec_* PS_Mask_Table;

static __forceinline void* ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;
    if (cur_count < 0 || new_count < 0 || item_size < 0)
        error = 6;
    else if (new_count == 0 || item_size == 0)
    {
        if (block)
            memory->free(memory, block);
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
            error = 64;
    }
    else
    {
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;
        void* block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = 64;
        else
            block = block2;
    }
    *p_error = error;
    return block;
}

static __forceinline void* ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = 0;
    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (new_count - cur_count) * item_size);
    *p_error = error;
    return block;
}

static __forceinline FT_Error ps_mask_table_ensure(PS_Mask_Table table, FT_UInt count, FT_Memory memory)
{
    FT_UInt old_max = table->max_masks;
    FT_UInt new_max = count;
    FT_Error error = 0;
    if (new_max > old_max)
    {
        new_max = (new_max + 7) & ~7u;
        table->masks = (PS_Mask)ft_mem_realloc(memory, sizeof(*table->masks), old_max, new_max, table->masks, &error);
        if (!error)
            table->max_masks = new_max;
    }
    return error;
}

// FreeType ps_mask_table_alloc: appends an empty hint mask, growing the table by eights.
// 0x0000000140A025D0
FT_Error sub_0000000140A025D0(PS_Mask_Table table, FT_Memory memory, PS_Mask* amask)
{
    FT_UInt count;
    FT_Error error = 0;
    PS_Mask mask = 0;

    count = table->num_masks;
    count++;

    if (count > table->max_masks)
    {
        error = ps_mask_table_ensure(table, count, memory);
        if (error)
            goto Exit;
    }

    mask = table->masks + count - 1;
    mask->num_bits = 0;
    mask->end_point = 0;
    table->num_masks = count;

Exit:
    *amask = mask;
    return error;
}
