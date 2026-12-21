typedef unsigned char FT_Bool;
typedef unsigned int FT_UInt;
#include "/home/claude/scripts/ft/ftmodule.h"

extern const FT_ServiceDescRec_FT g_000000014165F620[];   // 0x000000014165F620

// FreeType module get_interface over a static service list (ft_service_list_lookup inlined)
// 0x00000001409E5AF0
FT_Pointer sub_00000001409E5AF0(FT_ModuleRec_FT* module, const char* service_id)
{
    (void)module;
    return ft_service_list_lookup(g_000000014165F620, service_id);
}
