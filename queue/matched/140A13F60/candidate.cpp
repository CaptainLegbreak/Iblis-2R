typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
extern "C" int __isa_available;   // 0x000000014198B180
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

typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef int FT_Int;

// FreeType FT_Vector / FT_Outline (ftimage.h)
struct FT_Vector_FT
{
    FT_Long x;                              // 0x00
    FT_Long y;                              // 0x04
};
struct FT_Outline_FT
{
    FT_Short n_contours;                    // 0x00
    FT_Short n_points;                      // 0x02
    FT_Vector_FT* points;                   // 0x08
    char* tags;                             // 0x10
    FT_Short* contours;                     // 0x18
    FT_Int flags;                           // 0x20
};

// FreeType FT_GlyphLoadRec / FT_GlyphLoaderRec (ftgloadr.h)
struct FT_GlyphLoadRec_FT
{
    FT_Outline_FT outline;                  // 0x00
    FT_Vector_FT* extra_points;             // 0x28
    FT_Vector_FT* extra_points2;            // 0x30
    FT_UInt num_subglyphs;                  // 0x38
    void* subglyphs;                        // 0x40
};
typedef FT_GlyphLoadRec_FT* FT_GlyphLoad;
struct FT_GlyphLoaderRec_FT
{
    FT_Memory memory;                       // 0x00
    FT_UInt max_points;                     // 0x08
    FT_UInt max_contours;                   // 0x0C
    FT_UInt max_subglyphs;                  // 0x10
    FT_Bool use_extra;                      // 0x14
    FT_GlyphLoadRec_FT base;                // 0x18
    FT_GlyphLoadRec_FT current;             // 0x60
    void* other;                            // 0xA8
};
typedef FT_GlyphLoaderRec_FT* FT_GlyphLoader;

struct FT_Slot_InternalRec_FT
{
    FT_GlyphLoader loader;                  // 0x00
};
struct FT_GlyphSlotRec_FT
{
    char unk0x00[0xF0];
    FT_Slot_InternalRec_FT* internal;       // 0xF0
};
typedef FT_GlyphSlotRec_FT* FT_GlyphSlot;

// FreeType FT_GlyphLoader_Adjust_Points (ftgloadr.c)
static inline void FT_GlyphLoader_Adjust_Points(FT_GlyphLoader loader)
{
    FT_Outline_FT* base = &loader->base.outline;
    FT_Outline_FT* current = &loader->current.outline;

    current->points = base->points + base->n_points;
    current->tags = base->tags + base->n_points;
    current->contours = base->contours + base->n_contours;

    /* handle extra points table - if any */
    if (loader->use_extra)
    {
        loader->current.extra_points = loader->base.extra_points + base->n_points;
        loader->current.extra_points2 = loader->base.extra_points2 + base->n_points;
    }
}

// FreeType FT_GlyphLoader_CreateExtra (ftgloadr.c)
static inline FT_Error FT_GlyphLoader_CreateExtra(FT_GlyphLoader loader)
{
    FT_Error error;
    FT_Memory memory = loader->memory;

    if (!FT_NEW_ARRAY(loader->base.extra_points, 2 * loader->max_points))
    {
        loader->use_extra = 1;
        loader->base.extra_points2 = loader->base.extra_points + loader->max_points;

        FT_GlyphLoader_Adjust_Points(loader);
    }
    return error;
}

// FreeType tt_slot_init (ttobjs.c)
// 0x0000000140A13F60
FT_Error sub_0000000140A13F60(FT_GlyphSlot slot)
{
    return FT_GlyphLoader_CreateExtra(slot->internal->loader);
}
