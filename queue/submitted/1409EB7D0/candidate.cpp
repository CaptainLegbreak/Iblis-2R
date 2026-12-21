#include "/home/claude/scripts/ft/cmap14decl.h"

// FreeType tt_cmap14_char_var_isdefault (ttcmap.c)
// 0x00000001409EB7D0
FT_Int sub_00000001409EB7D0(TT_CMap cmap, FT_UInt32 charcode, FT_UInt32 variantSelector)
{
    /* the build reads cmap->data once (LTCG knows the searches leave it alone) */
    FT_Byte* data = cmap->data;
    FT_Byte* p = sub_00000001409EB670(data + 6, variantSelector);
    FT_ULong defOff;
    FT_ULong nondefOff;

    if (!p)
        return -1;

    defOff = TT_NEXT_ULONG(p);
    nondefOff = TT_NEXT_ULONG(p);

    if (defOff != 0 &&
        sub_00000001409EB530(data + defOff, charcode))
        return 1;

    if (nondefOff != 0 &&
        sub_00000001409EB5D0(data + nondefOff, charcode) != 0)
        return 0;

    return -1;
}
