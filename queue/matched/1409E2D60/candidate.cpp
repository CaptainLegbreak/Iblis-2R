extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef unsigned int FT_UInt;
typedef long FT_Long;
typedef long FT_Fixed;
typedef long FT_Pos;
#define FT_ZERO(p) memset((p), 0, sizeof(*(p)))

// FreeType PS_PrivateRec
struct PS_PrivateRec_FT
{
    FT_Int unique_id;                       // 0x00
    FT_Int lenIV;                           // 0x04
    FT_Byte num_blue_values;                // 0x08
    FT_Byte num_other_blues;                // 0x09
    FT_Byte num_family_blues;               // 0x0A
    FT_Byte num_family_other_blues;         // 0x0B
    FT_Short blue_values[14];               // 0x0C
    FT_Short other_blues[10];               // 0x28
    FT_Short family_blues[14];              // 0x3C
    FT_Short family_other_blues[10];        // 0x58
    FT_Fixed blue_scale;                    // 0x6C
    FT_Int blue_shift;                      // 0x70
    FT_Int blue_fuzz;                       // 0x74
    FT_UShort standard_width[1];            // 0x78
    FT_UShort standard_height[1];           // 0x7A
    FT_Byte num_snap_widths;                // 0x7C
    FT_Byte num_snap_heights;               // 0x7D
    FT_Bool force_bold;                     // 0x7E
    FT_Bool round_stem_up;                  // 0x7F
    FT_Short snap_widths[13];               // 0x80
    FT_Short snap_heights[13];              // 0x9A
    FT_Fixed expansion_factor;              // 0xB4
    FT_Long language_group;                 // 0xB8
    FT_Long password;                       // 0xBC
    FT_Short min_feature[2];                // 0xC0
};
typedef PS_PrivateRec_FT* PS_Private;
// FreeType CFF_PrivateRec, up to language_group
struct CFF_PrivateRec_FT
{
    FT_Byte num_blue_values;                // 0x00
    FT_Byte num_other_blues;                // 0x01
    FT_Byte num_family_blues;               // 0x02
    FT_Byte num_family_other_blues;         // 0x03
    FT_Pos blue_values[14];                 // 0x04
    FT_Pos other_blues[10];                 // 0x3C
    FT_Pos family_blues[14];                // 0x64
    FT_Pos family_other_blues[10];          // 0x9C
    FT_Fixed blue_scale;                    // 0xC4
    FT_Pos blue_shift;                      // 0xC8
    FT_Pos blue_fuzz;                       // 0xCC
    FT_Pos standard_width;                  // 0xD0
    FT_Pos standard_height;                 // 0xD4
    FT_Byte num_snap_widths;                // 0xD8
    FT_Byte num_snap_heights;               // 0xD9
    FT_Pos snap_widths[13];                 // 0xDC
    FT_Pos snap_heights[13];                // 0x110
    FT_Bool force_bold;                     // 0x144
    FT_Fixed force_bold_threshold;          // 0x148
    FT_Int lenIV;                           // 0x14C
    FT_Int language_group;                  // 0x150
};
typedef CFF_PrivateRec_FT* CFF_Private;
// FreeType CFF_SubFontRec, up to private_dict
struct CFF_SubFontRec_Priv_FT
{
    char unk0x000[0xC0];
    CFF_PrivateRec_FT private_dict;         // 0x0C0
};
typedef CFF_SubFontRec_Priv_FT* CFF_SubFont;

// FreeType cff_make_private_dict (cffobjs.c)
// 0x00000001409E2D60
void sub_00000001409E2D60(CFF_SubFont subfont, PS_Private priv)
{
    CFF_Private cpriv = &subfont->private_dict;
    FT_UInt n, count;

    FT_ZERO(priv);

    count = priv->num_blue_values = cpriv->num_blue_values;
    for (n = 0; n < count; n++)
        priv->blue_values[n] = (FT_Short)cpriv->blue_values[n];

    count = priv->num_other_blues = cpriv->num_other_blues;
    for (n = 0; n < count; n++)
        priv->other_blues[n] = (FT_Short)cpriv->other_blues[n];

    count = priv->num_family_blues = cpriv->num_family_blues;
    for (n = 0; n < count; n++)
        priv->family_blues[n] = (FT_Short)cpriv->family_blues[n];

    count = priv->num_family_other_blues = cpriv->num_family_other_blues;
    for (n = 0; n < count; n++)
        priv->family_other_blues[n] = (FT_Short)cpriv->family_other_blues[n];

    priv->blue_scale = cpriv->blue_scale;
    priv->blue_shift = (FT_Int)cpriv->blue_shift;
    priv->blue_fuzz = (FT_Int)cpriv->blue_fuzz;

    priv->standard_width[0] = (FT_UShort)cpriv->standard_width;
    priv->standard_height[0] = (FT_UShort)cpriv->standard_height;

    count = priv->num_snap_widths = cpriv->num_snap_widths;
    for (n = 0; n < count; n++)
        priv->snap_widths[n] = (FT_Short)cpriv->snap_widths[n];

    count = priv->num_snap_heights = cpriv->num_snap_heights;
    for (n = 0; n < count; n++)
        priv->snap_heights[n] = (FT_Short)cpriv->snap_heights[n];

    priv->force_bold = cpriv->force_bold;
    priv->language_group = cpriv->language_group;
    priv->lenIV = cpriv->lenIV;
}
