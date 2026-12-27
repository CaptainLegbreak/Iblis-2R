// The Debug build's source for this function (Iblis-2R-Debug 0x14371A8B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "malloc.h"
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(int, int, void*, int, void*, int, void*, void*);
struct Object_14371A8B0;
struct Object_14371A8B0_1;
struct Object_14371A8B0_2;
struct Object_14371A8B0
{
    int n00;                            // 0x00
};
struct Object_14371A8B0_1
{
    int n00;                            // 0x00
};
struct Object_14371A8B0_2
{
    int n00;                            // 0x00
};

extern bool g_0000000141E3F40F;   // 0x0000000141E3F40F
struct HIMC__;
extern HIMC__* g_0000000141E3F518;   // 0x0000000141E3F518
extern "C" __declspec(dllimport) long __stdcall ImmGetCompositionStringW(HIMC__*, unsigned long, void*, unsigned long);

// 0x0000000140B43AE0
bool sub_0000000140B43AE0(Object_14371A8B0* pArg1, Object_14371A8B0_1* pArg2, Object_14371A8B0_2* pArg3, void* pArg4)
{
    if (!g_0000000141E3F40F || (long long)pArg4 & 0x4000)
    {
        return false;
    }
    unsigned int nLocal1 = ImmGetCompositionStringW(g_0000000141E3F518, 128, 0, 0);
    nLocal1 &= 0xFFFF;
    int nLocal2 = ImmGetCompositionStringW(g_0000000141E3F518, 32, 0, 0);
    if ((unsigned long long)(long long)nLocal2 <= 4)
    {
        return false;
    }
    void* pLocal3 = _alloca((long long)nLocal2);
    int nLocal4 = ImmGetCompositionStringW(g_0000000141E3F518, 32, pLocal3, nLocal2);
    int nLocal5 = 0;
    if (nLocal4 == -1 || nLocal4 == -2)
    {
        return false;
    }
    ((int*)pLocal3)[0] = 0;
    nLocal4 = (int)((unsigned long long)(long long)nLocal4 / 4);
    BC_ASSERT_TEXT(nLocal4 > 1, "values > 1");
    if (nLocal4 > 2)
    {
        int nLocal6 = 0;
        for (; nLocal6 < nLocal4 - 1; ++nLocal6)
        {
            if (nLocal1 >= (unsigned int)((int*)pLocal3)[nLocal6] && nLocal1 < (unsigned int)((int*)pLocal3)[nLocal6 + 1])
            {
                nLocal5 = nLocal6;
                break;
            }
        }
    }
    unsigned char aLocal7[512];
    nLocal2 = ImmGetCompositionStringW(g_0000000141E3F518, 16, aLocal7, 512);
    if (nLocal2 == -1 || nLocal2 == -2)
    {
        return false;
    }
    int nLocal8 = 0;
    for (; nLocal8 < nLocal4 - 1; ++nLocal8)
    {
        if (!aLocal7[(unsigned int)((int*)pLocal3)[nLocal8]])
        {
            nLocal5 = nLocal8;
            break;
        }
    }
    short aLocal9[512];
    nLocal2 = ImmGetCompositionStringW(g_0000000141E3F518, 8, aLocal9, 0x400);
    nLocal2 = (int)((unsigned long long)(long long)nLocal2 / 2);
    BC_ASSERT_TEXT((unsigned int)((int*)pLocal3)[nLocal5] <= (unsigned int)nLocal2, "clauseData[currentClause] <= uint32(length)");
    pArg1->n00 = WideCharToMultiByte(0xFDE9, 0, aLocal9, ((int*)pLocal3)[nLocal5], 0, 0, 0, 0);
    BC_ASSERT_TEXT((unsigned int)((int*)pLocal3)[nLocal5 + 1] <= (unsigned int)nLocal2, "clauseData[currentClause + 1] <= uint32(length)");
    pArg2->n00 = WideCharToMultiByte(0xFDE9, 0, &aLocal9[(unsigned int)((int*)pLocal3)[nLocal5]], ((int*)pLocal3)[nLocal5 + 1] - ((int*)pLocal3)[nLocal5], 0, 0, 0, 0) + pArg1->n00;
    BC_ASSERT_TEXT(nLocal1 <= (unsigned int)nLocal2, "cursor <= uint32(length)");
    pArg3->n00 = WideCharToMultiByte(0xFDE9, 0, aLocal9, nLocal1, 0, 0, 0, 0);
    return true;
}
