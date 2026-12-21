typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
#include "/home/claude/scripts/ft/ftmodule.h"
typedef FT_Pointer FT_Module_Interface;

extern const FT_ServiceDescRec_FT g_000000014165E1E0[];   // 0x000000014165E1E0

// FreeType cff_get_interface (cffdrivr.c)
// 0x00000001409DC770
FT_Module_Interface sub_00000001409DC770(FT_Module driver, const char* module_interface)
{
    FT_Library library;
    FT_Module sfnt;
    FT_Module_Interface result;

    result = ft_service_list_lookup(g_000000014165E1E0, module_interface);
    if (result)
        return result;

    if (!driver)
        return 0;
    library = driver->library;
    if (!library)
        return 0;

    sfnt = FT_Get_Module(library, "sfnt");

    return sfnt ? sfnt->clazz->get_interface(sfnt, module_interface) : 0;
}
