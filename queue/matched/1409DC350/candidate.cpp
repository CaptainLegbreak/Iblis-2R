extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef void* FT_Pointer;

struct FT_ModuleRec_FT;
typedef FT_ModuleRec_FT* FT_Module;
// FreeType FT_Module_Class
struct FT_Module_Class_FT
{
    unsigned long module_flags;             // 0x00
    long module_size;                       // 0x04
    const char* module_name;                // 0x08
    long module_version;                    // 0x10
    long module_requires;                   // 0x14
    const void* module_interface;           // 0x18
    void* module_init;                      // 0x20
    void* module_done;                      // 0x28
    FT_Pointer (*get_interface)(FT_Module module, const char* name);   // 0x30
};
// FreeType FT_ModuleRec
struct FT_ModuleRec_FT
{
    FT_Module_Class_FT* clazz;              // 0x00
    struct FT_LibraryRec_FT* library;       // 0x08
    void* memory;                           // 0x10
};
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
struct CFF_FaceRec_PS_FT;
// FreeType FT_Service_PsFontNameRec
struct FT_Service_PsFontNameRec_FT
{
    const char* (*get_ps_font_name)(CFF_FaceRec_PS_FT* face);
};
// FreeType CFF_FontRec, only font_name
struct CFF_FontRec_PS_FT
{
    char unk0x000[0x5B0];
    FT_String* font_name;                   // 0x5B0
};
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_PS_FT
{
    long num_faces;                         // 0x000
    long face_index;                        // 0x004
    long face_flags;                        // 0x008
    char unk0x00C[0x90 - 0xC];
    FT_ModuleRec_FT* driver;                // 0x090 (root.driver)
    char unk0x098[0x2D0 - 0x98];
    void* sfnt;                             // 0x2D0
    char unk0x2D8[0x3A8 - 0x2D8];
    CFF_FontRec_PS_FT* extra_data;          // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_PS_FT* CFF_Face;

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
// FreeType ft_module_get_service (ftobjs.c), without the global search its callers here never ask for
static inline FT_Pointer ft_module_get_service(FT_Module module, const char* service_id, FT_Bool global)
{
    FT_Pointer result = 0;

    (void)global;
    if (module)
    {
        if (module->clazz->get_interface)
            result = module->clazz->get_interface(module, service_id);
    }

    return result;
}

// FreeType cff_get_ps_name (cffdrivr.c)
// 0x00000001409DC350
const char* sub_00000001409DC350(CFF_Face face)
{
    CFF_FontRec_PS_FT* cff = face->extra_data;
    void* sfnt = face->sfnt;

    if ((face->face_flags & 8) && sfnt)
    {
        FT_Library library = face->driver->library;
        FT_Module sfnt_module = FT_Get_Module(library, "sfnt");
        FT_Service_PsFontNameRec_FT* service =
            (FT_Service_PsFontNameRec_FT*)ft_module_get_service(sfnt_module, "postscript-font-name", 0);

        if (service && service->get_ps_font_name)
            return service->get_ps_font_name(face);
    }

    return (const char*)cff->font_name;
}
