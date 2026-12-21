extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)
typedef int FT_Error;
typedef unsigned int FT_UInt;

// FreeType FT_Module_Class, up to module_name
struct FT_Module_Class_FT
{
    unsigned long module_flags;             // 0x00
    long module_size;                       // 0x04
    const char* module_name;                // 0x08
};
// FreeType FT_ModuleRec
struct FT_ModuleRec_FT
{
    FT_Module_Class_FT* clazz;              // 0x00
    struct FT_LibraryRec_FT* library;       // 0x08
    void* memory;                           // 0x10
};
typedef FT_ModuleRec_FT* FT_Module;
// FreeType FT_LibraryRec, up to modules
struct FT_LibraryRec_FT
{
    void* memory;                           // 0x00
    int version_major;                      // 0x08
    int version_minor;                      // 0x0C
    int version_patch;                      // 0x10
    FT_UInt num_modules;                    // 0x14
    FT_Module modules[32];                  // 0x18
};
typedef FT_LibraryRec_FT* FT_Library;
// FreeType PSHinter_Interface
struct PSHinter_Interface_FT
{
    void* (*get_globals_funcs)(FT_Module module);
    void* (*get_t1_funcs)(FT_Module module);
    void* (*get_t2_funcs)(FT_Module module);
};
// FreeType CFF_FontRec, only pshinter
struct CFF_FontRec_FT
{
    char unk0x0000[0x10D8];
    PSHinter_Interface_FT* pshinter;        // 0x10D8
};
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_FT
{
    char unk0x000[0x90];
    FT_ModuleRec_FT* driver;                // 0x090 (root.driver)
    char unk0x098[0x3A8 - 0x98];
    CFF_FontRec_FT* extra_data;             // 0x3A8 (extra.data)
};
// FreeType FT_Slot_InternalRec, up to glyph_hints
struct FT_Slot_InternalRec_FT
{
    void* loader;                           // 0x00
    FT_UInt flags;                          // 0x08
    unsigned char glyph_transformed;        // 0x0C
    char glyph_matrix[0x10];                // 0x10
    char unk0x20[8];                        // 0x20 (glyph_delta)
    void* glyph_hints;                      // 0x28
};
// FreeType FT_GlyphSlotRec, only what this function uses
struct FT_GlyphSlotRec_CFF_FT
{
    void* library;                          // 0x00
    CFF_FaceRec_FT* face;                   // 0x08
    char unk0x10[0xF0 - 0x10];
    FT_Slot_InternalRec_FT* internal;       // 0xF0
};

// FreeType FT_Get_Module (ftobjs.c)
static inline FT_Module FT_Get_Module(FT_Library library, const char* module_name)
{
    FT_Module result = 0;
    FT_Module* cur;
    FT_Module* limit;

    if (!library || !module_name)
        return result;

    cur = library->modules;
    limit = cur + library->num_modules;

    for (; cur < limit; cur++)
        if (strcmp(cur[0]->clazz->module_name, module_name) == 0)
        {
            result = cur[0];
            break;
        }

    return result;
}

// FreeType cff_slot_init (cffobjs.c)
// 0x00000001409E3390
FT_Error sub_00000001409E3390(FT_GlyphSlotRec_CFF_FT* slot)
{
    CFF_FaceRec_FT* face = slot->face;
    CFF_FontRec_FT* font = face->extra_data;
    PSHinter_Interface_FT* pshinter = font->pshinter;

    if (pshinter)
    {
        FT_Module module;

        module = FT_Get_Module(slot->face->driver->library, "pshinter");
        if (module)
        {
            void* funcs;

            funcs = pshinter->get_t2_funcs(module);
            slot->internal->glyph_hints = funcs;
        }
    }

    return 0;
}
