typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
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
typedef FT_Pointer FT_Module_Interface;

// FreeType FT_ServiceDescRec
struct FT_ServiceDescRec_FT
{
    const char* serv_id;
    const void* serv_data;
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

// FreeType SFNT_Interface, up to get_interface
struct SFNT_Interface_FT
{
    void* goto_table;
    void* init_face;
    void* load_face;
    void* done_face;
    FT_Module_Interface (*get_interface)(FT_Module module, const char* func_interface);
};
typedef SFNT_Interface_FT* SFNT_Service;

extern const FT_ServiceDescRec_FT g_0000000141670350[];   // 0x0000000141670350

// FreeType tt_get_interface (ttdriver.c)
// 0x0000000140A04190
FT_Module_Interface sub_0000000140A04190(FT_Module driver, const char* tt_interface)
{
    FT_Library library;
    FT_Module_Interface result;
    FT_Module sfntd;
    SFNT_Service sfnt;

    result = ft_service_list_lookup(g_0000000141670350, tt_interface);
    if (result)
        return result;

    if (!driver)
        return 0;
    library = driver->library;
    if (!library)
        return 0;

    /* only return the default interface from the SFNT module */
    sfntd = FT_Get_Module(library, "sfnt");
    if (sfntd)
    {
        sfnt = (SFNT_Service)(sfntd->clazz->module_interface);
        if (sfnt)
            return sfnt->get_interface(driver, tt_interface);
    }

    return 0;
}
