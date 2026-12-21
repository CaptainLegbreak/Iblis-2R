typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef int FT_Error;
extern "C" int __isa_available;   // 0x000000014198B180
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/ftrealloc.h"

// FreeType CFF_CharsetRec
struct CFF_CharsetRec_FT
{
    FT_UInt format;                         // 0x00
    FT_ULong offset;                        // 0x04
    FT_UShort* sids;                        // 0x08
    FT_UShort* cids;                        // 0x10
    FT_UInt max_cid;                        // 0x18
    FT_UInt num_glyphs;                     // 0x1C
};
typedef CFF_CharsetRec_FT* CFF_Charset;

// FreeType cff_charset_compute_cids (cffload.c)
// 0x00000001409DF6B0
FT_Error sub_00000001409DF6B0(CFF_Charset charset, FT_UInt num_glyphs, FT_Memory memory)
{
    FT_Error error = 0;
    FT_UInt i;
    FT_Long j;
    FT_UShort max_cid = 0;

    if (charset->max_cid > 0)
        goto Exit;

    for (i = 0; i < num_glyphs; i++)
    {
        if (charset->sids[i] > max_cid)
            max_cid = charset->sids[i];
    }

    if (FT_NEW_ARRAY(charset->cids, (FT_ULong)max_cid + 1))
        goto Exit;

    for (j = (FT_Long)num_glyphs - 1; j >= 0; j--)
        charset->cids[charset->sids[j]] = (FT_UShort)j;

    charset->max_cid = max_cid;
    charset->num_glyphs = num_glyphs;

Exit:
    return error;
}
