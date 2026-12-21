typedef unsigned char FT_Bool;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef int FT_Error;
#include "/home/claude/scripts/ft/ftmodule.h"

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
