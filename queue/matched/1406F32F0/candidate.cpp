// The Debug build's source for this function (Iblis-2R-Debug 0x141838300) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "intrin.h"
#include <xmmintrin.h>
namespace dbg_141825010 {
#define BC_ASSERT(...) ((void)0)
struct Object_141825010;
struct Object_141825010_1;
struct Object_141825010_1
{
    char _unk0x00[0x30];
};
struct Object_141825010
{
    void* sub_0000000141825010(int index);
    Object_141825010_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_141825010::sub_0000000141825010(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_140547790 {
static __forceinline void* sub_0000000140547790(float* pArg1, float* pArg2)
{
    float* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_1406EA8B0 {
struct Object_1406EA8B0;
struct Object_1406EA8B0
{
    __m128 n00;                         // 0x00
};

static __forceinline float bcGetX(Object_1406EA8B0* pArg1)
{
    float fLocal1;
    _mm_store_ss(&fLocal1, pArg1->n00);
    return fLocal1;
}

}
namespace dbg_141110BB0 {
struct Object_141110BB0;
struct Object_141110BB0_1;
struct Object_141110BB0
{
    __m128 n00;                         // 0x00
};
struct Object_141110BB0_1
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_0000000141110BB0(Object_141110BB0* pArg1, Object_141110BB0_1* pArg2)
{
    return _mm_sub_ps(pArg1->n00, pArg2->n00);
}

}
namespace dbg_1413D5490 {
struct Object_1413D5490;
struct Object_1413D5490
{
    __m128 n00;                         // 0x00
};

static __forceinline __m128 sub_00000001413D5490(Object_1413D5490* pArg1)
{
    __m128 nLocal1 = _mm_mul_ps(pArg1->n00, pArg1->n00);
    __m128 nLocal2 = _mm_shuffle_ps(nLocal1, nLocal1, 153);
    nLocal1 = _mm_add_ss(nLocal1, nLocal2);
    nLocal2 = _mm_shuffle_ps(nLocal2, nLocal2, 85);
    nLocal1 = _mm_add_ss(nLocal1, nLocal2);
    nLocal1 = _mm_sqrt_ss(nLocal1);
    return _mm_shuffle_ps(nLocal1, nLocal1, 0);
}

}
namespace dbg_141825170 {
#define BC_ASSERT(...) ((void)0)
struct Object_141825010;
struct Object_141825010_1;
struct Object_141825010_1
{
    char _unk0x00[0x30];
};
struct Object_141825010
{
    void* sub_0000000141825170(int index);
    Object_141825010_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_141825010::sub_0000000141825170(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_141825340 {
#define BC_ASSERT(...) ((void)0)
struct Object_1418252D0;
struct Object_1418252D0_1;
struct Object_1418252D0_1
{
    char _unk0x00[0x50];
};
struct Object_1418252D0
{
    void* sub_0000000141825340(int index);
    Object_1418252D0_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_1418252D0::sub_0000000141825340(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_1418253B0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418253B0;
struct Object_1418253B0_1;
struct Object_1418253B0
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_1418253B0_1
{
    void* _unk0x00[4];
};

static __forceinline void* sub_00000001418253B0(Object_1418253B0* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_1418253B0_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_141825420 {
#define BC_ASSERT(...) ((void)0)
struct Object_1418252D0;
struct Object_1418252D0_1;
struct Object_1418252D0_1
{
    char _unk0x00[0x50];
};
struct Object_1418252D0
{
    void* sub_0000000141825420(int index);
    Object_1418252D0_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_1418252D0::sub_0000000141825420(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14184C450 {
struct Object_14184C450;
struct Object_14184C450_1;
struct Object_14184C450
{
    char _unk0x00[0x20];
    void* p20;                          // 0x20
};
struct Object_14184C450_1
{
    char _unk0x00[0x1C];
    unsigned short n1C;                 // 0x1C
    char _unk0x1E[0x2];
};

static __forceinline int sub_000000014184C450(Object_14184C450* pArg1)
{
    int nLocal1;
    if (pArg1->p20)
    {
        nLocal1 = ((Object_14184C450_1*)pArg1->p20)[0].n1C;
    }
    else
    {
        nLocal1 = 0;
    }
    return *(unsigned short*)((char*)&nLocal1 + 0);
}

}
namespace dbg_141123A60 {
static __forceinline __m128 sub_0000000141123A60(float fArg1)
{
    return _mm_set1_ps(fArg1);
}

}
namespace dbg_141877DF0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141877DF0;
struct Object_141877DF0_1;
struct Object_141877DF0
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
    void* p20;                          // 0x20
    void* p28;                          // 0x28
    void* p30;                          // 0x30
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    int n40;                            // 0x40
    int n44;                            // 0x44
    float f48;                          // 0x48
};
struct Object_141877DF0_1
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    void* p10;                          // 0x10
    int n18;                            // 0x18
    int n1C;                            // 0x1C
    int n20;                            // 0x20
    int n24;                            // 0x24
    float f28;                          // 0x28
};

static __forceinline float bcGetX(void* a0) { return dbg_1406EA8B0::bcGetX((dbg_1406EA8B0::Object_1406EA8B0*)a0); }
static __forceinline __m128 sub_0000000141123A60(float a0) { auto r_ = dbg_141123A60::sub_0000000141123A60(a0); return *(__m128*)&r_; }

static __forceinline void sub_0000000141877DF0(Object_141877DF0* pArg1, Object_141877DF0_1* pArg2, float fArg3)
{
    BC_ASSERT_TEXT(fArg3 >= 0.00999999978f, "scale >= dm_minScale");
    pArg1->n00 = sub_0000000141123A60(fArg3);
    pArg1->n10 = sub_0000000141123A60(1.0f / fArg3);
    pArg1->p28 = pArg2->p08;
    pArg1->p30 = pArg2->p10;
    BC_ASSERT_TEXT(!((long long)pArg2->p00 & 15), "(uintptr_t(data->m_nodes) & 0xF) == 0");
    pArg1->p20 = pArg2->p00;
    pArg1->n3C = pArg2->n1C;
    pArg1->n40 = pArg2->n20;
    pArg1->n38 = pArg2->n18;
    pArg1->n44 = pArg2->n24;
    __m128 nLocal1 = pArg1->n00;
    pArg1->f48 = bcGetX(&nLocal1) * pArg2->f28;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1418C4110 {
struct Object_1418C4110;
struct Object_1418C4110_1;
struct Object_1418C4110
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    float f08;                          // 0x08
    int n0C;                            // 0x0C
    unsigned short n10;                 // 0x10
    char _unk0x12[0x6];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
};
struct Object_1418C4110_1
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    float f08;                          // 0x08
    char _unk0x0C[0x4];
    void* p10;                          // 0x10
};

static __forceinline void sub_00000001418C4110(Object_1418C4110* pArg1, Object_1418C4110_1* pArg2, unsigned short nArg3)
{
    pArg1->f08 = pArg2->f08;
    pArg1->n00 = pArg2->n00;
    pArg1->n04 = pArg2->n04;
    pArg1->p18 = pArg2->p10;
    pArg1->n10 = nArg3;
    pArg1->n0C = (pArg1->n00 * 2 - 2) * (pArg1->n04 - 1);
    pArg1->p20 = 0;
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418253B0;
struct Object_14184C450;
struct Object_141877DF0;
struct Object_141877DF0_1;
struct Object_1418C4110;
struct Object_1418C4110_1;
struct Object_1418E9740;
struct Object_1418E9740_1;
struct Object_1418EE550;
struct Object_1418EE680;
struct Object_141838300;
struct Object_141838300_1;
struct Object_141838300_2;
struct Object_141838300_3;
struct Object_141838300_4;
struct Object_141838300_5;
struct Object_141838300_6;
struct Object_141838300_7;
struct Object_141838300_8;
struct Object_141838300_9;
struct Object_141838300_10;
struct Object_141838300_11;
struct Object_141838300_12;
struct Object_141838300
{
    char _unk0x00[0x20];
    unsigned char n20;                  // 0x20
    char _unk0x21[0x3];
    int n24;                            // 0x24
    void* p28;                          // 0x28
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    float f40;                          // 0x40
    float f44;                          // 0x44
    float f48;                          // 0x48
    float f4C;                          // 0x4C
    float f50;                          // 0x50
    float f54;                          // 0x54
    float f58;                          // 0x58
    float f5C;                          // 0x5C
    float f60;                          // 0x60
    float f64;                          // 0x64
    float f68;                          // 0x68
    float f6C;                          // 0x6C
    float f70;                          // 0x70
    float f74;                          // 0x74
    float f78;                          // 0x78
    float f7C;                          // 0x7C
    unsigned char n80;                  // 0x80
    char _unk0x81[0x1];
    unsigned short n82;                 // 0x82
    char _unk0x84[0x8];
    int n8C;                            // 0x8C
    unsigned short n90;                 // 0x90
    unsigned short n92;                 // 0x92
    unsigned short n94;                 // 0x94
    unsigned short n96;                 // 0x96
    char _unk0x98[0x1];
    unsigned char n99;                  // 0x99
    unsigned char n9A;                  // 0x9A
    unsigned char n9B;                  // 0x9B
};
struct Object_141838300_1
{
    void* p00;                          // 0x00
    float f08;                          // 0x08
    float f0C;                          // 0x0C
    float f10;                          // 0x10
    float f14;                          // 0x14
    float f18;                          // 0x18
    float f1C;                          // 0x1C
    float f20;                          // 0x20
    float f24;                          // 0x24
    float f28;                          // 0x28
    float f2C;                          // 0x2C
    float f30;                          // 0x30
    float f34;                          // 0x34
    unsigned char n38;                  // 0x38
    char _unk0x39[0x3];
    unsigned char n3C;                  // 0x3C
    char _unk0x3D[0x3];
    unsigned char n40;                  // 0x40
    char _unk0x41[0x5];
    unsigned short n46;                 // 0x46
    unsigned short n48;                 // 0x48
    unsigned short n4A;                 // 0x4A
    unsigned char n4C;                  // 0x4C
    unsigned char n4D;                  // 0x4D
    unsigned char n4E;                  // 0x4E
    signed char n4F;                  // 0x4F
};
struct Object_141838300_2
{
    void* _unk0x00[1];
};
struct Object_141838300_3
{
    float f00;                          // 0x00
};
struct Object_141838300_4
{
    char _unk0x00[0x6];
};
struct Object_141838300_5
{
    unsigned char n00; char _unk0x01[7];
    char _unk0x08[0x638];
    unsigned char n640;                 // 0x640
    char _unk0x641[0x17];
    unsigned char n658;                 // 0x658
    char _unk0x659[0x17];
    unsigned char n670;                 // 0x670
    char _unk0x671[0x17];
    unsigned char n688;                 // 0x688
    char _unk0x689[0x17];
    unsigned char n6A0;                 // 0x6A0
};
struct Object_141838300_6
{
    __m128 n00;                         // 0x00
    float f10;                          // 0x10
};
struct Object_141838300_7
{
    char _unk0x00[0x50];
    __m128 n50;                         // 0x50
    float f60;                          // 0x60
};
struct Object_141838300_8
{
    char _unk0x00[0x50];
    __m128 n50;                         // 0x50
    __m128 n60;                         // 0x60
    float f70;                          // 0x70
};
struct Object_141838300_9
{
    __m128 n00;                         // 0x00
    __m128 n10;                         // 0x10
    float f20;                          // 0x20
};
struct Object_141838300_10
{
    char _unk0x00[0x50];
    void* p50;                          // 0x50
    char _unk0x58[0x8];
    unsigned char n60;                  // 0x60
    char _unk0x61[0x1F];
    float f80;                          // 0x80
};
struct Object_141838300_11
{
    char _unk0x00[0x50];
    float f50;                          // 0x50
    char _unk0x54[0x4];
    void* p58;                          // 0x58
};
struct Object_141838300_12
{
    char _unk0x00[0x48];
    unsigned short n48;                 // 0x48
    char _unk0x4A[0x6];
    void* p50;                          // 0x50
};

struct Object_14184B560
{
    int sub_000000014184B560();   // 0x00000001406F66E0
    void* _unk0x00[1];
};
struct Object_14184ACC0
{
    int sub_000000014184ACC0();   // 0x00000001406F6840
    void* _unk0x00[1];
};
struct Object_141825010
{
    __forceinline void* sub_0000000141825010(int a0) { return (void*)((dbg_141825010::Object_141825010*)this)->sub_0000000141825010(a0); }
    void* _unk0x00[1];
};
struct Object_14184B280
{
    int sub_000000014184B280();   // 0x00000001406F69B0
    void* _unk0x00[1];
};
struct Object_14184AFA0
{
    int sub_000000014184AFA0();   // 0x00000001406F6B20
    void* _unk0x00[1];
};
static __forceinline void* sub_0000000140547790(float* a0, float* a1) { return (void*)dbg_140547790::sub_0000000140547790((float*)a0, (float*)a1); }
static __forceinline float bcGetX(__m128 a0) { return dbg_1406EA8B0::bcGetX((dbg_1406EA8B0::Object_1406EA8B0*)&a0); }
static __forceinline __m128 sub_0000000141110BB0(__m128 a0, __m128 a1) { auto r_ = dbg_141110BB0::sub_0000000141110BB0((dbg_141110BB0::Object_141110BB0*)&a0, (dbg_141110BB0::Object_141110BB0_1*)&a1); return *(__m128*)&r_; }
static __forceinline __m128 sub_00000001413D5490(__m128 a0) { auto r_ = dbg_1413D5490::sub_00000001413D5490((dbg_1413D5490::Object_1413D5490*)&a0); return *(__m128*)&r_; }

static __forceinline void* sub_0000000141825170(void* a0, int a1) { return (void*)((dbg_141825170::Object_141825010*)a0)->sub_0000000141825170(a1); }
static __forceinline void* sub_0000000141825340(void* a0, int a1) { return (void*)((dbg_141825340::Object_1418252D0*)a0)->sub_0000000141825340(a1); }
static __forceinline void* sub_00000001418253B0(Object_1418253B0* a0, int a1) { return (void*)dbg_1418253B0::sub_00000001418253B0((dbg_1418253B0::Object_1418253B0*)a0, a1); }
static __forceinline void* sub_0000000141825420(void* a0, int a1) { return (void*)((dbg_141825420::Object_1418252D0*)a0)->sub_0000000141825420(a1); }
struct IdPool_1406F69B0;
int sub_00000001406F69B0(IdPool_1406F69B0*);   // 0x00000001406F69B0
static __forceinline int Call_sub_00000001406F69B0(void* a0) { return (int)sub_00000001406F69B0((IdPool_1406F69B0*)a0); }
static __forceinline int sub_000000014184C450(Object_14184C450* a0) { return dbg_14184C450::sub_000000014184C450((dbg_14184C450::Object_14184C450*)a0); }
static __forceinline void sub_0000000141877DF0(Object_141877DF0* a0, Object_141877DF0_1* a1, float a2) { dbg_141877DF0::sub_0000000141877DF0((dbg_141877DF0::Object_141877DF0*)a0, (dbg_141877DF0::Object_141877DF0_1*)a1, a2); }
static __forceinline void sub_00000001418C4110(Object_1418C4110* a0, Object_1418C4110_1* a1, unsigned short a2) { dbg_1418C4110::sub_00000001418C4110((dbg_1418C4110::Object_1418C4110*)a0, (dbg_1418C4110::Object_1418C4110_1*)a1, (unsigned short)a2); }
struct dmPolytope;
struct dmPolytopeData;
struct dmTransform;
struct BlockAllocator_140723DD0;
void sub_000000014071B670(dmPolytope*, dmPolytopeData const*, dmTransform const*, float, BlockAllocator_140723DD0*);   // 0x000000014071B670
static __forceinline void Call_sub_000000014071B670(Object_1418E9740_1* a0, Object_1418E9740* a1, void* a2, float a3, void* a4) { sub_000000014071B670((dmPolytope*)a0, (dmPolytopeData const*)a1, (dmTransform const*)a2, a3, (BlockAllocator_140723DD0*)a4); }
float sub_000000014071C6A0(Object_1418EE550*);   // 0x000000014071C6A0
float sub_000000014071C830(Object_1418EE680*);   // 0x000000014071C830

// 0x00000001406F32F0
void sub_00000001406F32F0(Object_141838300* pArg1, Object_141838300_5* pArg2, Object_141838300_1* pArg3)
{
    *(Object_141838300_2*)&pArg1->p28 = *(Object_141838300_2*)&pArg3->p00;
    pArg1->f4C = pArg3->f08;
    pArg1->f50 = pArg3->f0C;
    pArg1->f54 = pArg3->f10;
    pArg1->f58 = pArg3->f14;
    pArg1->f5C = pArg3->f18;
    pArg1->f60 = pArg3->f1C;
    pArg1->f64 = pArg3->f20;
    pArg1->f68 = pArg3->f24;
    pArg1->f6C = pArg3->f28;
    pArg1->f40 = pArg3->f2C;
    pArg1->n92 = pArg3->n46;
    pArg1->n94 = pArg3->n48;
    pArg1->n96 = pArg3->n4A;
    pArg1->f70 = pArg3->f30;
    pArg1->f74 = pArg3->f34;
    float fLocal1 = 0.0f;
    pArg1->f78 = ((Object_141838300_3*)sub_0000000140547790((float*)(&pArg3->n38), &fLocal1))->f00;
    float fLocal2 = 0.0f;
    pArg1->f7C = ((Object_141838300_3*)sub_0000000140547790((float*)(&pArg3->n3C), &fLocal2))->f00;
    pArg1->n38 = -1;
    pArg1->n3C = -1;
    pArg1->n8C = -1;
    pArg1->n30 = -1;
    pArg1->n34 = 0;
    pArg1->f44 = 0.0f;
    pArg1->f48 = 0.0f;
    *(Object_141838300_4*)(&pArg1->n80) = *(Object_141838300_4*)(&pArg3->n40);
    pArg1->n99 = pArg3->n4C;
    pArg1->n9A = pArg3->n4D;
    pArg1->n9B = pArg3->n4E;
    pArg1->n20 = pArg3->n4F;
    switch ((signed char)pArg1->n20)
    {
    case 0:
    {
        Object_141838300_7* pLocal3 = (Object_141838300_7*)pArg3;
        pArg1->n24 = ((Object_14184B560*)(&pArg2->n640))->sub_000000014184B560();
        void* pLocal4 = &pArg2->n640;
        Object_141838300_6* pLocal5 = (Object_141838300_6*)sub_00000001418253B0((Object_1418253B0*)pLocal4, pArg1->n24);
        pLocal5->n00 = pLocal3->n50;
        pLocal5->f10 = pLocal3->f60;
        pArg1->f44 = pLocal3->f60;
        __m128 nLocal6 = sub_00000001413D5490(pLocal5->n00);
        pArg1->f48 = bcGetX(nLocal6);
        break;
    }
    case 1:
    {
        Object_141838300_8* pLocal7 = (Object_141838300_8*)pArg3;
        __m128 nLocal8 = sub_0000000141110BB0(pLocal7->n60, pLocal7->n50);
        BC_ASSERT_TEXT(bcIsZeroSafe3(nLocal8), "bcIsZeroSafe3(capsuleDef->m_p2 - capsuleDef->m_p1)");
        pArg1->n24 = ((Object_14184ACC0*)(&pArg2->n658))->sub_000000014184ACC0();
        void* pLocal9 = &pArg2->n658;
        Object_141838300_9* pLocal10 = (Object_141838300_9*)((Object_141825010*)pLocal9)->sub_0000000141825010(pArg1->n24);
        pLocal10->n00 = pLocal7->n50;
        pLocal10->n10 = pLocal7->n60;
        pLocal10->f20 = pLocal7->f70;
        __m128 nLocal11 = sub_00000001413D5490(pLocal10->n00);
        float fLocal12 = bcGetX(nLocal11);
        __m128 nLocal13 = sub_00000001413D5490(pLocal10->n10);
        float fLocal14 = bcGetX(nLocal13);
        pArg1->f44 = pLocal7->f70;
        pArg1->f48 = ((Object_141838300_3*)sub_0000000140547790(&fLocal12, &fLocal14))->f00;
        break;
    }
    case 2:
    {
        Object_141838300_10* pLocal15 = (Object_141838300_10*)pArg3;
        pArg1->n24 = ((Object_14184B280*)(&pArg2->n670))->sub_000000014184B280();
        void* pLocal16 = &pArg2->n670;
        void* pLocal17 = sub_0000000141825340(pLocal16, pArg1->n24);
        Call_sub_000000014071B670((Object_1418E9740_1*)pLocal17, (Object_1418E9740*)pLocal15->p50, &pLocal15->n60, pLocal15->f80, &pArg2->n00);
        pArg1->f44 = sub_000000014071C6A0((Object_1418EE550*)pLocal17);
        pArg1->f48 = sub_000000014071C830((Object_1418EE680*)pLocal17);
        break;
    }
    case 3:
    {
        Object_141838300_11* pLocal18 = (Object_141838300_11*)pArg3;
        pArg1->n24 = Call_sub_00000001406F69B0(&pArg2->n688);
        void* pLocal19 = &pArg2->n688;
        void* pLocal20 = sub_0000000141825420(pLocal19, pArg1->n24);
        sub_0000000141877DF0((Object_141877DF0*)pLocal20, (Object_141877DF0_1*)pLocal18->p58, pLocal18->f50);
        pArg1->n82 = (unsigned short)sub_000000014184C450((Object_14184C450*)pLocal20);
        pArg1->f44 = 0.032808397f;
        pArg1->f48 = 0.0f;
        break;
    }
    case 4:
    default:
    {
        Object_141838300_12* pLocal21 = (Object_141838300_12*)pArg3;
        pArg1->n24 = ((Object_14184AFA0*)(&pArg2->n6A0))->sub_000000014184AFA0();
        void* pLocal22 = &pArg2->n6A0;
        void* pLocal23 = sub_0000000141825170(pLocal22, pArg1->n24);
        sub_00000001418C4110((Object_1418C4110*)pLocal23, (Object_1418C4110_1*)pLocal21->p50, pLocal21->n48);
    }
    }
    ++pArg1->n90;
}
