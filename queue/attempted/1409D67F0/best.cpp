// FreeType FT_New_GlyphSlot (ftobjs.c), with ft_glyphslot_init and FT_GlyphLoader_New inlined.

#include <string.h>

typedef int FT_Error;
typedef long FT_Long;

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

struct FT_GlyphSlotRec_NG_FT;
// FreeType FT_Module_Class, up to module_flags
struct FT_Module_Class_NG_FT
{
    unsigned long module_flags;             // 0x00
};
// FreeType FT_Driver_ClassRec, up to done_slot
struct FT_Driver_ClassRec_NG_FT
{
    char unk0x00[0x40];
    FT_Long slot_object_size;               // 0x40
    char unk0x44[0x68 - 0x44];
    FT_Error (*init_slot)(FT_GlyphSlotRec_NG_FT* slot);   // 0x68
    void (*done_slot)(FT_GlyphSlotRec_NG_FT* slot);       // 0x70
};
// FreeType FT_DriverRec, up to clazz
struct FT_DriverRec_NG_FT
{
    FT_Module_Class_NG_FT* module_clazz;    // 0x00 (root.clazz)
    void* library;                          // 0x08 (root.library)
    FT_Memory memory;                       // 0x10 (root.memory)
    FT_Driver_ClassRec_NG_FT* clazz;        // 0x18
};
typedef FT_DriverRec_NG_FT* FT_Driver;
// FreeType FT_FaceRec, only glyph and driver
struct FT_FaceRec_NG_FT
{
    char unk0x00[0x78];
    FT_GlyphSlotRec_NG_FT* glyph;           // 0x78
    char unk0x80[0x90 - 0x80];
    FT_Driver driver;                       // 0x90
};
// FreeType FT_GlyphLoaderRec
struct FT_GlyphLoaderRec_NG_FT
{
    FT_Memory memory;                       // 0x00
    char unk0x08[0xB0 - 0x08];
};
typedef FT_GlyphLoaderRec_NG_FT* FT_GlyphLoader;
// FreeType FT_Slot_InternalRec
struct FT_Slot_InternalRec_NG_FT
{
    FT_GlyphLoader loader;                  // 0x00
    char unk0x08[0x30 - 0x08];
};
// FreeType FT_GlyphSlotRec, only what this function uses
struct FT_GlyphSlotRec_NG_FT
{
    void* library;                          // 0x00
    FT_FaceRec_NG_FT* face;                 // 0x08
    FT_GlyphSlotRec_NG_FT* next;            // 0x10
    char unk0x18[0xF0 - 0x18];
    FT_Slot_InternalRec_NG_FT* internal;    // 0xF0
};
typedef FT_GlyphSlotRec_NG_FT* FT_GlyphSlot;

void sub_00000001409D6740(FT_GlyphSlot slot);   // 0x00000001409D6740
// iblis: differs FreeType ft_glyphslot_done, called with the glyph slot record this unit names FT_GlyphSlotRec_NG_FT

#define FT_MODULE_DRIVER_NO_OUTLINES 0x200

// FreeType ft_mem_alloc (ftutil.c)
static inline void* ft_mem_alloc(FT_Memory memory, FT_Long size, FT_Error* p_error)
{
    FT_Error error = 0;
    void* block = 0;
    if (size > 0)
    {
        block = memory->alloc(memory, size);
        if (block == 0)
            error = 0x40;   /* Out_Of_Memory */
        else
            memset(block, 0, size);
    }
    else if (size < 0)
    {
        error = 6;          /* Invalid_Argument */
    }
    *p_error = error;
    return block;
}

// FreeType FT_GlyphLoader_New (ftgloadr.c)
static inline FT_Error FT_GlyphLoader_New(FT_Memory memory, FT_GlyphLoader* aloader)
{
    FT_Error error;
    FT_GlyphLoader loader = (FT_GlyphLoader)ft_mem_alloc(memory, sizeof(*loader), &error);
    if (!error)
    {
        loader->memory = memory;
        *aloader = loader;
    }
    return error;
}

// FreeType ft_glyphslot_init (ftobjs.c)
static inline FT_Error ft_glyphslot_init(FT_GlyphSlot slot)
{
    FT_Driver driver = slot->face->driver;
    FT_Driver_ClassRec_NG_FT* clazz = driver->clazz;
    FT_Memory memory = driver->memory;
    FT_Error error = 0;
    FT_Slot_InternalRec_NG_FT* internal = 0;

    slot->library = driver->library;

    internal = (FT_Slot_InternalRec_NG_FT*)ft_mem_alloc(memory, sizeof(*internal), &error);
    if (error)
        goto Exit;

    slot->internal = internal;

    if (!(driver->module_clazz->module_flags & FT_MODULE_DRIVER_NO_OUTLINES))
        error = FT_GlyphLoader_New(memory, &internal->loader);

    if (!error && clazz->init_slot)
        error = clazz->init_slot(slot);

Exit:
    return error;
}

// The one caller passes no slot pointer, so LTCG dropped the `if ( aslot ) *aslot = ...` stores.
// 0x00000001409D67F0
FT_Error sub_00000001409D67F0(FT_FaceRec_NG_FT* face, FT_GlyphSlot* aslot)
{
    FT_Error error;
    FT_Driver driver;
    FT_Driver_ClassRec_NG_FT* clazz;
    FT_Memory memory;
    FT_GlyphSlot slot = 0;

    if (!face)
        return 0x23;   /* Invalid_Face_Handle */

    if (!face->driver)
        return 6;      /* Invalid_Argument */

    driver = face->driver;
    clazz = driver->clazz;
    memory = driver->memory;

    slot = (FT_GlyphSlot)ft_mem_alloc(memory, clazz->slot_object_size, &error);
    if (!error)
    {
        slot->face = face;

        error = ft_glyphslot_init(slot);
        if (error)
        {
            sub_00000001409D6740(slot);
            if (slot)
                memory->free(memory, slot);
            goto Exit;
        }

        slot->next = face->glyph;
        face->glyph = slot;
    }

Exit:
    return error;
}
