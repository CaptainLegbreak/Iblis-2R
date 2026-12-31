// The Debug build's source for this function (Iblis-2R-Debug 0x1404928E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
namespace dbg_1403F2ED0 {
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8

static __forceinline int sub_00000001403F2ED0()
{
    return g_0000000141DD23B8;
}

}
namespace dbg_140FFCA80 {
extern float g_0000000141DEF328;   // 0x0000000141DEF328

static __forceinline bool sub_0000000140FFCA80()
{
    return 1.0f > g_0000000141DEF328;
}

}
namespace dbg_1416CCAB0 {
extern int g_0000000141999C30;   // 0x0000000141999C30

static __forceinline int sub_00000001416CCAB0()
{
    return g_0000000141999C30;
}

}
namespace dbg_141973960 {
extern float g_00000001418B32E0[];   // 0x00000001418B32E0

static __forceinline float sub_0000000141973960(int nArg1)
{
    return ((float*)(&((int*)((char*)g_00000001418B32E0))[0]))[nArg1 + 128 & 511];
}

}
namespace dbg_1419739A0 {

static __forceinline float sub_00000001419739A0(int nArg1)
{
    return ((float*)(&((int*)((char*)::dbg_141973960::g_00000001418B32E0))[0]))[nArg1 & 511];
}

}
struct D2DataArrayStrc;
struct Object_1404928E0;
struct Object_1404928E0_1;
struct Object_1404928E0_1
{
    int an00[1];                            // 0x00
    char _unk0x04[0xC];
};
struct Object_1404928E0
{
    short n00;                              // 0x00
    char _unk0x02[0x2];
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    int n10;                                // 0x10
    char _unk0x14[0x8];
    int n1C;                                // 0x1C
    char _unk0x20[0x4];
    unsigned char n24;                      // 0x24
    unsigned char n25;                      // 0x25
    char _unk0x26[0x2];
};
struct D2DataArrayStrc
{
    char _unk0x00[0x110];
    int n110;                               // 0x110
    char _unk0x114[0xC];
    Object_1404928E0* p120;                 // 0x120
};

extern Object_1404928E0_1 g_000000014162F2D0[];   // 0x000000014162F2D0
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_000000014189D3E4;   // 0x000000014189D3E4
extern int g_000000014189D274;   // 0x000000014189D274
extern D2DataArrayStrc* g_0000000141DE3058;   // 0x0000000141DE3058
extern int g_0000000141DE3038;   // 0x0000000141DE3038
extern int g_0000000141DE3020;   // 0x0000000141DE3020
static __forceinline int sub_00000001403F2ED0() { return dbg_1403F2ED0::sub_00000001403F2ED0(); }
static __forceinline bool sub_0000000140FFCA80() { return dbg_140FFCA80::sub_0000000140FFCA80(); }
void sub_00000001404B90A0(int, int, int, int, unsigned char, unsigned char);   // 0x00000001404B90A0
static __forceinline int sub_00000001416CCAB0() { return dbg_1416CCAB0::sub_00000001416CCAB0(); }
static __forceinline float sub_0000000141973960(int a0) { return dbg_141973960::sub_0000000141973960(a0); }
static __forceinline float sub_00000001419739A0(int a0) { return dbg_1419739A0::sub_00000001419739A0(a0); }

// 0x00000001400B1370
void sub_00000001400B1370(void* pArg1)
{
    if (sub_00000001416CCAB0() || !sub_0000000140FFCA80())
        return;
    int nLocal1 = 0;
    int nLocal2 = g_000000014189D3E0;
    int nLocal3 = 0;
    int nLocal4 = g_000000014189D3E4 - g_000000014189D274;
    switch (sub_00000001403F2ED0())
    {
    case 1:
        nLocal2 -= g_000000014189D3E0 / 4 << 1;
        break;
    case 2:
        nLocal1 = g_000000014189D3E0 / 4 * 2 + nLocal1;
    }
    int nLocal5 = 0;
    for (Object_1404928E0* pLocal6 = g_0000000141DE3058->p120; nLocal5 <= g_0000000141DE3058->n110; ++nLocal5, ++pLocal6)
    {
        if (pLocal6->n00)
        {
            if (g_0000000141DE3020 != 0)
            {
                if (pLocal6->n04 >= nLocal1 && pLocal6->n04 < nLocal2 && pLocal6->n08 >= nLocal3 && pLocal6->n08 < nLocal4 && pLocal6->n10 < 8 && pLocal6->n10 >= 0)
                {
                    Object_1404928E0_1* pLocal7 = &g_000000014162F2D0[pLocal6->n10];
                    sub_00000001404B90A0(pLocal6->n04 + pLocal7->an00[0], pLocal6->n08 + pLocal7->an00[1], pLocal6->n04 + pLocal7->an00[2], pLocal6->n08 + pLocal7->an00[3], pLocal6->n24, pLocal6->n25);
                    pLocal7 = &g_000000014162F2D0[pLocal6->n10 + 1];
                    sub_00000001404B90A0(pLocal6->n04 + pLocal7->an00[0], pLocal6->n08 + pLocal7->an00[1], pLocal6->n04 + pLocal7->an00[2], pLocal6->n08 + pLocal7->an00[3], pLocal6->n24, pLocal6->n25);
                }
            }
            else if (pLocal6->n1C != 0)
            {
                if (pLocal6->n04 >= nLocal1 && pLocal6->n04 < nLocal2 && pLocal6->n08 >= nLocal3 && pLocal6->n08 < nLocal4)
                    sub_00000001404B90A0(pLocal6->n04, pLocal6->n08, pLocal6->n04, pLocal6->n08, pLocal6->n24, pLocal6->n25);
            }
            else
            {
                int nLocal8 = (int)((float)pLocal6->n10 * sub_0000000141973960(g_0000000141DE3038));
                int nLocal9 = (int)((float)pLocal6->n10 * sub_00000001419739A0(g_0000000141DE3038));
                int nLocal10 = pLocal6->n0C - pLocal6->n08;
                if (nLocal9 > nLocal10)
                {
                    nLocal8 = nLocal8 * nLocal10 / nLocal9;
                    nLocal9 = nLocal10;
                }
                int nLocal11 = pLocal6->n04 + nLocal8;
                int nLocal12 = pLocal6->n08 + nLocal9;
                if (pLocal6->n04 >= nLocal1 && pLocal6->n04 < nLocal2 && pLocal6->n08 >= nLocal3 && pLocal6->n08 < nLocal4 || nLocal11 >= nLocal1 && nLocal11 < nLocal2 && nLocal12 >= nLocal3 && nLocal12 < nLocal4)
                    sub_00000001404B90A0(pLocal6->n04, pLocal6->n08, nLocal11, nLocal12, pLocal6->n24, pLocal6->n25);
            }
        }
    }
}
