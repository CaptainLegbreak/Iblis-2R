// The Debug build's source for this function (Iblis-2R-Debug 0x1416EC630) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1416EA940 {
struct Object_1416EA940;
struct Object_1416EA940_1;
struct Object_1416EA940_1
{
    char _unk0x00[0x228];
    Object_1416EA940* p228;                 // 0x228
};
struct Object_1416EA940
{
    unsigned char n00;                      // 0x00
    unsigned char n01;                      // 0x01
    unsigned char n02;                      // 0x02
};

struct Palette_1404B8670;
extern Palette_1404B8670* g_0000000141C817B0;   // 0x0000000141C817B0

static __forceinline int sub_00000001416EA940(int nArg1, int nArg2, int nArg3)
{
    int nLocal1 = 0;
    int nLocal2 = 0x7FFFFFFF;
    for (int nLocal3 = 0; nLocal3 < 13; ++nLocal3)
    {
        int nLocal4 = ((Object_1416EA940_1*)(*(void**)&g_0000000141C817B0))->p228[nLocal3].n00 - nArg1;
        int nLocal5 = ((Object_1416EA940_1*)(*(void**)&g_0000000141C817B0))->p228[nLocal3].n01 - nArg2;
        int nLocal6 = ((Object_1416EA940_1*)(*(void**)&g_0000000141C817B0))->p228[nLocal3].n02 - nArg3;
        int nLocal7 = nLocal4 * nLocal4 + nLocal5 * nLocal5 + nLocal6 * nLocal6;
        if (nLocal7 < nLocal2)
        {
            nLocal1 = nLocal3;
            nLocal2 = nLocal7;
        }
    }
    return nLocal1;
}

}
static __forceinline int sub_00000001416EA940(int a0, int a1, int a2) { return dbg_1416EA940::sub_00000001416EA940(a0, a1, a2); }

// 0x0000000140668CC0
int sub_0000000140668CC0(int nArg1, int nArg2, int nArg3)
{
    return sub_00000001416EA940(nArg1, nArg2, nArg3);
}
