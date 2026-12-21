typedef unsigned char FT_Byte;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long FT_Fixed;
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffparse.h"

// FreeType CFF_FontRecDictRec, only the multiple master fields
struct CFF_FontRecDictRec_MM_FT
{
    char unk0x00[0xB0];
    FT_UShort num_designs;                  // 0xB0
    FT_UShort num_axes;                     // 0xB2
};
typedef CFF_FontRecDictRec_MM_FT* CFF_FontRecDict;

// FreeType cff_parse_multiple_master (cffparse.c)
// 0x00000001409DE190
FT_Error sub_00000001409DE190(CFF_Parser parser)
{
    CFF_FontRecDict dict = (CFF_FontRecDict)parser->object;
    FT_Error error;

    if (parser->top >= parser->stack + 5)
    {
        FT_Long num_designs = cff_parse_num(parser, parser->stack);

        if (num_designs > 16 || num_designs < 2)
        {
            error = 3;
        }
        else
        {
            dict->num_designs = (FT_UShort)num_designs;
            dict->num_axes = (FT_UShort)(parser->top - parser->stack - 4);

            parser->num_designs = dict->num_designs;
            parser->num_axes = dict->num_axes;

            error = 0;
        }
    }
    else
        error = 0xA1;

    return error;
}
