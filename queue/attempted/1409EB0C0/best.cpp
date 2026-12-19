// FreeType: grows a 4-byte-element array to new_max entries with FT_RENEW_ARRAY (ft_mem_realloc and ft_mem_qrealloc
// from ftutil.c inlined; FreeType licence). The owner's array lives at +0x30, its size at +0x2C, its memory at +0x38.
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);

typedef int FT_Error;
typedef long FT_Long;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef void* FT_Pointer;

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

#define FT_Err_Ok                   0x00
#define FT_Err_Invalid_Argument     0x06
#define FT_Err_Array_Too_Large      0x0A
#define FT_Err_Out_Of_Memory        0x40
#define FT_INT_MAX                  0x7FFFFFFF

inline void ft_mem_free(FT_Memory memory, const void* P)
{
    if (P)
        memory->free(memory, (void*)P);
}

inline FT_Pointer ft_mem_qrealloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = FT_Err_Ok;

    if (cur_count < 0 || new_count < 0 || item_size < 0)
    {
        error = FT_Err_Invalid_Argument;
    }
    else if (new_count == 0 || item_size == 0)
    {
        ft_mem_free(memory, block);
        block = nullptr;
    }
    else if (new_count > FT_INT_MAX / item_size)
    {
        error = FT_Err_Array_Too_Large;
    }
    else if (cur_count == 0)
    {
        block = memory->alloc(memory, new_count * item_size);
        if (block == nullptr)
            error = FT_Err_Out_Of_Memory;
    }
    else
    {
        FT_Pointer block2;
        FT_Long cur_size = cur_count * item_size;
        FT_Long new_size = new_count * item_size;

        block2 = memory->realloc(memory, cur_size, new_size, block);
        if (!block2)
            error = FT_Err_Out_Of_Memory;
        else
            block = block2;
    }

    *p_error = error;
    return block;
}

inline FT_Pointer ft_mem_realloc(FT_Memory memory, FT_Long item_size, FT_Long cur_count, FT_Long new_count, void* block, FT_Error* p_error)
{
    FT_Error error = FT_Err_Ok;

    block = ft_mem_qrealloc(memory, item_size, cur_count, new_count, block, &error);
    if (!error && block && new_count > cur_count)
        memset((char*)block + cur_count * item_size, 0, (new_count - cur_count) * item_size);

    *p_error = error;
    return block;
}

#define FT_RENEW_ARRAY(ptr, curcnt, newcnt) \
    ((ptr) = (decltype(ptr))ft_mem_realloc(memory, sizeof(*(ptr)), (FT_Long)(curcnt), (FT_Long)(newcnt), (ptr), &error), error != 0)

struct Owner_1409EB0C0
{
    unsigned char pad00[0x2C];
    FT_UInt max;                            // 0x2C
    FT_UInt* items;                         // 0x30
    FT_Memory memory;                       // 0x38
};

// 0x00000001409EB0C0
FT_Error sub_00000001409EB0C0(Owner_1409EB0C0* owner, FT_UInt new_max, FT_Memory memory)
{
    FT_Error error = FT_Err_Ok;
    FT_UInt old_max = owner->max;

    if (new_max > old_max)
    {
        owner->memory = memory;
        if (FT_RENEW_ARRAY(owner->items, old_max, new_max))
            return error;
        owner->max = new_max;
    }
    return FT_Err_Ok;
}
