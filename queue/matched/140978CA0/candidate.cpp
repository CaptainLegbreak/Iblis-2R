#include "FreeType/cmap14rec.h"

// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409784B0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409784B0

// FreeType tt_cmap14_variants (ttcmap.c)
// 0x0000000140978CA0
FT_UInt32* sub_0000000140978CA0(TT_CMap cmap, FT_Memory memory)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 count = cmap14->num_selectors;
    FT_Byte* p = cmap->data + 10;
    FT_UInt32* result;
    FT_UInt32 i;

    if (sub_00000001409784B0(cmap14, (count + 1), memory))
        return 0;

    result = cmap14->results;
    for (i = 0; i < count; i++)
    {
        result[i] = (FT_UInt32)TT_NEXT_UINT24(p);
        p += 8;
    }
    result[i] = 0;

    return result;
}
