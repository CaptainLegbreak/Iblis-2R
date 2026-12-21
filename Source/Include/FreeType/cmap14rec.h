#pragma once

#include "cmap14decl.h"
#include "ftmem.h"

// FreeType TT_CMap14Rec (ttcmap.c)
struct TT_CMap14Rec_FT
{
    TT_CMapRec_FT cmap;                     // 0x00
    FT_ULong num_selectors;                 // 0x28
    FT_UInt32 max_results;                  // 0x2C
    FT_UInt32* results;                     // 0x30
    FT_Memory memory;                       // 0x38
};
typedef TT_CMap14Rec_FT* TT_CMap14;
