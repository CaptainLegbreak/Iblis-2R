#include "/home/claude/scripts/ft/cmap14rec.h"
#include "/home/claude/scripts/ft/ftrealloc.h"
#define FT_RENEW_ARRAY(ptr, curcnt, newcnt) FT_MEM_SET_ERROR((ptr) = (decltype(ptr))ft_mem_realloc(memory, sizeof(*(ptr)), (FT_Long)(curcnt), (FT_Long)(newcnt), (ptr), &error))

// FreeType tt_cmap14_ensure (ttcmap.c)
// 0x00000001409EB0C0
FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory)
{
    FT_UInt32 old_max = cmap->max_results;
    FT_Error error = 0;

    if (num_results > cmap->max_results)
    {
        cmap->memory = memory;

        if (FT_RENEW_ARRAY(cmap->results, old_max, num_results))
            return error;

        cmap->max_results = num_results;
    }

    return error;
}
