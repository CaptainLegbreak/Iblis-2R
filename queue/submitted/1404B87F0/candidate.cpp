#include <emmintrin.h>
// The Debug build's source for this function (Iblis-2R-Debug 0x141001A90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_14101B870 {
struct Object_14101B870;
struct Object_14101B870_1;
struct Object_14101B870_1
{
    float f[4];
};
struct Object_14101B870
{
    Object_14101B870_1 t00;                 // 0x00
    Object_14101B870_1 t10;                 // 0x10
    Object_14101B870_1 t20;                 // 0x20
    Object_14101B870_1 t30;                 // 0x30
    int n40;                                // 0x40
    unsigned char n44;                      // 0x44
    char _unk0x45[0x3];
    int n48;                                // 0x48
    int n4C;                                // 0x4C
    int n50;                                // 0x50
};

extern Object_14101B870_1 g_00000001499F5678;   // 0x00000001418A7488
// iblis: differs the debug build's source gives it this type

static __forceinline void* sub_000000014101B870(Object_14101B870* pArg1)
{
    pArg1->t00 = g_00000001499F5678;
    pArg1->t10 = g_00000001499F5678;
    pArg1->t20 = g_00000001499F5678;
    pArg1->t30 = g_00000001499F5678;
    pArg1->n40 = 3;
    pArg1->n44 = 0;
    pArg1->n48 = 0;
    pArg1->n4C = 0;
    pArg1->n50 = 0;
    return pArg1;
}

}
struct Object_14101B870;
struct Object_1411352C0;
struct Object_141001A90;
struct Object_141001A90_1;
struct Object_141001A90_2;
struct Object_141001A90_3;
struct Object_141001A90_4;
struct Object_141001A90_4;
struct Object_141001A90_6;
struct Object_141001A90
{
    char _unk0x00[0x14];
    int n14;                            // 0x14
};
struct Object_141001A90_1
{
    char _unk0x00[0x40];
    int n40;                            // 0x40
    unsigned char n44;                  // 0x44
    char _unk0x45[0x1B];
};
struct Object_141001A90_2
{
    char _unk0x00[0x40];
    unsigned char n40;                  // 0x40
};
struct Object_141001A90_3
{
    char _unk0x00[0x10];
    unsigned char n10;                  // 0x10
};
struct Object_141001A90_4
{
    alignas(16) float f[4];
};
struct Object_141001A90_6
{
    char _unk0x00[0xC];
    float f0C;                          // 0x0C
};

struct Flags_140580780;
extern Flags_140580780* g_0000000141C814B8;   // 0x0000000141C814B8
struct Style_1404B8670;
// non-original: noalias, because the link had the body and saw that it changes nothing the caller reads
__declspec(noalias) void sub_00000001404B7920(void*, int, int, int, Style_1404B8670 const*, bool);   // 0x00000001404B7920
static __forceinline void Call_sub_00000001404B7920(void* a0, int a1, int a2, void* a3, void* a4, unsigned char a5) { sub_00000001404B7920((void*)a0, a1, a2, (int)(unsigned long long)a3, (Style_1404B8670 const*)a4, (bool)a5); }
static __forceinline void* sub_000000014101B870(Object_14101B870* a0) { return (void*)dbg_14101B870::sub_000000014101B870((dbg_14101B870::Object_14101B870*)a0); }

// 0x00000001404B87F0
void sub_00000001404B87F0(void* pArg1, int nArg2, int nArg3)
{
    unsigned char nLocal1 = ((Object_141001A90*)(*(Object_1411352C0**)&g_0000000141C814B8))->n14 ? 192 : (unsigned char)255;
    Object_141001A90_1 tLocal2;
    sub_000000014101B870((Object_14101B870*)(&tLocal2));
    tLocal2.n44 = 1;
    tLocal2.n40 = 3;
    Object_141001A90_2* pLocal3 = (Object_141001A90_2*)(&tLocal2);
    Object_141001A90_3* pLocal4 = (Object_141001A90_3*)pLocal3;
    void* pLocal5 = &pLocal3->n40;
    for (; pLocal4 != pLocal5; pLocal4 = (Object_141001A90_3*)(&pLocal4->n10))
    {
        Object_141001A90_6* pLocal6 = (Object_141001A90_6*)pLocal4;
        Object_141001A90_4 tLocal7 = {};
        *(Object_141001A90_4*)pLocal6 = tLocal7;
        pLocal6->f0C = (float)nLocal1 / 255.0f;
    }
    Call_sub_00000001404B7920(pArg1, nArg2, nArg3, 0, &tLocal2, 1);
}
