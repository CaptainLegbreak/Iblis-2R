typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef char FT_String;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef unsigned long FT_ULong;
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



struct CFF_FaceRec_NI_FT;
// FreeType FT_Service_GlyphDictRec
struct FT_Service_GlyphDictRec_FT
{
    void* get_name;                         // 0x00
    FT_UInt (*name_index)(CFF_FaceRec_NI_FT* face, const FT_String* glyph_name);   // 0x08
};
// FreeType FT_Service_PsCMapsRec, up to adobe_std_strings
struct FT_Service_PsCMapsRec_FT
{
    void* unicode_value;                    // 0x00
    void* unicodes_init;                    // 0x08
    void* unicodes_char_index;              // 0x10
    void* unicodes_char_next;               // 0x18
    void* macintosh_name;                   // 0x20
    const char* (*adobe_std_strings)(FT_UInt string_index);   // 0x28
};
typedef FT_Service_PsCMapsRec_FT* FT_Service_PsCMaps;
// FreeType CFF_FontRec, only what this function uses
struct CFF_FontRec_NI_FT
{
    char unk0x0000[0x20];
    FT_UInt num_glyphs;                     // 0x0020
    FT_Byte version_major;                  // 0x0024
    char unk0x0025[0x4D8 - 0x25];
    FT_UShort* charset_sids;                // 0x04D8 (charset.sids)
    char unk0x04E0[0x5C0 - 0x4E0];
    FT_UInt num_strings;                    // 0x05C0
    FT_Byte** strings;                      // 0x05C8
};
typedef CFF_FontRec_NI_FT* CFF_Font;
// FreeType CFF_FaceRec (a TT_FaceRec), only what this function uses
struct CFF_FaceRec_NI_FT
{
    char unk0x000[0x90];
    FT_ModuleRec_FT* driver;                // 0x090 (root.driver)
    char unk0x098[0x3A8 - 0x98];
    CFF_Font extra_data;                    // 0x3A8 (extra.data)
};
typedef CFF_FaceRec_NI_FT* CFF_Face;

// FreeType cff_index_get_string (cffload.c)
static __forceinline FT_String* cff_index_get_string(CFF_Font font, FT_UInt element)
{
    return (element < font->num_strings) ? (FT_String*)font->strings[element] : 0;
}

#define FT_FACE_FIND_GLOBAL_SERVICE(face, ptr, id)                       \
    do                                                                   \
    {                                                                    \
        FT_Module module = (FT_Module)(face)->driver;                    \
        FT_Pointer _tmp_;                                                \
                                                                         \
        _tmp_ = ft_module_get_service(module, id, 1);                    \
        *(FT_Pointer*)&(ptr) = _tmp_;                                    \
    } while (0)

// FreeType cff_get_name_index (cffdrivr.c)
// 0x0000000140969110
FT_UInt sub_0000000140969110(CFF_Face face, const FT_String* glyph_name)
{
    CFF_Font cff;
    FT_Service_PsCMaps psnames;
    FT_String* name;
    FT_UShort sid;
    FT_UInt i;

    cff = face->extra_data;

    if (cff->version_major == 2)
    {
        FT_Library library = face->driver->library;
        FT_Module sfnt_module = FT_Get_Module(library, "sfnt");
        FT_Service_GlyphDictRec_FT* service =
            (FT_Service_GlyphDictRec_FT*)ft_module_get_service(sfnt_module, "glyph-dict", 0);

        if (service && service->name_index)
            return service->name_index(face, glyph_name);
        else
            return 0;
    }

    FT_FACE_FIND_GLOBAL_SERVICE(face, psnames, "postscript-cmaps");
    if (!psnames)
        return 0;

    for (i = 0; i < cff->num_glyphs; i++)
    {
        sid = cff->charset_sids[i];

        if (sid > 390)
            name = cff_index_get_string(cff, sid - 391);
        else
            name = (FT_String*)psnames->adobe_std_strings(sid);

        if (!name)
            continue;

        if (!strcmp(glyph_name, name))
            return i;
    }

    return 0;
}
