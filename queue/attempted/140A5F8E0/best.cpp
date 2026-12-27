// The Debug build's source for this function (Iblis-2R-Debug 0x14340FF30) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_14340FF30;
struct Object_14340FF30
{
    char _unk0x00[0x10];
    short* p10;                             // 0x10
    char _unk0x18[0x8];
    unsigned short* p20;                    // 0x20
    char _unk0x28[0x10];
    int n38;                                // 0x38
    char _unk0x3C[0x10];
    int n4C;                                // 0x4C
    int n50;                                // 0x50
};

extern unsigned char g_000000014159A3F0[];   // 0x000000014159A3F0
#define _wassert(...) ((void)0)

extern char g_000000014157A77C[];   // 0x000000014157A77C

// 0x0000000140A5F8E0
int sub_0000000140A5F8E0(Object_14340FF30* pArg1, unsigned int nArg2, unsigned short** pArg3, int nArg4)
{
    (void)((int)nArg2 >= 0 || (_wassert((wchar_t const*)L"c >= 0", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\ICU_legacy\\5.8.1-src-revision-4\\noarch\\src\\common\\ucase.cpp", 0x499), 0));
    unsigned int nLocal1 = nArg2;
    unsigned short* pLocal2 = pArg1->p20;
    int nLocal3;
    if (nArg2 < 0xD800)
        nLocal3 = pArg1->p20[(int)nArg2 >> 5] * 4 + (nArg2 & 0x1F);
    else
    {
        int nLocal4;
        if (nArg2 <= 0xFFFF)
        {
            unsigned short* pLocal5 = pArg1->p20;
            nLocal4 = pLocal5[((int)nArg2 <= 0xDBFF ? 320 : 0) + ((int)nArg2 >> 5)] * 4 + (nArg2 & 0x1F);
        }
        else
            nLocal4 = nArg2 > 0x10FFFF ? pArg1->n38 + 128 : (int)nArg2 >= pArg1->n4C ? pArg1->n50 : pArg1->p20[pArg1->p20[((int)nArg2 >> 11) + 0x820] + ((int)nArg2 >> 5 & 0x3F)] * 4 + (nArg2 & 0x1F);
        nLocal3 = nLocal4;
    }
    unsigned short nLocal6 = pLocal2[nLocal3];
    if (!(nLocal6 & 0x10))
    {
        if ((nLocal6 & 3) >= 2)
            nLocal1 = nArg2 + ((short)nLocal6 >> 7);
    }
    else
    {
        unsigned short* pLocal7 = (unsigned short*)(&pArg1->p10[nLocal6 >> 5]);
        unsigned short nLocal8 = *pLocal7;
        ++pLocal7;
        unsigned short nLocal9 = nLocal8;
        unsigned short* pLocal10 = pLocal7;
        if (nLocal9 & 0x8000)
        {
            if (!(nArg4 & 0xFF))
            {
                if (nArg2 == 73)
                    return 105;
                else if (nArg2 == 304)
                {
                    *pArg3 = (unsigned short*)g_000000014157A77C;
                    return 2;
                }
            }
            else if (nArg2 == 73)
                return 305;
            else if (nArg2 == 304)
                return 105;
        }
        else if (nLocal9 & 0x80)
        {
            int nLocal11;
            if (!(nLocal9 & 0x100))
            {
                pLocal7 = &pLocal7[(unsigned long long)(unsigned int)g_000000014159A3F0[nLocal9 & 0x7F]];
                nLocal11 = *pLocal7;
            }
            else
            {
                pLocal7 = &pLocal7[g_000000014159A3F0[nLocal9 & 0x7F] << 1];
                int nLocal12 = *pLocal7;
                ++pLocal7;
                nLocal11 = nLocal12;
                nLocal11 = nLocal11 << 16 | *pLocal7;
            }
            ++pLocal7;
            pLocal7 = &pLocal7[nLocal11 & 0xF];
            nLocal11 = nLocal11 >> 4 & 0xF;
            if (nLocal11 != 0)
            {
                *pArg3 = pLocal7;
                return nLocal11;
            }
        }
        int nLocal13;
        if (nLocal9 & 2)
            nLocal13 = 1;
        else if (nLocal9 & 1)
            nLocal13 = 0;
        else
            return ~nArg2;
        if (!(nLocal9 & 0x100))
        {
            pLocal10 = &pLocal10[(unsigned long long)(unsigned int)g_000000014159A3F0[nLocal9 & (1 << nLocal13) - 1]];
            nLocal1 = *pLocal10;
        }
        else
        {
            pLocal10 = &pLocal10[g_000000014159A3F0[nLocal9 & (1 << nLocal13) - 1] << 1];
            unsigned int nLocal14 = *pLocal10;
            ++pLocal10;
            nLocal1 = nLocal14;
            nLocal1 = nLocal1 << 16 | *pLocal10;
        }
    }
    return nLocal1 == nArg2 ? ~nLocal1 : nLocal1;
}
