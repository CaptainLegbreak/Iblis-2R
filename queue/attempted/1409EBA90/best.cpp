#include "/home/claude/scripts/ft/cmap14rec.h"

// FreeType tt_cmap14_ensure (ttcmap.c)
FT_Error sub_00000001409EB0C0(TT_CMap14 cmap, FT_UInt32 num_results, FT_Memory memory);   // 0x00000001409EB0C0

// FreeType tt_cmap14_def_char_count (ttcmap.c)
static __forceinline FT_UInt tt_cmap14_def_char_count(FT_Byte* p)
{
    FT_UInt32 numRanges = (FT_UInt32)TT_NEXT_ULONG(p);
    FT_UInt tot = 0;

    p += 3; /* point to the first `cnt' field */
    for (; numRanges > 0; numRanges--)
    {
        tot += 1 + p[0];
        p += 4;
    }

    return tot;
}

// FreeType tt_cmap14_get_def_chars (ttcmap.c)
// 0x00000001409EBA90
FT_UInt32* sub_00000001409EBA90(TT_CMap cmap, FT_Byte* p, FT_Memory memory)
{
    TT_CMap14 cmap14 = (TT_CMap14)cmap;
    FT_UInt32 numRanges;
    FT_UInt cnt;
    FT_UInt32* q;

    cnt = tt_cmap14_def_char_count(p);
    numRanges = (FT_UInt32)TT_NEXT_ULONG(p);

    if (sub_00000001409EB0C0(cmap14, (cnt + 1), memory))
        return 0;

    for (q = cmap14->results; numRanges > 0; numRanges--)
    {
        FT_UInt32 uni = (FT_UInt32)TT_NEXT_UINT24(p);

        cnt = FT_NEXT_BYTE(p) + 1;
        do
        {
            q[0] = uni;
            uni += 1;
            q += 1;

        } while (--cnt != 0);
    }
    q[0] = 0;

    return cmap14->results;
}
