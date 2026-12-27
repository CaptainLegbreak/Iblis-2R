// The Debug build's source for this function (Iblis-2R-Debug 0x140E4ADD0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "D2Assert.h"
namespace dbg_1404AA3B0 {
static __forceinline void* sub_00000001404AA3B0(int* pArg1, int* pArg2)
{
    int* pLocal1 = *pArg1 > *pArg2 ? pArg1 : pArg2;
    return pLocal1;
}

}
namespace dbg_14057F560 {
struct Object_1404AAC00;
struct Object_1404AAC00
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_000000014057F560(Object_1404AAC00* pArg1)
{
    pArg1->n08 = 0;
    return pArg1;
}

}
namespace dbg_14057F580 {
struct Object_14057F580;
struct Object_14057F580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0xB];
    unsigned char n0C;                      // 0x0C
    unsigned char n0D;                      // 0x0D
    short n0E;                              // 0x0E
};

static __forceinline void* sub_000000014057F560(void* a0) { return (void*)dbg_14057F560::sub_000000014057F560((dbg_14057F560::Object_1404AAC00*)a0); }

static __forceinline void* sub_000000014057F580(Object_14057F580* pArg1)
{
    sub_000000014057F560(&pArg1->n00);
    pArg1->n0C = 0;
    pArg1->n0D = 0;
    pArg1->n0E = 0;
    return pArg1;
}

}
namespace dbg_14057F5D0 {
struct Object_14057F5D0;
struct Object_14057F5D0
{
    char _unk0x00[0x78];
    int n78;                                // 0x78
    char _unk0x7C[0x8];
    unsigned char n84;                      // 0x84
};

static __forceinline void* sub_000000014057F580(void* a0) { return (void*)dbg_14057F580::sub_000000014057F580((dbg_14057F580::Object_14057F580*)a0); }

static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* pArg1)
{
    pArg1->n78 = 0;
    sub_000000014057F580(&pArg1->n84);
    return pArg1;
}

}
namespace dbg_1409F5D10 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;

struct UNIT
{
    unsigned char pad0[0x100];
    D2SkillListStrc* pSkills;
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->pSkills;
}
#undef BC_ASSERT
}
namespace dbg_1409DDB30 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;
struct Object_1409DDB30;
struct UNIT;
struct Object_1409DDB30
{
    short* p00;                             // 0x00
    Object_1409DDB30* p08;                  // 0x08
    char _unk0x10[0x30];
    int n40;                                // 0x40
    char _unk0x44[0x8];
    unsigned int n4C;                                // 0x4C
    char _unk0x50[0x4];
    int n54;                                // 0x54
};
struct D2SkillListStrc
{
    Object_1409DDB30* p00;                  // 0x00
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* a0) { return (D2SkillListStrc*)dbg_1409F5D10::UNITS_GetSkillList((dbg_1409F5D10::UNIT*)a0); }

static __forceinline void* sub_00000001409DDB30(UNIT* pArg1, int nArg2, unsigned char nArg3)
{
    D2SkillListStrc* ptInfo = UNITS_GetSkillList(pArg1);

    if (!ptInfo)
        return nullptr;
    Object_1409DDB30* pLocal1 = ptInfo->p00;
    if (!pLocal1)
        return nullptr;
    Object_1409DDB30* pLocal2 = nullptr;
    while (pLocal1)
    {
        if (*pLocal1->p00 == nArg2 && (nArg3 || pLocal1->n54 == 0))
        {
            if (!pLocal2)
                pLocal2 = pLocal1;
            else if (pLocal1->n4C == -1)
                pLocal2 = pLocal1;
            else if (pLocal2->n4C != -1 && pLocal1->n40 > pLocal2->n40)
                pLocal2 = pLocal1;
        }
        pLocal1 = pLocal1->p08;
    }
    return pLocal2;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A80 {
static __forceinline void* sub_00000001409DDB30(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409DDB30::sub_00000001409DDB30((dbg_1409DDB30::UNIT*)a0, a1, (unsigned char)a2); }

static __forceinline void* sub_00000001409D4A80(void* pArg1, int nArg2, unsigned char nArg3)
{
    return sub_00000001409DDB30(pArg1, nArg2, nArg3);
}

}
struct D2GameStrc;
struct MissileParams;
struct Object_14057F5D0;
struct Object_140E4ADD0;
struct UNIT;
struct Object_140E4ADD0
{
    char _unk0x00[0x24];
    int n24;                                // 0x24
};
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    UNIT* p08;                              // 0x08
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    char _unk0x24[0x8];
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char _unk0x34[0x8];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x14];
    int n58;                                // 0x58
    char _unk0x5C[0x44];
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

