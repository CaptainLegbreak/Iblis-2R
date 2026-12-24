typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
typedef int FT_Error;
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


// FreeType FT_Bitmap
struct FT_Bitmap_FT
{
    unsigned int rows;                      // 0x00
    unsigned int width;                     // 0x04
    int pitch;                              // 0x08
    unsigned char* buffer;                  // 0x10
    unsigned short num_grays;               // 0x18
    unsigned char pixel_mode;               // 0x1A
    unsigned char palette_mode;             // 0x1B
    void* palette;                          // 0x20
};
// FreeType FT_Slot_InternalRec, up to flags
struct FT_Slot_InternalRec_FT
{
    void* loader;                           // 0x00
    FT_UInt flags;                          // 0x08
};
struct FT_FaceRec_Mem_FT;
// FreeType FT_GlyphSlotRec, only what this function uses
struct FT_GlyphSlotRec_FT
{
    void* library;                          // 0x00
    FT_FaceRec_Mem_FT* face;                // 0x08
    char unk0x10[0x68 - 0x10];
    FT_Bitmap_FT bitmap;                    // 0x68
    char unk0x90[0xF0 - 0x90];
    FT_Slot_InternalRec_FT* internal;       // 0xF0
};
// FreeType FT_FaceRec, only what this function uses
struct FT_FaceRec_Mem_FT
{
    char unk0x000[0x78];
    FT_GlyphSlotRec_FT* glyph;              // 0x78
    char unk0x080[0x98 - 0x80];
    FT_Memory memory;                       // 0x98
};
// FreeType TT_SBit_MetricsRec
struct TT_SBit_MetricsRec_FT
{
    FT_UShort height;                       // 0x00
    FT_UShort width;                        // 0x02
};
// FreeType TT_SBitDecoderRec, up to bit_depth
struct TT_SBitDecoderRec_FT
{
    FT_FaceRec_Mem_FT* face;                // 0x00
    void* stream;                           // 0x08
    FT_Bitmap_FT* bitmap;                   // 0x10
    TT_SBit_MetricsRec_FT* metrics;         // 0x18
    FT_Bool metrics_loaded;                 // 0x20
    FT_Bool bitmap_allocated;               // 0x21
    FT_Byte bit_depth;                      // 0x22
};

// FreeType ft_glyphslot_alloc_bitmap (ftobjs.c)
static inline FT_Error ft_glyphslot_alloc_bitmap(FT_GlyphSlotRec_FT* slot, FT_ULong size)
{
    FT_Memory memory = slot->face->memory;
    FT_Error error;

    if (slot->internal->flags & 1)
        FT_FREE(slot->bitmap.buffer);
    else
        slot->internal->flags |= 1;

    (void)FT_ALLOC(slot->bitmap.buffer, size);
    return error;
}

// FreeType tt_sbit_decoder_alloc_bitmap
// 0x000000014097C350
FT_Error sub_000000014097C350(TT_SBitDecoderRec_FT* decoder, FT_Bool metrics_only)
{
    FT_Error error = 0;
    FT_UInt width, height;
    FT_Bitmap_FT* map = decoder->bitmap;
    FT_ULong size;

    if (!decoder->metrics_loaded)
    {
        error = 6;
        goto Exit;
    }

    width = decoder->metrics->width;
    height = decoder->metrics->height;

    map->width = width;
    map->rows = height;

    switch (decoder->bit_depth)
    {
    case 1:
        map->pixel_mode = 1;
        map->pitch = (int)((map->width + 7) >> 3);
        map->num_grays = 2;
        break;

    case 2:
        map->pixel_mode = 3;
        map->pitch = (int)((map->width + 3) >> 2);
        map->num_grays = 4;
        break;

    case 4:
        map->pixel_mode = 4;
        map->pitch = (int)((map->width + 1) >> 1);
        map->num_grays = 16;
        break;

    case 8:
        map->pixel_mode = 2;
        map->pitch = (int)(map->width);
        map->num_grays = 256;
        break;

    case 32:
        map->pixel_mode = 7;
        map->pitch = (int)(map->width * 4);
        map->num_grays = 256;
        break;

    default:
        error = 3;
        goto Exit;
    }

    size = map->rows * (FT_ULong)map->pitch;

    if (size == 0)
        goto Exit;

    if (metrics_only)
        goto Exit;

    error = ft_glyphslot_alloc_bitmap(decoder->face->glyph, size);
    if (error)
        goto Exit;

    decoder->bitmap_allocated = 1;

Exit:
    return error;
}
