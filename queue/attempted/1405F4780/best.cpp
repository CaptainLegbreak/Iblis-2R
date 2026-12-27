// The Debug build's source for this function (Iblis-2R-Debug 0x1415D21A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140539A70 {
static __forceinline bool sub_0000000140539A70(void* pArg1, float* pArg2, float* pArg3)
{
    return *pArg3 > *pArg2;
}

}
namespace dbg_1405390C0 {
static __forceinline bool sub_0000000140539A70(void* a0, void* a1, void* a2) { return dbg_140539A70::sub_0000000140539A70((void*)a0, (float*)a1, (float*)a2); }

static __forceinline void* sub_00000001405390C0(void* pArg1, void* pArg2, void* pArg3, unsigned char nArg4)
{
    void* pLocal1;
    if (sub_0000000140539A70(&nArg4, pArg1, pArg2))
        pLocal1 = pArg2;
    else
    {
        void* pLocal2 = sub_0000000140539A70(&nArg4, pArg3, pArg1) ? pArg3 : pArg1;
        pLocal1 = pLocal2;
    }
    void* pLocal3 = pLocal1;
    return pLocal3;
}

}
namespace dbg_140539080 {
static __forceinline void* sub_00000001405390C0(void* a0, void* a1, void* a2, unsigned char a3) { return (void*)dbg_1405390C0::sub_00000001405390C0((void*)a0, (void*)a1, (void*)a2, (unsigned char)a3); }

static __forceinline void* sub_0000000140539080(void* pArg1, void* pArg2, void* pArg3)
{
    unsigned char nLocal1;
    return sub_00000001405390C0(pArg1, pArg2, pArg3, nLocal1);
}

}
namespace dbg_1415D0450 {
struct Object_1415D0450;
struct Object_1415D0450
{
    float f00;                              // 0x00
    float f04;                              // 0x04
    float f08;                              // 0x08
    float f0C;                              // 0x0C
    float f10;                              // 0x10
    float f14;                              // 0x14
    float f18;                              // 0x18
    float f1C;                              // 0x1C
};

static __forceinline void* sub_0000000140539080(void* a0, void* a1, void* a2) { return (void*)dbg_140539080::sub_0000000140539080((void*)a0, (void*)a1, (void*)a2); }

static __forceinline void Set2(float& a, float& b, float x, float y) { a = x; b = y; }
static __forceinline void* sub_00000001415D0450(Object_1415D0450* pArg1)
{
    Set2(pArg1->f00, pArg1->f04, 0.0f, 0.0f);
    Set2(pArg1->f08, pArg1->f0C, 1.0f, 1.0f);
    pArg1->f10 = pArg1->f14 = 0.5f;
    pArg1->f18 = pArg1->f1C = 0.5f;
    float fLocal1 = 1.0f;
    float fLocal2 = 0.0f;
    pArg1->f00 = *(float*)sub_0000000140539080(&pArg1->f00, &fLocal2, &fLocal1);
    float fLocal3 = 1.0f;
    float fLocal4 = 0.0f;
    pArg1->f04 = *(float*)sub_0000000140539080(&pArg1->f00, &fLocal4, &fLocal3);
    float fLocal5 = 1.0f;
    float fLocal6 = 0.0f;
    pArg1->f08 = *(float*)sub_0000000140539080(&pArg1->f08, &fLocal6, &fLocal5);
    float fLocal7 = 1.0f;
    float fLocal8 = 0.0f;
    pArg1->f08 = *(float*)sub_0000000140539080(&pArg1->f08, &fLocal8, &fLocal7);
    float fLocal9 = 1.0f;
    float fLocal10 = 0.0f;
    pArg1->f10 = *(float*)sub_0000000140539080(&pArg1->f10, &fLocal10, &fLocal9);
    float fLocal11 = 1.0f;
    float fLocal12 = 0.0f;
    pArg1->f14 = *(float*)sub_0000000140539080(&pArg1->f10, &fLocal12, &fLocal11);
    float fLocal13 = 1.0f;
    float fLocal14 = 0.0f;
    pArg1->f18 = *(float*)sub_0000000140539080(&pArg1->f18, &fLocal14, &fLocal13);
    float fLocal15 = 1.0f;
    float fLocal16 = 0.0f;
    pArg1->f1C = *(float*)sub_0000000140539080(&pArg1->f18, &fLocal16, &fLocal15);
    return pArg1;
}

}
struct Object_1415B00B0;
struct Object_1415D0450;
struct Object_1415B00B0
{
    void* p00;                              // 0x00
    char _unk0x08[0x80];
    float f88;                              // 0x88
    float f8C;                              // 0x8C
    float f90;                              // 0x90
    unsigned char n94;                      // 0x94
    char _unk0x95[0x1F];
    float fB4;                              // 0xB4
    float fB8;                              // 0xB8
    float fBC;                              // 0xBC
    float fC0;                              // 0xC0
    float fC4;                              // 0xC4
    float fC8;                              // 0xC8
    float fCC;                              // 0xCC
    float fD0;                              // 0xD0
    float fD4;                              // 0xD4
    float fD8;                              // 0xD8
    int nDC;                                // 0xDC
    float fE0;                              // 0xE0
    float fE4;                              // 0xE4
    float fE8;                              // 0xE8
    float fEC;                              // 0xEC
    float fF0;                              // 0xF0
    float fF4;                              // 0xF4
    float fF8;                              // 0xF8
    float fFC;                              // 0xFC
    float f100;                             // 0x100
    float f104;                             // 0x104
};

extern char g_0000000141651448[];   // 0x0000000141651448
struct Object_1405F75A0;
Object_1405F75A0* sub_00000001405F75A0(Object_1405F75A0*, char const*, void*);   // 0x00000001405F75A0
static __forceinline void* Call_sub_00000001405F75A0(Object_1415B00B0* a0, void* a1, void* a2) { return (void*)sub_00000001405F75A0((Object_1405F75A0*)a0, (char const*)a1, (void*)a2); }
static __forceinline void* sub_00000001415D0450(Object_1415D0450* a0) { return (void*)dbg_1415D0450::sub_00000001415D0450((dbg_1415D0450::Object_1415D0450*)a0); }

// 0x00000001405F4780
void* sub_00000001405F4780(Object_1415B00B0* pArg1, void* pArg2, void* pArg3)
{
    Call_sub_00000001405F75A0(pArg1, pArg2, pArg3);
    pArg1->p00 = g_0000000141651448;
    pArg1->f88 = 0.4f;
    pArg1->f8C = 0.6f;
    pArg1->f90 = 2e+02f;
    sub_00000001415D0450((Object_1415D0450*)(&pArg1->n94));
    pArg1->fB4 = 3.0f;
    pArg1->fB8 = 256.0f;
    pArg1->fBC = 16.0f;
    pArg1->fC0 = 64.0f;
    pArg1->fC4 = 0.5f;
    pArg1->fC8 = 0.05f;
    pArg1->fCC = 0.285f;
    pArg1->fD0 = 0.5f;
    pArg1->fD4 = 0.071f;
    pArg1->fD8 = 0.25f;
    pArg1->nDC = 48;
    pArg1->fE0 = 0.1f;
    pArg1->fE4 = 0.15f;
    pArg1->fE8 = 48.0f;
    pArg1->fEC = 96.0f;
    pArg1->fF0 = 24.0f;
    pArg1->fF4 = 0.4f;
    pArg1->fF8 = 0.225f;
    pArg1->fFC = 0.4f;
    pArg1->f100 = 0.175f;
    pArg1->f104 = 0.034f;
    return pArg1;
}