static __forceinline void* bcMax(void* a0, void* a1) { return (void*)dbg_1404AA3B0::sub_00000001404AA3B0((int*)a0, (int*)a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
static __forceinline void* sub_00000001409D4A80(void* a0, int a1, unsigned char a2) { return (void*)dbg_1409D4A80::sub_00000001409D4A80((void*)a0, a1, (unsigned char)a2); }
struct D2UnitStrc;
int SKILLS_GetToHitFactor(D2UnitStrc*, int, int);   // 0x000000014024BD10
static __forceinline int Call_SKILLS_GetToHitFactor(UNIT* a0, int a1, int a2) { return (int)SKILLS_GetToHitFactor((D2UnitStrc*)a0, a1, a2); }
struct D2GameStrc;
struct D2UnitStrc;
int sub_0000000140368A20(D2GameStrc*, D2UnitStrc*, int*, int*);   // 0x0000000140368A20
static __forceinline int Call_sub_0000000140368A20(D2GameStrc* a0, UNIT* a1, int* a2, int* a3) { return (int)sub_0000000140368A20((D2GameStrc*)a0, (D2UnitStrc*)a1, (int*)a2, (int*)a3); }
struct D2UnitStrc;
struct D2GameStrc;
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*);   // 0x00000001403AEEA0
static __forceinline UNIT* Call_Create(D2GameStrc* a0, MissileParams* a1) { return (UNIT*)Create((D2GameStrc*)a0, (D2MissileStrc*)a1); }
struct D2UnitStrc;
int sub_00000001403FDFD0(D2UnitStrc*, int);   // 0x00000001403FDFD0
static __forceinline int Call_sub_00000001403FDFD0(UNIT* a0, int a1) { return (int)sub_00000001403FDFD0((D2UnitStrc*)a0, a1); }
struct D2GameStrc;
struct D2UnitStrc;
int sub_00000001403FE140(D2GameStrc*, D2UnitStrc*, int, int);   // 0x00000001403FE140
static __forceinline int Call_sub_00000001403FE140(D2GameStrc* a0, UNIT* a1, int a2, int a3) { return (int)sub_00000001403FE140((D2GameStrc*)a0, (D2UnitStrc*)a1, a2, a3); }

// 0x0000000140402930
int sub_0000000140402930(D2GameStrc* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    Object_140E4ADD0* pLocal1 = (Object_140E4ADD0*)sub_00000001409D4A80(pArg2, nArg3, 0);
    if (!pLocal1)
        return 0;
    Object_140E4ADD0* pLocal2 = pLocal1;
    int nLocal3 = Call_sub_00000001403FDFD0(pArg2, nArg3);
    if (nLocal3 < 0)
        return 0;
    int nLocal4 = Call_sub_00000001403FE140(pArg1, pArg2, nArg3, nArg4) - 1;
    if (nLocal4 <= 0)
        return 0;
    int nLocal5;
    int nLocal6;
    if (!Call_sub_0000000140368A20(pArg1, pArg2, &nLocal6, &nLocal5))
        return 0;
    int nLocal7 = pLocal2->n24;
    int nLocal8 = 0;
    if (nLocal7 < pArg1->dwGameFrame)
    {
        Object_14057F5D0 tLocal9;
        sub_000000014057F5D0(&tLocal9);
        memset(&tLocal9, 0, 152);
        tLocal9.n00 = 32;
        tLocal9.n20 = nLocal3;
        tLocal9.p08 = pArg2;
        tLocal9.p10 = pArg2;
        tLocal9.n3C = nArg3;
        tLocal9.n40 = nArg4;
        tLocal9.n2C = nLocal6;
        tLocal9.n30 = nLocal5;
        int nLocal10 = Call_SKILLS_GetToHitFactor(pArg2, nArg3, nArg4);
        if (nLocal10 != 0)
        {
            tLocal9.n00 |= 0x1000;
            tLocal9.n58 = nLocal10;
        }
        Call_Create(pArg1, (MissileParams*)(&tLocal9));
        nLocal8 = 1;
        if (pLocal2->n24 == 0)
            pLocal2->n24 = pArg1->dwGameFrame + nLocal4;
        else
        {
            int nLocal11 = pArg1->dwGameFrame + 1;
            int nLocal12 = pLocal2->n24 + nLocal4;
            pLocal2->n24 = *(int*)bcMax(&nLocal12, &nLocal11);
        }
    }
    return nLocal8;
}
