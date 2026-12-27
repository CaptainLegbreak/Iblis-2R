// The Debug build's source for this function (Iblis-2R-Debug 0x1435E47E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1405E4840 {
static __forceinline bool sub_00000001405E4840(int nArg1)
{
    return nArg1 == 32 || nArg1 == 9 || nArg1 == 10 || nArg1 == 11 || nArg1 == 12 || nArg1 == 13;
}

}
namespace dbg_1435E5780 {
static __forceinline bool bcIsWhitespace(int a0) { return dbg_1405E4840::sub_00000001405E4840(a0); }

static __forceinline void sub_00000001435E5780(char** pArg1, char* pArg2)
{
    while (*pArg1 < pArg2 && bcIsWhitespace(**pArg1))
    {
        ++*pArg1;
    }
}

}
namespace dbg_1435E6A70 {
static __forceinline void sub_00000001435E5780(void* a0, void* a1) { dbg_1435E5780::sub_00000001435E5780((char**)a0, (char*)a1); }
void* sub_00000001437C2F10(void*, void*, void*, void*);   // 0x0000000140B54150
// iblis: differs the debug build's source gives it this prototype

static __forceinline unsigned char sub_00000001435E6A70(unsigned long long* pArg1, unsigned long long nArg2, void* pArg3)
{
    sub_00000001435E5780(pArg1, (void*)nArg2);
    if (*pArg1 >= nArg2)
        return 0;
    unsigned char nLocal1 = 0;
    long long nLocal2 = (long long)sub_00000001437C2F10((void*)*pArg1, (void*)(nArg2 - *pArg1), pArg3, &nLocal1);
    if (nLocal1)
        return 0;
    *pArg1 += nLocal2;
    return 1;
}

}
struct Object_1435E47E0;
struct Object_1435E47E0
{
    char _unk0x00[0x10];
    unsigned char n10;                      // 0x10
    char _unk0x11[0x13];
    unsigned char n24;                      // 0x24
};

static __forceinline unsigned char sub_00000001435E6A70(void* a0, void* a1, void* a2) { return (unsigned char)dbg_1435E6A70::sub_00000001435E6A70((unsigned long long*)a0, (unsigned long long)(unsigned long long)a1, (void*)a2); }
void sub_0000000140B57020(const char*, int, const char*, int, const char*, ...);   // 0x0000000140B57020
#define LogRelease(channel, level, file, line, ...) ((level) < 4 ? (void)0 : (void)sub_0000000140B57020((const char*)channel, level, "<>", 0, (const char*)__VA_ARGS__))

// 0x0000000140AD5540
unsigned char sub_0000000140AD5540(void* pArg1, void* pArg2, void* pArg3, Object_1435E47E0* pArg4)
{
    if (!sub_00000001435E6A70(pArg2, pArg3, &pArg4->n10))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 381, (char const*)"Invalid build config. Missing or invalid C-Size value for manfiest key '%s'.", pArg1);
        return 0;
    }
    if (!sub_00000001435E6A70(pArg2, pArg3, &pArg4->n24))
    {
        if (0 != 1)
            LogRelease((char const*)"tact", 4, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\build\\3_1_1\\package_cache\\tact\\3.5.20\\src\\config\\config_reader.cpp", 387, (char const*)"Invalid build config. Missing or invalid E-Size value for manfiest key '%s'.", pArg1);
        return 0;
    }
    return 1;
}
