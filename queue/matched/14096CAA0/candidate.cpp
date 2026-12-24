typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
extern "C" int __isa_available;   // 0x000000014189C180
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



// FreeType CFF_CharsetRec
struct CFF_CharsetRec_FT
{
    FT_UInt format;                         // 0x00
    FT_ULong offset;                        // 0x04
    FT_UShort* sids;                        // 0x08
    FT_UShort* cids;                        // 0x10
    FT_UInt max_cid;                        // 0x18
    FT_UInt num_glyphs;                     // 0x1C
};
typedef CFF_CharsetRec_FT* CFF_Charset;

// FreeType cff_charset_compute_cids (cffload.c)
// 0x000000014096CAA0
FT_Error sub_000000014096CAA0(CFF_Charset charset, FT_UInt num_glyphs, FT_Memory memory)
{
    FT_Error error = 0;
    FT_UInt i;
    FT_Long j;
    FT_UShort max_cid = 0;

    if (charset->max_cid > 0)
        goto Exit;

    for (i = 0; i < num_glyphs; i++)
    {
        if (charset->sids[i] > max_cid)
            max_cid = charset->sids[i];
    }

    if (FT_NEW_ARRAY(charset->cids, (FT_ULong)max_cid + 1))
        goto Exit;

    for (j = (FT_Long)num_glyphs - 1; j >= 0; j--)
        charset->cids[charset->sids[j]] = (FT_UShort)j;

    charset->max_cid = max_cid;
    charset->num_glyphs = num_glyphs;

Exit:
    return error;
}
