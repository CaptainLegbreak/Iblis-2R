#include "D2Assert.h"
// Whether a skill may be used given the player's option flags: skill 0xC9, 0xD2 and 0xFB have their own rules, the
// others need option 0x20 and then one flag each.
struct Options_1404115D0
{
    char pad00[0x1C];
    unsigned char b1C_0 : 1;                // 0x1C
    unsigned char b1C_1 : 1;
    unsigned char b1C_2 : 1;
    unsigned char b1C_3 : 1;
    unsigned char b1C_4 : 1;
    unsigned char b1C_5 : 1;
    unsigned char b1C_6 : 1;
    unsigned char b1C_7 : 1;
    unsigned char b1D_0 : 1;                // 0x1D
    unsigned char b1D_1 : 1;
    unsigned char b1D_2 : 1;
    unsigned char b1D_3 : 1;
    unsigned char b1D_4 : 1;
    unsigned char b1D_5 : 1;
    unsigned char b1D_6 : 1;
    unsigned char b1D_7 : 1;
};

struct Context_1404115D0
{
    char pad00[0x11];
    unsigned char b11;                      // 0x11
    char pad12[0x02];
    unsigned char b14;                      // 0x14
    char pad15[0x0C];
    unsigned char b21;                      // 0x21
    char pad22[0x0D];
    unsigned char b2F;                      // 0x2F
};

// 0x00000001404115D0
bool sub_00000001404115D0(Context_1404115D0* pContext, short nSkill, void* pUnused, Options_1404115D0** ppOptions)
{
    if (nSkill == 0xC9)
    {
        D2_ASSERT(ppOptions);
        Options_1404115D0* pOptions = *ppOptions;
        if (pOptions->b1C_0)
            return false;
        if (pContext->b14 == 1 && !pOptions->b1C_3 && pOptions->b1C_4)
            return false;
        if (pContext->b14 != 1 && !pOptions->b1C_3)
            return false;
        return true;
    }
    if (nSkill == 0xD2)
    {
        D2_ASSERT(ppOptions);
        if ((*ppOptions)->b1C_4)
            return true;
        return false;
    }
    if (nSkill == 0xFB)
    {
        if (pContext->b11 == 1 && pContext->b21 == 1 && pContext->b2F == 0)
            return true;
        return false;
    }
    D2_ASSERT(ppOptions);
    Options_1404115D0* pOptions = *ppOptions;
    if (!pOptions->b1D_5)
        return false;
    if (nSkill == 0xB0)
    {
        if (pOptions->b1C_6)
            return false;
        return true;
    }
    if (nSkill == 0xAF)
    {
        if (pOptions->b1C_7)
            return false;
        return true;
    }
    if (nSkill == 0xB1)
    {
        if (pOptions->b1D_0)
            return false;
        return true;
    }
    if (nSkill == 0xCA)
    {
        if (pOptions->b1D_1)
            return false;
        return true;
    }
    if (nSkill == 0xF4)
    {
        if (pOptions->b1D_2)
            return false;
        return true;
    }
    if (nSkill == 0xB2)
    {
        if (pOptions->b1D_3)
            return false;
        return true;
    }
    return false;
}
