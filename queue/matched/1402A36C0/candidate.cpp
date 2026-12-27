// The Debug build's source for this function (Iblis-2R-Debug 0x140B432A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_140A2B880 {
struct Object_140A2B880;
struct Object_140A2B880
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};

static __forceinline int sub_0000000140A2B880(Object_140A2B880* pArg1, int nArg2, int nArg3)
{
    if (nArg2 < pArg1->n00)
        return 0;
    if (nArg3 < pArg1->n04)
        return 0;
    if (nArg2 >= pArg1->n00 + pArg1->n08)
        return 0;
    if (nArg3 >= pArg1->n04 + pArg1->n0C)
        return 0;
    return 1;
}

}
namespace dbg_140B4C780 {
static __forceinline long long sub_0000000140B4C780(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140B4C9B0 {
struct Object_140999AE0;
struct Object_140999AE0_1;
struct Object_140999AE0_1
{
    Object_140999AE0* p00;                  // 0x00
    void* p08;                              // 0x08
};
struct Object_140999AE0
{
    char _unk0x00[0x48];
};

static __forceinline void* sub_0000000140B4C9B0(Object_140999AE0_1* pArg1)
{
    return &pArg1->p00[(long long)pArg1->p08];
}

}
namespace dbg_143EAE420 {
#define BC_ASSERT(...) ((void)0)
struct sub_0000000143EAE420_Object
{
    char _unk0x00[0x18];
    int n18;                                    // +0x18
};

static __forceinline int sub_0000000143EAE420(sub_0000000143EAE420_Object* hStats)
{
    BC_ASSERT(hStats);
    return hStats->n18;
}
#undef BC_ASSERT
}
struct Object_140B432A0;
struct Object_140B432A0_1;
struct Object_140B432A0_2;
struct Object_140B432A0_3;
struct Object_140B432A0_4;
struct Object_140B432A0_4
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
    int n0C;                                // 0x0C
    char _unk0x10[0x8];
    int n18;                                // 0x18
    char _unk0x1C[0x4];
    void* p20;                              // 0x20
    char _unk0x28[0x10];
    int n38;                                // 0x38
    unsigned char n3C;                      // 0x3C
    unsigned char n3D;                      // 0x3D
    unsigned char n3E;                      // 0x3E
    char _unk0x3F[0x1];
    long long n40;                          // 0x40
};
struct Object_140B432A0_3
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct Object_140B432A0_2
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
    int n0C;                                // 0x0C
};
struct Object_140B432A0_1
{
    char _unk0x00[0x20];
    unsigned char n20;                      // 0x20
};
struct Object_140B432A0
{
    char _unk0x00[0x60];
    int n68;                                // 0x68
    int n6C;                                // 0x6C
    char _unk0x70[0x20];
    Object_140B432A0_1* p90;                // 0x90
};

static __forceinline int sub_0000000140A2B880(void* a0, int a1, int a2) { return dbg_140A2B880::sub_0000000140A2B880((dbg_140A2B880::Object_140A2B880*)a0, a1, a2); }
static __forceinline void* sub_0000000140B4C780(void* a0) { return (void*)(unsigned long long)dbg_140B4C780::sub_0000000140B4C780((char*)a0); }
static __forceinline void* sub_0000000140B4C9B0(void* a0) { return (void*)dbg_140B4C9B0::sub_0000000140B4C9B0((dbg_140B4C9B0::Object_140999AE0_1*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))
static __forceinline int sub_0000000143EAE420(void* a0) { return dbg_143EAE420::sub_0000000143EAE420((dbg_143EAE420::sub_0000000143EAE420_Object*)a0); }

// 0x00000001402A36C0
void sub_00000001402A36C0(Object_140B432A0* pArg1, int nArg2, Object_140B432A0_3* pArg3, long long nArg4, int nArg5)
{
    (void)(pArg1->p90 || (_wassert((wchar_t const*)L"ptRoom->ptDrlgTiles", (wchar_t const*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Drlg\\Preset.cpp", 0x99E), 0));
    Object_140B432A0_2 tLocal1 = {};
    tLocal1.n00 = pArg3->n00 - 1;
    tLocal1.n04 = pArg3->n04 - 1;
    tLocal1.n08 = pArg3->n08 + 2;
    tLocal1.n0C = pArg3->n0C + 2;
    void* pLocal2 = &pArg1->p90->n20;
    Object_140B432A0_4* pLocal3 = (Object_140B432A0_4*)sub_0000000140B4C780(pLocal2);
    for (Object_140B432A0_4* pLocal4 = (Object_140B432A0_4*)sub_0000000140B4C9B0(pLocal2); pLocal3 != pLocal4; ++pLocal3)
    {
        Object_140B432A0_4* pLocal5 = pLocal3;
        int nLocal6;
        int nLocal7;
        if (pLocal5->n18 & 0x200 && (nLocal6 = pLocal5->n08 + pArg1->n68, (nLocal7 = pLocal5->n0C + pArg1->n6C, sub_0000000140A2B880(&tLocal1, nLocal6, nLocal7))))
        {
            if (nArg5 != 0)
            {
                pLocal5->n38 |= 4;
                pLocal5->n40 = nArg4;
            }
            else
            {
                pLocal5->n38 &= -5;
                pLocal5->n18 &= -9;
            }
            continue;
        }
        int nLocal8;
        int nLocal9;
        if (!(pLocal5->n18 & 0x100) && sub_0000000143EAE420(pLocal5->p20) == nArg2 && (nLocal8 = pLocal5->n08 + pArg1->n68, (nLocal9 = pLocal5->n0C + pArg1->n6C, sub_0000000140A2B880(&tLocal1, nLocal8, nLocal9))))
        {
            pLocal5->n38 |= 2;
            if (nArg5 != 0)
            {
                pLocal5->n3D = 0;
                pLocal5->n3E = 255;
                if (pLocal5->n3C == pLocal5->n3D)
                    pLocal5->n40 = nArg4;
                else
                    pLocal5->n40 = nArg4 - (long long)((pLocal5->n3C - pLocal5->n3D) * 500 / (pLocal5->n3E - pLocal5->n3D));
            }
            else
            {
                pLocal5->n3D = 255;
                pLocal5->n3E = 0;
                if (pLocal5->n3C == pLocal5->n3D)
                    pLocal5->n40 = nArg4;
                else
                    pLocal5->n40 = nArg4 - (long long)((pLocal5->n3D - pLocal5->n3C) * 500 / (pLocal5->n3D - pLocal5->n3E));
            }
        }
    }
}
