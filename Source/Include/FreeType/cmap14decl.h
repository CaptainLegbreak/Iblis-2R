#pragma once

#include "cmap14.h"

struct FT_FaceRec_FT;
// FreeType TT_CMapRec: FT_CMapRec (charmap, clazz), then the table data
struct TT_CMapRec_FT
{
    FT_FaceRec_FT* face;                    // 0x00
    int encoding;                           // 0x08
    unsigned short platform_id;             // 0x0C
    unsigned short encoding_id;             // 0x0E
    void* clazz;                            // 0x10
    FT_Byte* data;                          // 0x18
    int flags;                              // 0x20
};
typedef TT_CMapRec_FT* TT_CMap;
#define TT_NEXT_ULONG FT_NEXT_ULONG
// FreeType tt_cmap14_find_variant / char_map_def_binary / char_map_nondef_binary (ttcmap.c)
FT_Byte* sub_0000000140978A60(FT_Byte* base, FT_UInt32 variantCode);   // 0x0000000140978A60
FT_UInt sub_0000000140978920(FT_Byte* base, FT_UInt32 char_code);   // 0x0000000140978920
FT_UInt sub_00000001409789C0(FT_Byte* base, FT_UInt32 char_code);   // 0x00000001409789C0
