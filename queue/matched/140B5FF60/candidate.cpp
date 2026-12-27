// The Debug build's source for this function (Iblis-2R-Debug 0x1437F6F90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
namespace dbg_1437EE260 {
struct Object_1437EE260;
struct Object_1437EE260_1;
struct Object_1437EE260
{
    long long _unk0x00[128];
};
struct Object_1437EE260_1
{
    unsigned char n00;                  // 0x00
};

unsigned long crc32_little(unsigned long, unsigned char const*, unsigned long long);   // 0x0000000140B5D0B0
unsigned int sub_00000001437EEE20(unsigned int, unsigned long long, unsigned long long);

extern Object_1437EE260 g_00000001482780D0[];

static __forceinline int sub_00000001437EE260(unsigned int nArg1, unsigned long long nArg2, unsigned long long nArg3)
{
    if (!nArg2)
    {
        return 0;
    }
    if (true)
    {
        int nLocal1 = 1;
        if (*(unsigned char*)((char*)&nLocal1 + 0))
        {
            return crc32_little(nArg1, (unsigned char const*)nArg2, nArg3);
        }
        else
        {
            return sub_00000001437EEE20(nArg1, nArg2, nArg3);
        }
    }
    nArg1 ^= 0xFFFFFFFF;
    while (nArg3 >= 8)
    {
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
        ++nArg2;
        nArg3 -= 8;
    }
    if (nArg3)
    {
        do
        {
            nArg1 = ((int*)(&g_00000001482780D0[0]))[(int)((nArg1 ^ ((Object_1437EE260_1*)nArg2)->n00) & 255)] ^ nArg1 >> 8;
            ++nArg2;
            --nArg3;
        } while (nArg3);
    }
    return nArg1 ^ 0xFFFFFFFF;
}

}
namespace dbg_1437EE220 {
static __forceinline int sub_00000001437EE260(int a0, void* a1, void* a2) { return dbg_1437EE260::sub_00000001437EE260((unsigned int)a0, (unsigned long long)(unsigned long long)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline int sub_00000001437EE220(int nArg1, void* pArg2, int nArg3)
{
    return sub_00000001437EE260(nArg1, pArg2, (void*)(unsigned long long)(unsigned int)nArg3);
}

}
namespace dbg_1437FE370 {
unsigned long adler32_z(unsigned long, unsigned char const*, unsigned long long);   // 0x0000000140B616E0
static __forceinline int Call_adler32_z(int a0, void* a1, void* a2) { return (int)adler32_z((unsigned long)a0, (unsigned char const*)a1, (unsigned long long)(unsigned long long)a2); }

static __forceinline int sub_00000001437FE370(int nArg1, void* pArg2, int nArg3)
{
    return Call_adler32_z(nArg1, pArg2, (void*)(unsigned long long)(unsigned int)nArg3);
}

}
struct Object_1437F6F90;
struct Object_1437F6F90_1;
struct Object_1437F6F90_1
{
    char _unk0x00[0x2C];
    int n2C;                                // 0x2C
};
struct Object_1437F6F90
{
    long long n00;                          // 0x00
    unsigned int n08;                       // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x18];
    Object_1437F6F90_1* p28;                // 0x28
    char _unk0x30[0x1C];
    int n4C;                                // 0x4C
};

static __forceinline int sub_00000001437EE220(int a0, void* a1, int a2) { return dbg_1437EE220::sub_00000001437EE220(a0, (void*)a1, a2); }
static __forceinline int sub_00000001437FE370(int a0, void* a1, int a2) { return dbg_1437FE370::sub_00000001437FE370(a0, (void*)a1, a2); }

// 0x0000000140B5FF60
int sub_0000000140B5FF60(Object_1437F6F90* pArg1, void* pArg2, unsigned int nArg3)
{
    unsigned int nLocal1 = pArg1->n08;
    if (nLocal1 > nArg3)
        nLocal1 = nArg3;
    if (nLocal1 == 0)
        return 0;
    pArg1->n08 -= nLocal1;
    memcpy(pArg2, (const void*)pArg1->n00, nLocal1);
    if (pArg1->p28->n2C == 1)
        pArg1->n4C = sub_00000001437FE370(pArg1->n4C, pArg2, nLocal1);
    else if (pArg1->p28->n2C == 2)
        pArg1->n4C = sub_00000001437EE220(pArg1->n4C, pArg2, nLocal1);
    pArg1->n00 = (unsigned long long)nLocal1 + pArg1->n00;
    pArg1->n0C = pArg1->n0C + nLocal1;
    return nLocal1;
}
