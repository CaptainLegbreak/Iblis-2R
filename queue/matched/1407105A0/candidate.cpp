// The Debug build's source for this function (Iblis-2R-Debug 0x14187F3B0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
namespace dbg_1417D4D50 {
struct IAllocator_415AEB00;
struct Object_1417D4D50;
struct Object_1417D4D50_1;
struct Object_1417D4D50
{
    char _unk0x00[0x8];
    void* p08;                          // 0x08
};
struct Object_1417D4D50_1
{
    Object_1417D4D50* p00;              // 0x00
};

extern void* g_0000000141E09430;   // 0x0000000141E09430
// iblis: differs the debug build's source gives it this type
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void* sub_00000001417D4D50(int nArg1, int nArg2, void* pArg3, int nArg4, void* pArg5)
{
    if (g_0000000141E09430)
    {
        void* pLocal1 = g_0000000141E09430;
        return ((void* (*)(int, int, void*, int, void*))pLocal1)(nArg1, nArg2, pArg3, nArg4, pArg5);
    }
    Object_1417D4D50_1* pLocal2 = (Object_1417D4D50_1*)bc::sub_0000000140B3AC60();
    void* pLocal3 = pLocal2->p00->p08;
    return ((void* (*)(void*, void*, void*))pLocal3)(pLocal2, (void*)(long long)nArg1, (void*)(long long)nArg2);
}

}
namespace dbg_1417D4DE0 {
struct IAllocator_415AEB00;
struct Interface_1417D4DE0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};

extern void* g_0000000141E09438;   // 0x0000000141E09438
// iblis: differs the debug build's source gives it this type
namespace bc {
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
}

static __forceinline void FreeMemory_140727C50(void* pArg1)
{
    if (g_0000000141E09438)
    {
        ((void (*)(void*))g_0000000141E09438)(pArg1);
        return;
    }
    void* pLocal1 = bc::sub_0000000140B3AC60();
    ((Interface_1417D4DE0*)pLocal1)->vf4(pArg1);
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_14187F3B0;
struct Object_14187F3B0
{
    short* p00;                             // 0x00
    short* p08;                             // 0x08
    short* p10;                             // 0x10
    short* p18;                             // 0x18
    int n20;                                // 0x20
};

static __forceinline void* sub_00000001417D4D50(int a0, int a1, void* a2, int a3, void* a4) { return (void*)dbg_1417D4D50::sub_00000001417D4D50(a0, a1, (void*)a2, a3, (void*)a4); }
static __forceinline void FreeMemory_140727C50(void* a0) { dbg_1417D4DE0::FreeMemory_140727C50((void*)a0); }

// 0x00000001407105A0
void sub_00000001407105A0(Object_14187F3B0* pArg1, short* pArg2, int boneCount)
{
    BC_ASSERT_TEXT(boneCount > 0 && boneCount <= 0x7FFF, "0 < boneCount && boneCount <= dm_max_int16");
    int o_nLocal10 = 0; int& nLocal1 = o_nLocal10; for (; nLocal1 < boneCount; ++nLocal1)
    {
        BC_ASSERT_TEXT(pArg2[nLocal1] < nLocal1, "parentIndices[i] < i");
    }
    pArg1->p00 = (short*)sub_00000001417D4D50((int)((long long)(boneCount << 2) << 1), 16, (void*)"", 0, (void*)"");
    pArg1->p08 = &pArg1->p00[boneCount];
    pArg1->p10 = &pArg1->p08[boneCount];
    pArg1->p18 = &pArg1->p10[boneCount];
    pArg1->n20 = boneCount;
    memcpy(pArg1->p00, (const void*)pArg2, (long long)boneCount * sizeof(short));
    short* pLocal2 = (short*)sub_00000001417D4D50((int)((long long)(boneCount << 1) << 1), 16, (void*)"", 0, (void*)"");
    short* pLocal3 = pLocal2;
    short* pLocal4 = &pLocal3[boneCount];
    for (short nLocal5 = 0; nLocal5 < boneCount; ++nLocal5)
    {
        pLocal3[nLocal5] = -1;
        pLocal4[nLocal5] = -1;
        pArg1->p18[nLocal5] = 0;
        short nLocal6 = pArg2[nLocal5];
        if (nLocal6 == -1)
            continue;
        pLocal4[nLocal5] = pLocal3[nLocal6];
        pLocal3[nLocal6] = nLocal5;
        ++pArg1->p18[nLocal6];
    }
    short nLocal7 = 0;
    for (short nLocal8 = 0; nLocal8 < boneCount; ++nLocal8)
    {
        pArg1->p10[nLocal8] = nLocal7;
        nLocal7 += pArg1->p18[nLocal8];
    }
    for (short nLocal9 = 0; nLocal9 < boneCount; ++nLocal9)
    {
        short start = pArg1->p10[nLocal9];
        short count = 0;
        short nLocal10 = pLocal3[nLocal9];
        while (nLocal10 != -1)
        {
            BC_ASSERT_TEXT(count < pArg1->p18[nLocal9], "count < m_childCounts[i]");
            BC_ASSERT(start + count < boneCount);
            pArg1->p08[start + count] = nLocal10;
            ++count;
            nLocal10 = pLocal4[nLocal10];
        }
    }
    FreeMemory_140727C50(pLocal2);
}
