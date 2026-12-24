#include "FreeType/cmap14decl.h"

// FreeType FT_CMap_ClassRec (ftobjs.h)
struct FT_CMap_ClassRec_FT
{
    unsigned long long size;                // 0x00
    void* init;                             // 0x08
    void* done;                             // 0x10
    FT_UInt (*char_index)(TT_CMapRec_FT* cmap, FT_UInt32 char_code);   // 0x18
};

// FreeType tt_cmap14_char_var_index (ttcmap.c)
// 0x0000000140978AF0
FT_UInt sub_0000000140978AF0(TT_CMap cmap, TT_CMap ucmap, FT_UInt32 charcode, FT_UInt32 variantSelector)
{
    /* the build reads cmap->data once (LTCG knows the searches leave it alone) */
    FT_Byte* data = cmap->data;
    FT_Byte* p = sub_0000000140978A60(data + 6, variantSelector);
    FT_ULong defOff;
    FT_ULong nondefOff;

    if (!p)
        return 0;

    defOff = TT_NEXT_ULONG(p);
    nondefOff = FT_PEEK_ULONG(p);

    if (defOff != 0 &&
        sub_0000000140978920(data + defOff, charcode))
    {
        /* This is the default variant of this charcode.  GID not stored */
        /* here; stored in the normal Unicode charmap instead.            */
        return ((FT_CMap_ClassRec_FT*)ucmap->clazz)->char_index(ucmap, charcode);
    }

    if (nondefOff != 0)
        return sub_00000001409789C0(data + nondefOff, charcode);

    return 0;
}
