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

// FreeType CFF_FontRecDictRec, only the CID ROS fields
struct CFF_FontRecDictRec_ROS_FT
{
    char unk0x00[0x84];
    FT_UInt cid_registry;                   // 0x84
    FT_UInt cid_ordering;                   // 0x88
    FT_Long cid_supplement;                 // 0x8C
};
typedef CFF_FontRecDictRec_ROS_FT* CFF_FontRecDict;

// FreeType cff_parse_cid_ros (cffparse.c)
// 0x00000001409DE270
FT_Error sub_00000001409DE270(CFF_Parser parser)
{
    CFF_FontRecDict dict = (CFF_FontRecDict)parser->object;
    FT_Byte** data = parser->stack;
    FT_Error error;

    error = 0xA1;

    if (parser->top >= parser->stack + 3)
    {
        dict->cid_registry = (FT_UInt)cff_parse_num(parser, data++);
        dict->cid_ordering = (FT_UInt)cff_parse_num(parser, data++);
        dict->cid_supplement = cff_parse_num(parser, data);
        error = 0;
    }

    return error;
}
