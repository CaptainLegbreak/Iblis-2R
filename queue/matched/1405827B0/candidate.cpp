// The Debug build's source for this function (Iblis-2R-Debug 0x14142E770) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_14142E770;
struct Object_14142E770_1;
struct Object_14142E770_1
{
    char _unk0x00[0xA84];
    int nA84;                               // 0xA84
};
struct Object_14142E770
{
    float f00;                              // 0x00
    float f04;                              // 0x04
};

extern char g_0000000141C81680[];   // 0x0000000141C81680
extern char g_0000000141C815F0[];   // 0x0000000141C815F0
extern char g_0000000141C81560[];   // 0x0000000141C81560

// 0x00000001405827B0
void sub_00000001405827B0(Object_14142E770_1* pArg1)
{
    float fLocal1 = 1.0f;
    float fLocal2 = 1.0f;
    float fLocal3 = fLocal1 / 1e+01f;
    float fLocal4 = fLocal2 / 1e+01f;
    Object_14142E770* pLocal5 = (Object_14142E770*)g_0000000141C81680;
    float* pLocal6 = (float*)g_0000000141C815F0;
    float* pLocal7 = (float*)g_0000000141C81560;
    for (int nLocal8 = 0; nLocal8 < 6; ++nLocal8)
    {
        for (int nLocal9 = 0; nLocal9 < 6; ++nLocal9)
        {
            int nLocal10 = 0;
            int nLocal11 = 0;
            if (pArg1->nA84 == 1)
            {
                if (nLocal9 == 0)
                {
                    ++nLocal10;
                    ++nLocal11;
                }
                else if (nLocal9 == 5)
                {
                    --nLocal10;
                    --nLocal11;
                }
                if (nLocal8 == 0)
                {
                    --nLocal10;
                    ++nLocal11;
                }
                else if (nLocal8 == 5)
                {
                    ++nLocal10;
                    --nLocal11;
                }
            }
            float fLocal12 = (float)(nLocal10 + 80) / 1.6e+02f;
            float fLocal13 = (float)nLocal11 / 8e+01f;
            float fLocal14 = fLocal12 + (float)(nLocal9 - nLocal8) * fLocal3;
            float fLocal15 = fLocal13 + (float)(nLocal9 + nLocal8) * fLocal4;
            pLocal5->f00 = fLocal14;
            pLocal5->f04 = fLocal15;
            *pLocal6 = fLocal14;
            *pLocal7 = fLocal15;
            ++pLocal5;
            ++pLocal6;
            ++pLocal7;
        }
    }
}
