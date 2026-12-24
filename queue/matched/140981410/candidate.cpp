typedef unsigned char FT_Byte;
typedef unsigned char FT_Bool;
typedef short FT_Short;
typedef unsigned short FT_UShort;
typedef int FT_Int;
typedef int FT_Int32;
typedef unsigned int FT_UInt;
typedef unsigned int FT_UInt32;
typedef long FT_Long;
typedef long FT_Pos;
typedef long FT_Fixed;
typedef unsigned long long FT_Offset;
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
#define FT_MEM_ZERO(dest, count) memset(dest, 0, (unsigned long long)(count))
#define FT_ZERO(p) FT_MEM_ZERO(p, sizeof(*(p)))

// FreeType PS_PrivateRec (t1tables.h)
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

// FreeType CFF_PrivateRec (cfftypes.h)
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
    FT_Fixed expansion_factor;              // 0x154
    FT_Long initial_random_seed;            // 0x158
    FT_Long local_subrs_offset;             // 0x15C
    FT_Pos default_width;                   // 0x160
    FT_Pos nominal_width;                   // 0x164
    FT_UInt vsindex;                        // 0x168
    struct CFF_SubFontRec_FT* subfont;      // 0x170
};
typedef CFF_PrivateRec_FT* CFF_Private;

// FreeType CFF_SubFontRec (cfftypes.h), private_dict and random
struct CFF_SubFontRec_FT
{
    FT_Byte font_dict[0xC0];                // 0x00
    CFF_PrivateRec_FT private_dict;         // 0xC0
    FT_Byte pad_238[0x2C8 - 0x238];
    FT_UInt32 random;                       // 0x2C8
};
typedef CFF_SubFontRec_FT* CFF_SubFont;

// FreeType FT_Face_InternalRec, only random_seed
struct FT_Face_InternalRec_FT
{
    FT_Byte pad_0[0x54];
    FT_Int32 random_seed;                   // 0x54
};

// FreeType FT_FaceRec, only internal
struct FT_FaceRec_FT
{
    FT_Byte pad_0[0xD0];
    FT_Face_InternalRec_FT* internal;       // 0xD0
};
typedef FT_FaceRec_FT* FT_Face;

// FreeType cff_random (cffobjs.c / psobjs.c)
static __forceinline FT_UInt32 cff_random(FT_UInt32 r)
{
    /* a 32bit version of the `xorshift' algorithm */
    r ^= r << 13;
    r ^= r >> 17;
    r ^= r << 5;

    return r;
}

// FreeType t1_make_subfont (psobjs.c)
// 0x0000000140981410
void sub_0000000140981410(FT_Face face, PS_Private priv, CFF_SubFont subfont)
{
    CFF_Private cpriv = &subfont->private_dict;
    FT_UInt n, count;

    FT_ZERO(subfont);
    FT_ZERO(cpriv);

    count = cpriv->num_blue_values = priv->num_blue_values;
    for (n = 0; n < count; n++)
        cpriv->blue_values[n] = (FT_Pos)priv->blue_values[n];

    count = cpriv->num_other_blues = priv->num_other_blues;
    for (n = 0; n < count; n++)
        cpriv->other_blues[n] = (FT_Pos)priv->other_blues[n];

    count = cpriv->num_family_blues = priv->num_family_blues;
    for (n = 0; n < count; n++)
        cpriv->family_blues[n] = (FT_Pos)priv->family_blues[n];

    count = cpriv->num_family_other_blues = priv->num_family_other_blues;
    for (n = 0; n < count; n++)
        cpriv->family_other_blues[n] = (FT_Pos)priv->family_other_blues[n];

    cpriv->blue_scale = priv->blue_scale;
    cpriv->blue_shift = (FT_Pos)priv->blue_shift;
    cpriv->blue_fuzz = (FT_Pos)priv->blue_fuzz;

    cpriv->standard_width = (FT_Pos)priv->standard_width[0];
    cpriv->standard_height = (FT_Pos)priv->standard_height[0];

    count = cpriv->num_snap_widths = priv->num_snap_widths;
    for (n = 0; n < count; n++)
        cpriv->snap_widths[n] = (FT_Pos)priv->snap_widths[n];

    count = cpriv->num_snap_heights = priv->num_snap_heights;
    for (n = 0; n < count; n++)
        cpriv->snap_heights[n] = (FT_Pos)priv->snap_heights[n];

    cpriv->force_bold = priv->force_bold;
    cpriv->lenIV = priv->lenIV;
    cpriv->language_group = priv->language_group;
    cpriv->expansion_factor = priv->expansion_factor;

    cpriv->subfont = subfont;

    /* Initialize the random number generator. */
    if (face->internal->random_seed != -1)
    {
        /* If we have a face-specific seed, use it.    */
        /* If non-zero, update it to a positive value. */
        subfont->random = (FT_UInt32)face->internal->random_seed;
        if (face->internal->random_seed)
        {
            do
            {
                face->internal->random_seed = (FT_Int32)cff_random(
                    (FT_UInt32)face->internal->random_seed);

            } while (face->internal->random_seed < 0);
        }
    }
    if (!subfont->random)
    {
        FT_UInt32 seed;

        /* compute random seed from some memory addresses */
        seed = (FT_UInt32)((FT_Offset)(char*)&seed ^
                           (FT_Offset)(char*)&face ^
                           (FT_Offset)(char*)&subfont);
        seed = seed ^ (seed >> 10) ^ (seed >> 20);
        if (seed == 0)
            seed = 0x7384;

        subfont->random = seed;
    }
}
