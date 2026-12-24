#include "FreeType/cmap14decl.h"

// FreeType tt_cmap14_char_var_isdefault (ttcmap.c)
// 0x0000000140978BC0
FT_Int sub_0000000140978BC0(TT_CMap cmap, FT_UInt32 charcode, FT_UInt32 variantSelector)
{
    /* the build reads cmap->data once (LTCG knows the searches leave it alone) */
    FT_Byte* data = cmap->data;
    FT_Byte* p = sub_0000000140978A60(data + 6, variantSelector);
    FT_ULong defOff;
    FT_ULong nondefOff;

    if (!p)
        return -1;

    defOff = TT_NEXT_ULONG(p);
    nondefOff = TT_NEXT_ULONG(p);

    if (defOff != 0 &&
        sub_0000000140978920(data + defOff, charcode))
        return 1;

    if (nondefOff != 0 &&
        sub_00000001409789C0(data + nondefOff, charcode) != 0)
        return 0;

    return -1;
}
