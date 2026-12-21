extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#include "/home/claude/scripts/ft/ftmem.h"
#include "/home/claude/scripts/ft/cffindex.h"

// FreeType CFF_SubFontRec, only what this function uses
struct CFF_SubFontRec_FT
{
    char unk0x000[0x250];
    void* blend_lastNDV;                    // 0x250 (blend.lastNDV)
    char unk0x258[0x260 - 0x258];
    void* blend_BV;                         // 0x260 (blend.BV)
    char unk0x268[0x278 - 0x268];
    void* blend_stack;                      // 0x278
    char unk0x280[0x290 - 0x280];
    CFF_IndexRec_FT local_subrs_index;      // 0x290
    unsigned char** local_subrs;            // 0x2C0
};

// FreeType cff_subfont_done (cffload.c)
// 0x00000001409E1F00
void sub_00000001409E1F00(FT_Memory memory, CFF_SubFontRec_FT* subfont)
{
    if (subfont)
    {
        cff_index_done(&subfont->local_subrs_index);
        FT_FREE(subfont->local_subrs);

        FT_FREE(subfont->blend_lastNDV);
        FT_FREE(subfont->blend_BV);
        FT_FREE(subfont->blend_stack);
    }
}
