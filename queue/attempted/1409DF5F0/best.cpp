#include "/home/claude/scripts/ft/ftcmap.h"

// FreeType CFF_FDSelectRec
struct CFF_FDSelectRec_FT
{
    FT_Byte format;                         // 0x00
    FT_UInt range_count;                    // 0x04
    FT_Byte* data;                          // 0x08
    FT_ULong data_size;                     // 0x10
    FT_UInt cache_first;                    // 0x14
    FT_UInt cache_count;                    // 0x18
    FT_Byte cache_fd;                       // 0x1C
};
typedef CFF_FDSelectRec_FT* CFF_FDSelect;

// FreeType cff_fd_select_get (cffload.c)
// 0x00000001409DF5F0
FT_Byte sub_00000001409DF5F0(CFF_FDSelect fdselect, FT_UInt glyph_index)
{
    FT_Byte fd = 0;

    if (!fdselect->data)
        goto Exit;

    switch (fdselect->format)
    {
    case 0:
        fd = fdselect->data[glyph_index];
        break;

    case 3:
        if ((FT_UInt)(glyph_index - fdselect->cache_first) < fdselect->cache_count)
        {
            fd = fdselect->cache_fd;
            break;
        }

        {
            FT_Byte* p = fdselect->data;
            FT_Byte* p_limit = p + fdselect->data_size;
            FT_Byte fd2;
            FT_UInt first, limit;

            first = FT_NEXT_USHORT(p);
            do
            {
                if (glyph_index < first)
                    break;

                fd2 = *p++;
                limit = FT_NEXT_USHORT(p);

                if (glyph_index < limit)
                {
                    fd = fd2;

                    fdselect->cache_first = first;
                    fdselect->cache_count = limit - first;
                    fdselect->cache_fd = fd2;
                    break;
                }
                first = limit;

            } while (p < p_limit);
        }
        break;

    default:
        ;
    }

Exit:
    return fd;
}
