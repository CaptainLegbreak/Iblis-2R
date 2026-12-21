#include "/home/claude/scripts/ft/ftcmap.h"
typedef TT_CMap4Rec_FT* TT_CMap4;

// FreeType tt_cmap4_init (ttcmap.c)
// 0x00000001409E8BB0
FT_Error sub_00000001409E8BB0(TT_CMap4 cmap, FT_Byte* table)
{
    FT_Byte* p;

    cmap->cmap.data = table;

    p = table + 6;
    cmap->num_ranges = FT_PEEK_USHORT(p) >> 1;
    cmap->cur_charcode = (FT_UInt32)0xFFFFFFFFUL;
    cmap->cur_gindex = 0;

    return 0;
}
