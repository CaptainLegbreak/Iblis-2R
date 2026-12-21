typedef unsigned char FT_Byte;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef unsigned long FT_ULong;
typedef long FT_Fixed;
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffparse.h"

// FreeType CFF_FontRecDictRec, only the private dict fields
struct CFF_FontRecDictRec_Priv_FT
{
    char unk0x00[0x74];
    FT_ULong private_offset;                // 0x74
    FT_ULong private_size;                  // 0x78
};
typedef CFF_FontRecDictRec_Priv_FT* CFF_FontRecDict;

// FreeType cff_parse_private_dict (cffparse.c)
// 0x00000001409DE070
FT_Error sub_00000001409DE070(CFF_Parser parser)
{
    CFF_FontRecDict dict = (CFF_FontRecDict)parser->object;
    FT_Byte** data = parser->stack;
    FT_Error error;

    if (parser->top >= parser->stack + 2)
    {
        FT_Long tmp;

        tmp = cff_parse_num(parser, data++);
        if (tmp < 0)
        {
            error = 3;
            goto Fail;
        }
        dict->private_size = (FT_ULong)tmp;

        tmp = cff_parse_num(parser, data);
        if (tmp < 0)
        {
            error = 3;
            goto Fail;
        }
        dict->private_offset = (FT_ULong)tmp;

        error = 0;
    }
    else
        error = 0xA1;

Fail:
    return error;
}
