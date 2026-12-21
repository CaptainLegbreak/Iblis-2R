#include "/home/claude/scripts/ft/cmap14decl.h"
struct FT_MemoryRec_;
typedef FT_MemoryRec_* FT_Memory;

// FreeType TT_CMap14Rec (ttcmap.c)
struct TT_CMap14Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_ULong num_selectors;                 // 0x28
    FT_UInt32 max_results;                  // 0x2C
    FT_UInt32* results;                     // 0x30
    FT_Memory memory;                       // 0x38
};
typedef TT_CMap14Rec_FT* TT_CMap14;

// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409EB0C0

// FreeType tt_cmap14_variants (ttcmap.c)
// 0x00000001409EB8B0
FT_UInt32* sub_00000001409EB8B0(TT_CMap cmap, FT_Memory memory)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 count = cmap14->num_selectors;
    FT_Byte* p = cmap->data + 10;
    FT_UInt32* result;
    FT_UInt32 i;

    if (sub_00000001409EB0C0(cmap14, (count + 1), memory))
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
