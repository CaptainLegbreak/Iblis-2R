typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef int FT_Error;
typedef long FT_Long;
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


#define FT_REALLOC(ptr, cursz, newsz) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, 1, (FT_Long)(cursz), (FT_Long)(newsz), (ptr), &error))
#define FT_LONG_MAX 0x7FFFFFFFL
#define CF2_SET_ERROR(error, e) ((error) && *(error) == 0 ? *(error) = (e) : 0)

// FreeType CF2_ArrStackRec (psarrst.h)
struct CF2_ArrStackRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_Error* error;                        // 0x08
    size_t sizeItem;                        // 0x10
    size_t allocated;                       // 0x18
    size_t chunk;                           // 0x20
    size_t count;                           // 0x28
    size_t totalSize;                       // 0x30
    void* ptr;                              // 0x38
};
typedef CF2_ArrStackRec_FT* CF2_ArrStack;

// FreeType cf2_arrstack_setNumElements (psarrst.c)
// 0x0000000140982380
FT_Bool sub_0000000140982380(CF2_ArrStack arrstack, size_t numElements)
{
    {
        FT_Error error = 0;                 /* for FT_REALLOC */
        FT_Memory memory = arrstack->memory; /* for FT_REALLOC */

        size_t newSize = numElements * arrstack->sizeItem;

        if (numElements > FT_LONG_MAX / arrstack->sizeItem)
            goto exit;

        if (!FT_REALLOC(arrstack->ptr, arrstack->totalSize, newSize))
        {
            arrstack->allocated = numElements;
            arrstack->totalSize = newSize;

            if (arrstack->count > numElements)
            {
                /* we truncated the list! */
                CF2_SET_ERROR(arrstack->error, 0x82); /* Stack_Overflow */
                arrstack->count = numElements;
                return 0;
            }

            return 1; /* success */
        }
    }

exit:
    /* if there's not already an error, store this one */
    CF2_SET_ERROR(arrstack->error, 0x40); /* Out_Of_Memory */

    return 0;
}
