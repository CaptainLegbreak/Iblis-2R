#include "/home/claude/scripts/ft/cmap14rec.h"

// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409EB0C0

// FreeType tt_cmap14_get_nondef_chars (ttcmap.c)
// 0x00000001409EBB70
FT_UInt32* sub_00000001409EBB70(TT_CMap cmap, FT_Byte* p, FT_Memory memory)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 numMappings;
    FT_UInt i;
    FT_UInt32* ret;

    numMappings = (FT_UInt32)TT_NEXT_ULONG(p);

    if (sub_00000001409EB0C0(cmap14, (numMappings + 1), memory))
        return 0;

    ret = cmap14->results;
    for (i = 0; i < numMappings; i++)
    {
        ret[i] = (FT_UInt32)TT_NEXT_UINT24(p);
        p += 2;
    }
    ret[i] = 0;

    return ret;
}
