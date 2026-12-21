typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef int FT_Error;
extern "C" int __cdecl strcmp(const char* pLeft, const char* pRight);
#pragma intrinsic(strcmp)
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
// FreeType ft_module_get_service (ftobjs.c)
static inline FT_Pointer ft_module_get_service(FT_Module module, const char* service_id, FT_Bool global)
{
    FT_Pointer result = 0;

    if (module)
    {
        if (module->clazz->get_interface)
            result = module->clazz->get_interface(module, service_id);

        if (global && !result)
        {
            FT_Library library = module->library;
            FT_Module* cur = library->modules;
            FT_Module* limit = cur + library->num_modules;

            for (; cur < limit; cur++)
            {
                if (cur[0] != module)
                {
                    if (cur[0]->clazz->get_interface)
                    {
                        result = cur[0]->clazz->get_interface(cur[0], service_id);
                        if (result)
                            break;
                    }
                }
            }
        }
    }

    return result;
}


// FreeType FT_ServiceDescRec
struct FT_ServiceDescRec_FT
{
    const char* serv_id;                    // 0x00
    const void* serv_data;                  // 0x08
};
typedef const FT_ServiceDescRec_FT* FT_ServiceDesc;

// FreeType ft_service_list_lookup (ftobjs.c)
static inline FT_Pointer ft_service_list_lookup(FT_ServiceDesc service_descriptors, const char* service_id)
{
    FT_Pointer result = 0;
    FT_ServiceDesc desc = service_descriptors;

    if (desc && service_id)
    {
        for (; desc->serv_id != 0; desc++)
        {
            if (strcmp(desc->serv_id, service_id) == 0)
            {
                result = (FT_Pointer)desc->serv_data;
                break;
            }
        }
    }

    return result;
}



// FreeType FT_FaceRec, only driver
struct FT_FaceRec_Drv_FT
{
    char unk0x00[0x90];
    FT_ModuleRec_FT* driver;                // 0x90
};
// FreeType FT_CMapRec (charmap, clazz)
struct FT_CMapRec_FT
{
    FT_FaceRec_Drv_FT* face;                // 0x00 (charmap.face)
    int encoding;                           // 0x08
    FT_UShort platform_id;                  // 0x0C
    FT_UShort encoding_id;                  // 0x0E
    const void* clazz;                      // 0x10
};
typedef FT_CMapRec_FT* FT_CharMap;
struct TT_CMapInfo_FT;
// FreeType FT_Service_TTCMapsRec
struct FT_Service_TTCMapsRec_FT
{
    FT_Error (*get_cmap_info)(FT_CharMap charmap, TT_CMapInfo_FT* cmap_info);
};

extern const char g_000000014165F370[];   // 0x000000014165F370
extern const char g_000000014165E290[];   // 0x000000014165E290

// FreeType cff_get_cmap_info (cffdrivr.c)
// 0x00000001409DC450
FT_Error sub_00000001409DC450(FT_CharMap charmap, TT_CMapInfo_FT* cmap_info)
{
    FT_CMapRec_FT* cmap = charmap;
    FT_Error error = 0;

    FT_FaceRec_Drv_FT* face = cmap->face;
    FT_Library library = face->driver->library;

    if (cmap->clazz != g_000000014165F370 && cmap->clazz != g_000000014165E290)
    {
        FT_Module sfnt = FT_Get_Module(library, "sfnt");
        FT_Service_TTCMapsRec_FT* service =
            (FT_Service_TTCMapsRec_FT*)ft_module_get_service(sfnt, "tt-cmaps", 0);

        if (service && service->get_cmap_info)
            error = service->get_cmap_info(charmap, cmap_info);
    }
    else
        error = 0x96;

    return error;
}
