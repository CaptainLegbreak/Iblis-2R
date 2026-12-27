// The Debug build's source for this function (Iblis-2R-Debug 0x1435E4110) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140FB2D00 {
extern "C" int memcmp(const void*, const void*, unsigned long long);

static __forceinline bool sub_0000000140FB2D00(void* pArg1, void* pArg2, unsigned long long nArg3)
{
    return !memcmp(pArg1, pArg2, nArg3);
}

}
namespace dbg_1434DC4C0 {
struct Object_1434DC4C0;
struct Object_1434DC4C0_1;
struct Object_1434DC4C0_1
{
    unsigned char n00;                      // 0x00
};
struct Object_1434DC4C0
{
    unsigned char n00;                      // 0x00
};

static __forceinline bool sub_0000000140FB2D00(void* a0, void* a1, void* a2) { return dbg_140FB2D00::sub_0000000140FB2D00((void*)a0, (void*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline bool sub_00000001434DC4C0(Object_1434DC4C0* pArg1, Object_1434DC4C0_1* pArg2)
{
    return sub_0000000140FB2D00(&pArg1->n00, &pArg2->n00, (void*)16);
}

}
namespace dbg_1435E6FF0 {
struct Object_1403C3130;
struct Object_1403C3130
{
    char _unk0x00[0x10];
    int n10;                                // 0x10
};

static __forceinline bool sub_00000001435E6FF0(Object_1403C3130* pArg1)
{
    return pArg1->n10 == 0;
}

}
struct Object_1434DC4C0;
struct Object_1434DC4C0_1;
struct Object_1435E4110;
struct Object_1435E4110_1;
struct Object_1435E4110_1
{
    char _unk0x00[0x38];
    unsigned char n38;                      // 0x38
    char _unk0x39[0xF];
    int n48;                                // 0x48
    unsigned char n4C;                      // 0x4C
    char _unk0x4D[0xF];
    int n5C;                                // 0x5C
    char _unk0x60[0x20];
    unsigned char n80;                      // 0x80
    char _unk0x81[0xF];
    int n90;                                // 0x90
    unsigned char n94;                      // 0x94
    char _unk0x95[0xF];
    int nA4;                                // 0xA4
    char _unk0xA8[0x20];
    unsigned char nC8;                      // 0xC8
    char _unk0xC9[0xF];
    int nD8;                                // 0xD8
    unsigned char nDC;                      // 0xDC
    char _unk0xDD[0xF];
    int nEC;                                // 0xEC
    char _unk0xF0[0x20];
    unsigned char n110;                     // 0x110
    char _unk0x111[0xF];
    int n120;                               // 0x120
    unsigned char n124;                     // 0x124
    char _unk0x125[0xF];
    int n134;                               // 0x134
    char _unk0x138[0x20];
    unsigned char n158;                     // 0x158
    char _unk0x159[0xF];
    int n168;                               // 0x168
    unsigned char n16C;                     // 0x16C
    char _unk0x16D[0xF];
    int n17C;                               // 0x17C
    char _unk0x180[0x68];
    unsigned char n1E8;                     // 0x1E8
    char _unk0x1E9[0x7];
    unsigned char n1F0;                     // 0x1F0
};
struct Object_1435E4110
{
    char _unk0x00[0x8];
    Object_1435E4110_1* p08;                // 0x08
};

extern char g_00000001415C1538[];   // 0x00000001415C1538
// iblis: differs the debug build's source gives it this type
static __forceinline bool sub_00000001434DC4C0(Object_1434DC4C0* a0, Object_1434DC4C0_1* a1) { return dbg_1434DC4C0::sub_00000001434DC4C0((dbg_1434DC4C0::Object_1434DC4C0*)a0, (dbg_1434DC4C0::Object_1434DC4C0_1*)a1); }
static __forceinline bool sub_00000001435E6FF0(void* a0) { return dbg_1435E6FF0::sub_00000001435E6FF0((dbg_1435E6FF0::Object_1403C3130*)a0); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AD52D0
bool sub_0000000140AD52D0(Object_1435E4110* pArg1)
{
    if (pArg1->p08->n48 != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n38), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 264, (char const*)"Invalid build config. Download manifest C-Key is missing, but C-Size was specified.");
        return false;
    }
    if (pArg1->p08->n5C != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n4C), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 270, (char const*)"Invalid build config. Download manifest E-Key is missing, but E-Size was specified.");
        return false;
    }
    if (pArg1->p08->nD8 != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->nC8), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 276, (char const*)"Invalid build config. Size manifest C-Key is missing, but C-Size was specified.");
        return false;
    }
    if (pArg1->p08->nEC != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->nDC), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 282, (char const*)"Invalid build config. Size manifest E-Key is missing, but E-Size was specified.");
        return false;
    }
    if (pArg1->p08->n90 != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n80), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 288, (char const*)"Invalid build config. Install manifest C-Key is missing, but C-Size was specified.");
        return false;
    }
    if (pArg1->p08->nA4 != 0 && sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n94), (Object_1434DC4C0_1*)g_00000001415C1538))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 294, (char const*)"Invalid build config. Install manifest E-Key is missing, but E-Size was specified.");
        return false;
    }
    if (pArg1->p08->n1E8 > 0 && sub_00000001435E6FF0(&pArg1->p08->n1F0))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 300, (char const*)"Invalid build config. Static key layouts are missing.");
        return false;
    }
    if ((sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n158), (Object_1434DC4C0_1*)g_00000001415C1538) || sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n16C), (Object_1434DC4C0_1*)g_00000001415C1538) || pArg1->p08->n168 == 0 || pArg1->p08->n17C == 0) && (sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n110), (Object_1434DC4C0_1*)g_00000001415C1538) || sub_00000001434DC4C0((Object_1434DC4C0*)(&pArg1->p08->n124), (Object_1434DC4C0_1*)g_00000001415C1538) || pArg1->p08->n120 == 0 || pArg1->p08->n134 == 0))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 313, (char const*)"Invalid build config. Root file manifest (vfs-root) and encoding table are missing.");
        return false;
    }
    return true;
}
