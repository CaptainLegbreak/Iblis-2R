typedef unsigned char FT_Byte;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef long FT_Pos;
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffparse.h"

// FreeType FT_BBox
struct FT_BBox_FT
{
    FT_Pos xMin, yMin;
    FT_Pos xMax, yMax;
};
// FreeType CFF_FontRecDictRec, only font_bbox
struct CFF_FontRecDictRec_BBox_FT
{
    char unk0x00[0x54];
    FT_BBox_FT font_bbox;                   // 0x54
};
typedef CFF_FontRecDictRec_BBox_FT* CFF_FontRecDict;

// FreeType cff_parse_font_bbox (cffparse.c)
// 0x00000001409DDEB0
FT_Error sub_00000001409DDEB0(CFF_Parser parser)
{
    CFF_FontRecDict dict = (CFF_FontRecDict)parser->object;
    FT_BBox_FT* bbox = &dict->font_bbox;
    FT_Byte** data = parser->stack;
    FT_Error error;

    error = 0xA1;

    if (parser->top >= parser->stack + 4)
    {
        bbox->xMin = FT_RoundFix(cff_parse_fixed(parser, data++));
        bbox->yMin = FT_RoundFix(cff_parse_fixed(parser, data++));
        bbox->xMax = FT_RoundFix(cff_parse_fixed(parser, data++));
        bbox->yMax = FT_RoundFix(cff_parse_fixed(parser, data));
        error = 0;
    }

    return error;
}
