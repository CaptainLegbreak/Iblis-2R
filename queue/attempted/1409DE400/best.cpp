typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long FT_Fixed;
typedef int FT_Error;
#include "/home/claude/scripts/ft/cffparse.h"

// FreeType CFF_BlendRec, up to usedBV
struct CFF_BlendRec_Used_FT
{
    FT_Bool builtBV;                        // 0x00
    FT_Bool usedBV;                         // 0x01
};
// FreeType CFF_SubFontRec, up to blend
struct CFF_SubFontRec_V_FT
{
    char unk0x000[0x238];
    CFF_BlendRec_Used_FT blend;             // 0x238
};
// FreeType CFF_PrivateRec, only vsindex and subfont
struct CFF_PrivateRec_V_FT
{
    char unk0x000[0x168];
    FT_UInt vsindex;                        // 0x168
    CFF_SubFontRec_V_FT* subfont;           // 0x170
};
typedef CFF_PrivateRec_V_FT* CFF_Private;

// FreeType cff_parse_vsindex (cffparse.c)
// 0x00000001409DE400
FT_Error sub_00000001409DE400(CFF_Parser parser)
{
    CFF_Private priv = (CFF_Private)parser->object;
    FT_Byte** data = parser->stack;
    CFF_BlendRec_Used_FT* blend;
    FT_Error error;

    if (!priv || !priv->subfont)
    {
        error = 3;
        goto Exit;
    }

    blend = &priv->subfont->blend;

    if (blend->usedBV)
    {
        error = 0xA0;
        goto Exit;
    }

    priv->vsindex = (FT_UInt)cff_parse_num(parser, data++);

    error = 0;

Exit:
    return error;
}
