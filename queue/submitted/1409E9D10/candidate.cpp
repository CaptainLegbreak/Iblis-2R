#include "/home/claude/scripts/ft/ftcmap.h"
#define TT_NEXT_USHORT FT_NEXT_USHORT
#define TT_PEEK_USHORT FT_PEEK_USHORT
typedef TT_CMapRec_FT* TT_CMap;

// FreeType tt_cmap6_char_index (ttcmap.c)
// 0x00000001409E9D10
FT_UInt sub_00000001409E9D10(TT_CMap cmap, FT_UInt32 char_code)
{
    FT_Byte* table = cmap->data;
    FT_UInt result = 0;
    FT_Byte* p = table + 6;
    FT_UInt start = TT_NEXT_USHORT(p);
    FT_UInt count = TT_NEXT_USHORT(p);
    FT_UInt idx = (FT_UInt)(char_code - start);

    if (idx < count)
    {
        p += 2 * idx;
        result = TT_PEEK_USHORT(p);
    }
    return result;
}
