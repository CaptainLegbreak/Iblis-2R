// The Debug build's source for this function (Iblis-2R-Debug 0x1418A2040) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <xmmintrin.h>
namespace dbg_141825260 {
#define BC_ASSERT(...) ((void)0)
struct Object_141825260;
struct Object_141825260_1;
struct Object_141825260_1
{
    char _unk0x00[0x40];
};
struct Object_141825260
{
    void* sub_0000000141825260(int index);
    Object_141825260_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_141825260::sub_0000000141825260(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_1418A4580 {
#define BC_ASSERT(...) ((void)0)
struct Object_1418A4580;
struct Object_1418A4580_1;
struct Object_1418A4580_1
{
    char _unk0x00[0x18];
};
struct Object_1418A4580
{
    void* sub_00000001418A4580(int index);
    Object_1418A4580_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_1418A4580::sub_00000001418A4580(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_1404ED230 {
static __forceinline void* sub_00000001404ED230(float* pArg1, float* pArg2, float* pArg3)
{
    float* pLocal1;
    if (*pArg2 > *pArg1)
        pLocal1 = pArg2;
    else
    {
        float* pLocal2 = *pArg1 > *pArg3 ? pArg3 : pArg1;
        pLocal1 = pLocal2;
    }
    float* pLocal3 = pLocal1;
    return pLocal3;
}

}
namespace dbg_140547790 {
static __forceinline void* sub_0000000140547790(float* pArg1, float* pArg2)
{
    float* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_141825080 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141825080;
struct Object_141825080_1;
struct Object_141825080
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_141825080_1
{
    void* _unk0x00[11];
};

static __forceinline void* sub_0000000141825080(Object_141825080* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_141825080_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14182F610 {
#define BC_ASSERT(...) ((void)0)
struct Object_141824F90;
struct Object_141824F90_1;
struct Object_141824F90_1
{
    char _unk0x00[0x1C0];
};
struct Object_141824F90
{
    void* sub_000000014182F610(int index);
    Object_141824F90_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_141824F90::sub_000000014182F610(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_14182F700 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_1418250F0;
struct Object_1418250F0_1;
struct Object_1418250F0
{
    void* p00;                          // 0x00
    char _unk0x08[0x4];
    int n0C;                            // 0x0C
};
struct Object_1418250F0_1
{
    void* _unk0x00[20];
};

static __forceinline void* sub_000000014182F700(Object_1418250F0* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_1418250F0_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14182FC60 {
static __forceinline int sub_000000014182FC60(char* pThis)
{
    return *(int*)(pThis + 12);
}

}
namespace dbg_1418488E0 {
#define BC_ASSERT(...) ((void)0)
struct Object_141825010;
struct Object_141825010_1;
struct Object_141825010_1
{
    char _unk0x00[0x30];
};
struct Object_141825010
{
    void* sub_00000001418488E0(int index);
    Object_141825010_1* p00;                // 0x00
    char _unk0x08[0x4];
    int m_capacity;                         // 0x0C
};

__forceinline void* Object_141825010::sub_00000001418488E0(int index)
{
    BC_ASSERT(index < m_capacity);
    return &this->p00[index];
}
#undef BC_ASSERT
}
namespace dbg_141848B20 {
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

static __forceinline void* sub_0000000141848B20(Object_1418253B0* pArg1, int nArg2)
{
    BC_ASSERT_TEXT(nArg2 < pArg1->n0C, "index < m_capacity");
    return (Object_1418253B0_1*)pArg1->p00 + nArg2;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14183F870 {
struct Object_14183F870;
struct Object_14183F870_1;
struct Object_14183F870_2;
struct Object_14183F870_3;
struct Object_14183F870
{
    char _unk0x00[0x10];
    float f10;                          // 0x10
};
struct Object_14183F870_1
{
    char _unk0x00[0x20];
    signed char n20;                  // 0x20
    char _unk0x21[0x3];
    int n24;                            // 0x24
};
struct Object_14183F870_2
{
    char _unk0x00[0x640];
    unsigned char n640;                 // 0x640
    char _unk0x641[0x17];
    unsigned char n658;                 // 0x658
};
struct Object_14183F870_3
{
    char _unk0x00[0x20];
    float f20;                          // 0x20
};

static __forceinline void* sub_00000001418488E0(void* a0, int a1) { return (void*)((dbg_1418488E0::Object_141825010*)a0)->sub_00000001418488E0(a1); }
static __forceinline void* sub_0000000141848B20(void* a0, int a1) { return (void*)dbg_141848B20::sub_0000000141848B20((dbg_141848B20::Object_1418253B0*)a0, a1); }

static __forceinline float sub_000000014183F870(Object_14183F870_1* pArg1, Object_14183F870_2* pArg2)
{
    switch (pArg1->n20)
    {
    case 0:
    {
        void* pLocal2 = &pArg2->n640;
        Object_14183F870* pLocal1 = (Object_14183F870*)sub_0000000141848B20(pLocal2, pArg1->n24);
        return pLocal1->f10;
    }
    case 1:
    {
        void* pLocal3 = &pArg2->n658;
        Object_14183F870_3* pLocal4 = (Object_14183F870_3*)sub_00000001418488E0(pLocal3, pArg1->n24);
        return pLocal4->f20;
        break;
    }
    default:
        return 0.032808397f;
    }
}

}
namespace dbg_1418B7750 {
struct Object_1418B7750;
struct Object_1418B7750
{
    char _unk0x00[0x10];
    __m128 n10;                         // 0x10
    __m128 n20;                         // 0x20
    int n30;                            // 0x30
    int n34;                            // 0x34
    void* p38;                          // 0x38
};

extern __m128 g_0000000141578550;   // 0x0000000141578550

static __forceinline void sub_00000001418B7750(Object_1418B7750* pArg1)
{
    const __m128 vZero = g_0000000141578550;
    pArg1->n10 = vZero;
    pArg1->n20 = vZero;
    pArg1->p38 = 0;
    pArg1->n30 = 0;
    pArg1->n34 = 0;
}

}
namespace dbg_14184BD40 {
struct Object_14184BD40;
struct Object_14184BD40
{
    char _unk0x00[0x4];
    int n04;                                // 0x04
};

static __forceinline void sub_000000014184BD40(Object_14184BD40* pArg1)
{
    pArg1->n04 = -1;
}

}
namespace dbg_1418BD420 {
struct Object_1418BD420;
struct Object_1418BD420
{
    char _unk0x00[0x6];
    unsigned char n06;                      // 0x06
};

static __forceinline void sub_00000001418BD420(Object_1418BD420* pArg1)
{
    pArg1->n06 = 0;
}

}
namespace dbg_1419344E0 {
struct Object_14184BD40;
struct Object_1418BD420;
struct Object_1419344E0;
struct Object_1419344E0
{
    char _unk0x00[0x4];
    unsigned char n04;                  // 0x04
    char _unk0x05[0xB];
    unsigned char n10;                  // 0x10
};

static __forceinline void sub_000000014184BD40(Object_14184BD40* a0) { dbg_14184BD40::sub_000000014184BD40((dbg_14184BD40::Object_14184BD40*)a0); }
static __forceinline void sub_00000001418BD420(Object_1418BD420* a0) { dbg_1418BD420::sub_00000001418BD420((dbg_1418BD420::Object_1418BD420*)a0); }

static __forceinline void sub_00000001419344E0(Object_1419344E0* pArg1, char nArg2, char nArg3)
{
    if (nArg2 == 2 && nArg3 == 2)
    {
        sub_00000001418BD420((Object_1418BD420*)(&pArg1->n10));
        return;
    }
    sub_000000014184BD40((Object_14184BD40*)(&pArg1->n04));
}

}
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_141825080;
struct Object_141833380;
struct Object_14183F870_1;
struct Object_14183F870_2;
struct Object_1418B7750;
struct Object_1419344E0;
struct Object_1418A2040;
struct Object_1418A2040_1;
struct Object_1418A2040_2;
struct Object_1418A2040_3;
struct Object_1418A2040_4;
struct Object_1418A2040_5;
struct Object_1418A2040_6;
struct Object_1418A2040_7;
struct Object_1418A2040_8;
struct Object_1418A2040_9;
struct Object_1418A2040_10;
struct Object_1418A2040_11;
struct Object_1418A2040_12;
struct Object_1418A2040_1
{
    int n00;                            // 0x00
    char _unk0x04[0x8];
};
struct Object_1418A2040
{
    int n00;                            // 0x00
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
    unsigned short n10;                 // 0x10
    char _unk0x12[0x2];
    Object_1418A2040_1 a14[2];
    char _unk0x2C[0x4];
    void* p30;                          // 0x30
    int n38;                            // 0x38
    int n3C;                            // 0x3C
    float f40;                          // 0x40
    float f44;                          // 0x44
    float f48;                          // 0x48
    int n4C;                            // 0x4C
    unsigned char n50;                  // 0x50
    unsigned char n51;                  // 0x51
    unsigned char n52;                  // 0x52
};
struct Object_1418A2040_2
{
    char _unk0x00[0x5F8];
    unsigned char n5F8;                 // 0x5F8
    char _unk0x5F9[0x2F];
    unsigned char n628;                 // 0x628
    char _unk0x629[0x8F];
    unsigned char n6B8;                 // 0x6B8
    char _unk0x6B9[0x17];
    unsigned char n6D0;                 // 0x6D0
    char _unk0x6D1[0x17];
    unsigned char n6E8;                 // 0x6E8
    char _unk0x6E9[0x117];
    unsigned char n800;                 // 0x800
};
struct Object_1418A2040_3
{
    char _unk0x00[0x20];
    signed char n20;                  // 0x20
    char _unk0x21[0xF];
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    char _unk0x3C[0x10];
    float f4C;                          // 0x4C
    float f50;                          // 0x50
    float f54;                          // 0x54
    char _unk0x58[0x40];
    unsigned char n98;                  // 0x98
    unsigned char n99;                  // 0x99
};
struct Object_1418A2040_4
{
    char _unk0x00[0x20];
    signed char n20;                  // 0x20
    char _unk0x21[0xF];
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    char _unk0x3C[0x10];
    float f4C;                          // 0x4C
    float f50;                          // 0x50
    float f54;                          // 0x54
    char _unk0x58[0x40];
    unsigned char n98;                  // 0x98
    unsigned char n99;                  // 0x99
};
struct Object_1418A2040_5
{
    float f00;                          // 0x00
};
struct Object_1418A2040_6
{
    float f00;                          // 0x00
};
struct Object_1418A2040_7
{
    char _unk0x00[0x194];
    int n194;                           // 0x194
    char _unk0x198[0x14];
    char n1AC;                          // 0x1AC
    char _unk0x1AD[0x1];
    unsigned char n1AE;                 // 0x1AE
    unsigned char n1AF;                 // 0x1AF
};
struct Object_1418A2040_8
{
    char _unk0x00[0x194];
    int n194;                           // 0x194
    char _unk0x198[0x14];
    char n1AC;                          // 0x1AC
    char _unk0x1AD[0x1];
    unsigned char n1AE;                 // 0x1AE
    unsigned char n1AF;                 // 0x1AF
};
struct Object_1418A2040_9
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
};
struct Object_1418A2040_11
{
    int n00;                            // 0x00
    char _unk0x04[0x8];
};
struct Object_1418A2040_10
{
    char _unk0x00[0x18];
    Object_1418A2040_11 a18[1];
};
struct Object_1418A2040_12
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
};

struct Object_1418A4F40
{
    int sub_00000001418A4F40();   // 0x0000000140715470
    void* _unk0x00[1];
};
struct Object_141825260
{
    __forceinline void* sub_0000000141825260(int a0) { return (void*)((dbg_141825260::Object_141825260*)this)->sub_0000000141825260(a0); }
    void* _unk0x00[1];
};
struct Object_1418A4C70
{
    int sub_00000001418A4C70();   // 0x0000000140715300
    void* _unk0x00[1];
};
struct Object_1418A4580
{
    __forceinline void* sub_00000001418A4580(int a0) { return (void*)((dbg_1418A4580::Object_1418A4580*)this)->sub_00000001418A4580(a0); }
    void* _unk0x00[1];
};
static __forceinline void* sub_00000001404ED230(float* a0, float* a1, float* a2) { return (void*)dbg_1404ED230::sub_00000001404ED230((float*)a0, (float*)a1, (float*)a2); }
static __forceinline void* sub_0000000140547790(float* a0, float* a1) { return (void*)dbg_140547790::sub_0000000140547790((float*)a0, (float*)a1); }
static __forceinline void* sub_0000000141825080(Object_141825080* a0, int a1) { return (void*)dbg_141825080::sub_0000000141825080((dbg_141825080::Object_141825080*)a0, a1); }
static __forceinline void* sub_000000014182F610(void* a0, int a1) { return (void*)((dbg_14182F610::Object_141824F90*)a0)->sub_000000014182F610(a1); }
static __forceinline void* sub_000000014182F700(void* a0, int a1) { return (void*)dbg_14182F700::sub_000000014182F700((dbg_14182F700::Object_1418250F0*)a0, a1); }
static __forceinline int sub_000000014182FC60(void* a0) { return dbg_14182FC60::sub_000000014182FC60((char*)a0); }
int sub_00000001406F2F60(Object_141833380*, int*);   // 0x00000001406F2F60
// iblis: differs the debug build's source gives it this prototype
static __forceinline float sub_000000014183F870(Object_14183F870_1* a0, Object_14183F870_2* a1) { return dbg_14183F870::sub_000000014183F870((dbg_14183F870::Object_14183F870_1*)a0, (dbg_14183F870::Object_14183F870_2*)a1); }
static __forceinline void sub_00000001418B7750(Object_1418B7750* a0) { dbg_1418B7750::sub_00000001418B7750((dbg_1418B7750::Object_1418B7750*)a0); }
static __forceinline void sub_00000001419344E0(Object_1419344E0* a0, char a1, char a2) { dbg_1419344E0::sub_00000001419344E0((dbg_1419344E0::Object_1419344E0*)a0, a1, a2); }
extern "C" float sqrtf(float);

// 0x0000000140714D40
bool sub_0000000140714D40(Object_1418A2040* pArg1, Object_1418A2040_2* pArg2, int nArg3, int nArg4)
{
    pArg1->a14[0].n00 = nArg3;
    pArg1->a14[1].n00 = nArg4;
    void* pLocal1 = &pArg2->n628;
    Object_1418A2040_3* pLocal2 = (Object_1418A2040_3*)sub_000000014182F700(pLocal1, pArg1->a14[0].n00);
    void* pLocal3 = &pArg2->n628;
    Object_1418A2040_4* pLocal4 = (Object_1418A2040_4*)sub_000000014182F700(pLocal3, pArg1->a14[1].n00);
    char nLocal5 = (char)pLocal2->n20;
    char nLocal6 = (char)pLocal4->n20;
    BC_ASSERT_TEXT(nLocal5 >= nLocal6, "typeA >= typeB");
    pArg1->n51 = 1;
    pArg1->n52 = 0;
    if (pLocal2->n99 || pLocal4->n99)
    {
        pArg1->n51 = 0;
    }
    pArg1->p30 = 0;
    pArg1->n38 = 0;
    pArg1->f40 = sqrtf(pLocal2->f4C * pLocal4->f4C);
    float fLocal7 = 1.0f;
    float fLocal8 = 0.0f;
    float fLocal9 = pLocal2->f50 + pLocal4->f50;
    pArg1->f44 = ((Object_1418A2040_5*)sub_00000001404ED230(&fLocal9, &fLocal8, &fLocal7))->f00;
    float fLocal10 = sqrtf(pLocal2->f54 * pLocal4->f54);
    float fLocal11 = sub_000000014183F870((Object_14183F870_1*)pLocal4, (Object_14183F870_2*)pArg2);
    float fLocal12 = sub_000000014183F870((Object_14183F870_1*)pLocal2, (Object_14183F870_2*)pArg2);
    float fLocal13 = ((Object_1418A2040_6*)sub_0000000140547790(&fLocal12, &fLocal11))->f00;
    pArg1->f48 = fLocal10 * fLocal13;
    char nLocal14 = (char)pLocal2->n98;
    char nLocal15 = (char)pLocal4->n98;
    pArg1->n4C = -1;
    if (nLocal14 == 2 || nLocal15 == 2)
    {
        pArg1->n51 = 0;
    }
    else
    {
        void* pLocal16 = &pArg2->n5F8;
        Object_1418A2040_7* pLocal17 = (Object_1418A2040_7*)sub_000000014182F610(pLocal16, pLocal2->n38);
        void* pLocal18 = &pArg2->n5F8;
        Object_1418A2040_8* pLocal19 = (Object_1418A2040_8*)sub_000000014182F610(pLocal18, pLocal4->n38);
        unsigned char nLocal20 = 0;
        if (pLocal17->n1AE)
        {
            BC_ASSERT_TEXT(pLocal17->n194 != -1, "bodyA->m_awakeIndex != dm_nullIndex");
            BC_ASSERT_TEXT(pLocal17->n1AF == 1, "bodyA->m_isEnabled == true");
            BC_ASSERT_TEXT(pLocal17->n1AC != 2, "bodyA->m_bodyType != dm_staticBody");
            nLocal20 = 1;
        }
        if (pLocal19->n1AE)
        {
            BC_ASSERT_TEXT(pLocal19->n194 != -1, "bodyB->m_awakeIndex != dm_nullIndex");
            BC_ASSERT_TEXT(pLocal19->n1AF == 1, "bodyB->m_isEnabled == true");
            BC_ASSERT_TEXT(pLocal19->n1AC != 2, "bodyB->m_bodyType != dm_staticBody");
            nLocal20 = 1;
        }
        if (nLocal20)
        {
            pArg1->n4C = sub_000000014182FC60(&pArg2->n800);
            void* pLocal21 = &pArg2->n800;
            sub_00000001406F2F60((Object_141833380*)pLocal21, &pArg1->n0C);
        }
    }
    pArg1->n08 = 0;
    pArg1->n00 = -1;
    pArg1->n04 = -1;
    if (nLocal5 == 3 || nLocal5 == 4)
    {
        pArg1->n50 = 1;
        pArg1->n3C = ((Object_1418A4F40*)(&pArg2->n6E8))->sub_00000001418A4F40();
        if (pArg1->n3C == -1)
        {
            return false;
        }
        void* pLocal22 = &pArg2->n6E8;
        sub_00000001418B7750((Object_1418B7750*)((Object_141825260*)pLocal22)->sub_0000000141825260(pArg1->n3C));
    }
    else
    {
        pArg1->n50 = 0;
        pArg1->n3C = ((Object_1418A4C70*)(&pArg2->n6D0))->sub_00000001418A4C70();
        if (pArg1->n3C == -1)
        {
            return false;
        }
        void* pLocal23 = &pArg2->n6D0;
        void* pLocal24 = ((Object_1418A4580*)pLocal23)->sub_00000001418A4580(pArg1->n3C);
        sub_00000001419344E0((Object_1419344E0*)pLocal24, nLocal5, nLocal6);
    }
    Object_1418A2040_9* pLocal25 = (Object_1418A2040_9*)(&pArg1->a14[0]);
    Object_1418A2040_12* pLocal26 = (Object_1418A2040_12*)(&pArg1->a14[1]);
    int nLocal27 = pArg1->n0C << 1;
    pLocal25->n04 = -1;
    pLocal25->n08 = pLocal2->n30;
    pLocal2->n30 = nLocal27;
    int nLocal28 = pLocal25->n08;
    if (nLocal28 != -1)
    {
        void* pLocal29 = &pArg2->n6B8;
        ((Object_1418A2040_10*)sub_0000000141825080((Object_141825080*)pLocal29, nLocal28 >> 1))->a18[nLocal28 & 1].n00 = nLocal27;
    }
    ++pLocal2->n34;
    int nLocal30 = pArg1->n0C * 2 + 1;
    pLocal26->n04 = -1;
    pLocal26->n08 = pLocal4->n30;
    pLocal4->n30 = nLocal30;
    int nLocal31 = pLocal26->n08;
    if (nLocal31 != -1)
    {
        void* pLocal32 = &pArg2->n6B8;
        ((Object_1418A2040_10*)sub_0000000141825080((Object_141825080*)pLocal32, nLocal31 >> 1))->a18[nLocal31 & 1].n00 = nLocal30;
    }
    ++pLocal4->n34;
    ++pArg1->n10;
    return true;
}
