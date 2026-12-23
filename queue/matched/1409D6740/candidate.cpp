typedef unsigned int FT_UInt;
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


struct FT_GlyphSlotRec_GD_FT;
// FreeType FT_Module_Class, up to module_flags
struct FT_Module_Class_GD_FT
{
    unsigned long module_flags;             // 0x00
};
// FreeType FT_Driver_ClassRec, up to done_slot
struct FT_Driver_ClassRec_GD_FT
{
    char unk0x00[0x70];
    void (*done_slot)(FT_GlyphSlotRec_GD_FT* slot);   // 0x70
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_GD_FT
{
    FT_Module_Class_GD_FT* module_clazz;    // 0x00 (root.clazz)
    void* library;                          // 0x08 (root.library)
    FT_Memory memory;                       // 0x10 (root.memory)
    FT_Driver_ClassRec_GD_FT* clazz;        // 0x18
};
typedef FT_DriverRec_GD_FT* FT_Driver;
// FreeType FT_FaceRec, only driver
struct FT_FaceRec_GD_FT
{
    char unk0x00[0x90];
    FT_Driver driver;                       // 0x90
};
// FreeType FT_GlyphLoaderRec, up to memory
struct FT_GlyphLoaderRec_FT
{
    FT_Memory memory;                       // 0x00
};
typedef FT_GlyphLoaderRec_FT* FT_GlyphLoader;
// FreeType FT_Slot_InternalRec, up to loader
struct FT_Slot_InternalRec_GD_FT
{
    FT_GlyphLoader loader;                  // 0x00
};
// FreeType FT_GlyphSlotRec, only what this function uses
struct FT_GlyphSlotRec_GD_FT
{
    void* library;                          // 0x00
    FT_FaceRec_GD_FT* face;                 // 0x08
    char unk0x10[0xF0 - 0x10];
    FT_Slot_InternalRec_GD_FT* internal;    // 0xF0
};
typedef FT_GlyphSlotRec_GD_FT* FT_GlyphSlot;

void sub_00000001409D64C0(FT_GlyphSlot slot);   // 0x00000001409D64C0
// iblis: differs FreeType ft_glyphslot_free_bitmap, called with the glyph slot record this unit names FT_GlyphSlotRec_GD_FT
struct Decoder_00000001409D5AC0;
void sub_00000001409D5AC0(Decoder_00000001409D5AC0* pThis);   // 0x00000001409D5AC0

// FreeType FT_GlyphLoader_Done (ftgloadr.c)
static inline void FT_GlyphLoader_Done(FT_GlyphLoader loader)
{
    if (loader)
    {
        FT_Memory memory = loader->memory;

        sub_00000001409D5AC0((Decoder_00000001409D5AC0*)loader);
        FT_FREE(loader);
    }
}

// FreeType ft_glyphslot_done (ftobjs.c)
// 0x00000001409D6740
void sub_00000001409D6740(FT_GlyphSlot slot)
{
    FT_Driver driver = slot->face->driver;
    FT_Driver_ClassRec_GD_FT* clazz = driver->clazz;
    FT_Memory memory = driver->memory;

    if (clazz->done_slot)
        clazz->done_slot(slot);

    sub_00000001409D64C0(slot);

    if (slot->internal)
    {
        if (!(driver->module_clazz->module_flags & 0x200))
        {
            FT_GlyphLoader_Done(slot->internal->loader);
            slot->internal->loader = 0;
        }

        FT_FREE(slot->internal);
    }
}
