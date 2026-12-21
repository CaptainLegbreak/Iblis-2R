#include "/home/claude/scripts/ft/cmap14rec.h"

// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409EB0C0

// FreeType tt_cmap14_char_variants (ttcmap.c)
// 0x00000001409EB960
FT_UInt32* sub_00000001409EB960(TT_CMap cmap, FT_Memory memory, FT_UInt32 charCode)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 count = cmap14->num_selectors;
    FT_Byte* p = cmap->data + 10;
    FT_UInt32* q;

    if (sub_00000001409EB0C0(cmap14, (count + 1), memory))
        return 0;

    for (q = cmap14->results; count > 0; count--)
    {
        FT_UInt32 varSel = TT_NEXT_UINT24(p);
        FT_ULong defOff = TT_NEXT_ULONG(p);
        FT_ULong nondefOff = TT_NEXT_ULONG(p);

        if ((defOff != 0 &&
             sub_00000001409EB530(cmap->data + defOff,
                                  charCode)) ||
            (nondefOff != 0 &&
             sub_00000001409EB5D0(cmap->data + nondefOff,
                                  charCode) != 0))
        {
            q[0] = varSel;
            q++;
        }
    }
    q[0] = 0;

    return cmap14->results;
}
