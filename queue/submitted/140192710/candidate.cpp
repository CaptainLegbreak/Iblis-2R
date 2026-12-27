// The Debug build's source for this function (Iblis-2R-Debug 0x14072C430) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1403F2FF0 {
extern int g_000000014189D3E0;   // 0x000000014189D3E0
extern int g_0000000141DD23B8;   // 0x0000000141DD23B8

static __forceinline int sub_00000001403F2FF0()
{
    switch (g_0000000141DD23B8)
    {
    case 1:
        return -(g_000000014189D3E0 / 4);
    case 2:
        return g_000000014189D3E0 / 4;
    }
    return 0;
}

}
namespace dbg_1403F3050 {
extern int g_0000000141DD23C0;   // 0x0000000141DD23C0
static __forceinline int sub_00000001403F2FF0() { return dbg_1403F2FF0::sub_00000001403F2FF0(); }

static __forceinline int sub_00000001403F3050()
{
    return g_0000000141DD23C0 - sub_00000001403F2FF0();
}

}
namespace dbg_1403F3040 {
static __forceinline int sub_00000001403F3040()
{
    return 8;
}

}
namespace dbg_1403F3070 {
extern int g_0000000141DD23BC;   // 0x0000000141DD23BC
static __forceinline int sub_00000001403F3040() { return dbg_1403F3040::sub_00000001403F3040(); }

static __forceinline int sub_00000001403F3070()
{
    return g_0000000141DD23BC - sub_00000001403F3040();
}

}
namespace dbg_14041DF40 {
static __forceinline int sub_000000014041DF40(int nArg1)
{
    return nArg1 >= 0 ? nArg1 : -nArg1;
}

}
namespace dbg_1409D15D0 {
static __forceinline void sub_00000001409D15D0(int* pArg1, int* pArg2)
{
    int nLocal1 = *pArg1;
    int nLocal2 = *pArg2;
    *pArg1 = nLocal1 - nLocal2 >> 1;
    *pArg2 = nLocal2 + nLocal1 >> 2;
}

}
namespace dbg_1409F41F0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DynamicPathStrc;
enum { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_ROOMTILE };
struct UNIT
{
    int dwUnitType;
    unsigned char pad[0x34];
    D2DynamicPathStrc* pDynamicPath;
};
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_ROOMTILE);
    return pUnit->pDynamicPath;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409E7A80 {
struct D2DynamicPathStrc;
struct UNIT;
#pragma pack(push, 1)
struct D2DynamicPathStrc
{
    char _unk0x00[0x34];
    int n34;                                // 0x34
    char _unk0x38[0x5E];
    int n96;                                // 0x96
    int n9A;                                // 0x9A
};
#pragma pack(pop)

static __forceinline void sub_00000001409D15D0(void* a0, void* a1) { dbg_1409D15D0::sub_00000001409D15D0((int*)a0, (int*)a1); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
struct Unit;
int sub_000000014023C840(Unit*);   // 0x000000014023C840
static __forceinline int Call_sub_000000014023C840(void* a0) { return (int)sub_000000014023C840((Unit*)a0); }

static __forceinline void sub_00000001409E7A80(UNIT* pArg1, int* pArg2, int* pArg3)
{
    if (!pArg1 || !Call_sub_000000014023C840(pArg1))
    {
        *pArg2 = 0;
        *pArg3 = 0;
        return;
    }
    D2DynamicPathStrc* pLocal1 = sub_00000001409F41F0(pArg1);
    D2DynamicPathStrc* pLocal2 = pLocal1;
    if (pLocal2->n34 != 0)
    {
        *pArg2 = pLocal2->n96;
        *pArg3 = pLocal2->n9A;
        *pArg2 >>= 11;
        *pArg3 >>= 11;
        sub_00000001409D15D0(pArg2, pArg3);
        return;
    }
    *pArg2 = 0;
    *pArg3 = 0;
}

}
namespace dbg_1409F55C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x5C];
    int nSeqCurrentFramePrecise;   // +0x5C
};

static __forceinline int UNITS_GetCurrentSequenceFrame(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->nSeqCurrentFramePrecise >> 8;
}
#undef BC_ASSERT
}
namespace dbg_1409F5610 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409F5610;
struct Object_1409F5610
{
    char _unk0x00[0x5C];
    int n5C;                                // 0x5C
    int n60;                                // 0x60
};

static __forceinline void sub_00000001409F5610(Object_1409F5610* hUnit, int nArg2)
{
    D2_ASSERT(hUnit);
    hUnit->n5C = nArg2 << 8;
    hUnit->n60 = hUnit->n5C;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A20 {
struct D2SkillStrc;
struct D2SkillListStrc
{
    char _unk0x00[0x18];
    void* p18;                              // 0x18
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* pArg1)
{
    if (!pArg1)
        return nullptr;
    return (D2SkillStrc*)pArg1->p18;
}

}
namespace dbg_1409F64E0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1404A1AD0_1;
struct D2SkillStrc;
struct Object_1404F5690;
struct Object_1404F5690_1;
struct D2PlayerDataStrc;
struct ACT;
struct D2DynamicPathStrc;
struct UNIT;
struct D2StatListExStrc;
struct D2GameStrc;
struct D2SkillListStrc;
struct Object_140C1E780;
typedef void (*Fn_140E5E130)(void*, void*);

struct D2SkillStrc
{
    Object_1404A1AD0_1* pSkillsTxt;                  // +0x00
    D2SkillStrc* pNextSkill;                         // +0x08
    int n10;                                         // +0x10
    unsigned int dwFlags;                            // +0x14
    int n18;                                         // +0x18
    int n1C;                                         // +0x1C
    int n20;                                         // +0x20
    union
    {
        unsigned char n24;                           // +0x24
        int nParam1;                                 // +0x24
    };
    int n28;                                         // +0x28
    int n2C;                                         // +0x2C
    int n30;                                         // +0x30
    unsigned char quantity;                          // +0x34
    char _unk0x35[0x3];
    Fn_140E5E130 p38;                                // +0x38
    int n40;                                         // +0x40
    char _unk0x44[0x8];
    union
    {
        int n4C;                                     // +0x4C
        int nOwnerGUID;                              // +0x4C
    };
    int nCharges;                                    // +0x50
};

struct D2SkillListStrc
{
    D2SkillStrc* p00;                                // +0x00
    Object_1404F5690* p08;                           // +0x08
    Object_1404F5690_1* p10;                         // +0x10
    void* p18;                                       // +0x18
    void* p20;                                       // +0x20
};

struct UNIT
{
    int eType;                                       // +0x00
    union
    {
        int dwClassId;                               // +0x04
        short n04;                                   // +0x04
    };
    union
    {
        int dwUnitId;                                // +0x08
        int n08;                                     // +0x08
    };
    int dwAnimMode;                                  // +0x0C
    D2PlayerDataStrc* uTypeData;                     // +0x10
    unsigned char nAct;                              // +0x18
    char _unk0x19[0x7];
    ACT* pDrlgAct;                                   // +0x20
    unsigned char n28;                               // +0x28
    char _unk0x29[0xB];
    int dwGameVersion;                               // +0x34
    D2DynamicPathStrc* pDynamicPath;                 // +0x38
    void* hAnimSequence;                             // +0x40
    unsigned int n48;                                // +0x48
    int nSeqCurrentFramePrecise;                     // +0x4C
    int n50;                                         // +0x50
    unsigned int dwSeqSpeed;                         // +0x54
    int n58;                                         // +0x58
    char _unk0x5C[0x4];
    int n60;                                         // +0x60
    char _unk0x64[0x4];
    short wAnimSpeed;                                // +0x68
    unsigned char nActionFrame;                      // +0x6A
    char _unk0x6B[0x5];
    UNIT* pUpdateUnit;                               // +0x70
    void* pRoomTileData;                             // +0x78
    char _unk0x80[0x8];
    D2StatListExStrc* pStatListEx;                   // +0x88
    unsigned char n90;                               // +0x90
    char _unk0x91[0x17];
    void* pUnitSfxData;                              // +0xA8
    char _unk0xB0[0x2];
    union
    {
        short nB2;                                   // +0xB2
        unsigned short nUpdateType;                  // +0xB2
    };
    char _unk0xB4[0x4];
    UNIT* pB8;                                       // +0xB8
    void* pQuestEventList;                           // +0xC0
    unsigned char nC8;                               // +0xC8
    char _unk0xC9[0x7];
    void* pD0;                                       // +0xD0
    D2GameStrc* pGame;                               // +0xD8
    char _unk0xE0[0x8];
    int nE8;                                         // +0xE8
    int nEC;                                         // +0xEC
    char _unk0xF0[0x8];
    void* pHoverText;                                // +0xF8
    D2SkillListStrc* pSkills;                        // +0x100
    Object_140C1E780* p108;                          // +0x108
    int dwNodeIndex;                                 // +0x110
    char _unk0x114[0x4];
    unsigned int dwTickCount;                        // +0x118
    char _unk0x11C[0x8];
    unsigned int dwFlags;                            // +0x124
    char _unk0x128[0x4];
    int n12C;                                        // +0x12C
    int nTargetListNo;                               // +0x130
    char _unk0x134[0x4];
    unsigned long long nTimestamp;                   // +0x138
    char _unk0x140[0x10];
    UNIT* pChangeNextUnit;                           // +0x150
    UNIT* p158;                                      // +0x158
    UNIT* ptRoomNext;                                // +0x160
    char _unk0x168[0x10];
    int cachedType;                                  // +0x178
    int cachedKind;                                  // +0x17C
    int width;                                       // +0x180
    int height;                                      // +0x184
    int field188;                                    // +0x188
    unsigned char n18C;                              // +0x18C
    char _unk0x18D[0x3];
    int n190;                                        // +0x190
    int n194;                                        // +0x194
    int n198;                                        // +0x198
    int n19C;                                        // +0x19C
    int n1A0;                                        // +0x1A0
    int n1A4;                                        // +0x1A4
    unsigned char n1A8;                              // +0x1A8
    char _unk0x1A9[0x3];
    int n1AC;                                        // +0x1AC
    int n1B0;                                        // +0x1B0
    union
    {
        bool b1B4;                                   // +0x1B4
        unsigned char n1B4;                          // +0x1B4
    };
    char _unk0x1B5[0x1];
    unsigned short n1B6;                             // +0x1B6
    unsigned short n1B8;                             // +0x1B8
    union
    {
        unsigned char n1BA;                          // +0x1BA
        unsigned char portalDestLevelId;             // +0x1BA
    };
    char _unk0x1BB[0x2];
    unsigned char nDataSet;                          // +0x1BD
};

static __forceinline D2SkillStrc* SKILLS_GetUsedSkillFromSkillList(D2SkillListStrc* a0) { return (D2SkillStrc*)dbg_1409D4A20::SKILLS_GetUsedSkillFromSkillList((dbg_1409D4A20::D2SkillListStrc*)a0); }

static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return SKILLS_GetUsedSkillFromSkillList(hUnit->pSkills);
}
#undef BC_ASSERT
}
namespace dbg_1409E8D00 {
struct Object_1409E8D00;
struct Object_1409E8D00
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
};

static __forceinline int sub_00000001409E8D00(Object_1409E8D00* pArg1)
{
    Object_1409E8D00* pLocal1 = pArg1;
    return pLocal1->n08;
}

}
namespace dbg_1409F6E70 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ROOM;

struct D2StaticPathStrc
{
    ROOM* pRoom;
    int nClientX;
    int nClientY;
    int nGameX;
    int nGameY;
    unsigned char pad0018[8];
    unsigned char nDirection;
};

struct UNIT
{
    int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2StaticPathStrc* pStaticPath;
        struct D2DynamicPathStrc* pDynamicPath;
    };
};

static __forceinline int PATH_GetClientCoordX(const struct D2DynamicPathStrc* a0) { return dbg_1409E8D00::sub_00000001409E8D00((dbg_1409E8D00::Object_1409E8D00*)a0); }

static __forceinline int UNITS_GetClientCoordX(const UNIT* ptUnit)
{
const UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
    {
        const D2StaticPathStrc* pPath = pUnit->pStaticPath;
        return pPath->nClientX;
    }
    default:
        return PATH_GetClientCoordX(pUnit->pDynamicPath);
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409E8D30 {
struct Object_1409E8D30;
struct Object_1409E8D30
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
};

static __forceinline int sub_00000001409E8D30(Object_1409E8D30* pArg1)
{
    Object_1409E8D30* pLocal1 = pArg1;
    return pLocal1->n0C;
}

}
namespace dbg_1409F6F10 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct ROOM;

struct D2StaticPathStrc
{
    ROOM* pRoom;
    int nClientX;
    int nClientY;
    int nGameX;
    int nGameY;
    unsigned char pad0018[8];
    unsigned char nDirection;
};

struct UNIT
{
    int dwUnitType;
    unsigned char pad0004[0x34];
    union
    {
        D2StaticPathStrc* pStaticPath;
        struct D2DynamicPathStrc* pDynamicPath;
    };
};

static __forceinline int PATH_GetClientCoordY(const struct D2DynamicPathStrc* a0) { return dbg_1409E8D30::sub_00000001409E8D30((dbg_1409E8D30::Object_1409E8D30*)a0); }

static __forceinline int UNITS_GetClientCoordY(const UNIT* ptUnit)
{
const UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    switch (pUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
    {
        const D2StaticPathStrc* pPath = pUnit->pStaticPath;
        return pPath->nClientY;
    }
    default:
        return PATH_GetClientCoordY(pUnit->pDynamicPath);
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_141135730 {
extern int g_0000000141DFF36C;   // 0x0000000141DFF36C

static __forceinline void sub_0000000141135730(int nValue)
{
    g_0000000141DFF36C = nValue;
}

}
namespace dbg_1411354D0 {
extern int g_0000000141C814C0;   // 0x0000000141C814C0
extern int g_0000000141C814B0;   // 0x0000000141C814B0
extern int g_0000000141DFF370[];   // 0x0000000141DFF370
extern int g_0000000141DFF368;   // 0x0000000141DFF368
extern int g_0000000141DEF324;   // 0x0000000141DEF324
static __forceinline void sub_0000000141135730(int a0) { dbg_141135730::sub_0000000141135730(a0); }

static __forceinline void sub_00000001411354D0(int nArg1, int nArg2, int nArg3, int* pArg4, int* pArg5, int nArg6)
{
    int nLocal1 = (nArg1 - g_0000000141DFF368) * 24 >> 16;
    int nLocal2 = (nArg2 - g_0000000141DEF324) * 24 >> 16;
    int nLocal3 = nLocal1 * -724 + nLocal2 * 724;
    int nLocal4 = nLocal1 * 724 - nLocal2 * -724;
    int nLocal5 = -nLocal4 * 512 >> 10;
    int nLocal6 = nLocal4 * 886 >> 20;
    int nLocal7 = g_0000000141DFF370[nLocal6 + 0x1000 & 0x1FFF];
    int nLocal8 = nLocal5 * nLocal7 >> 20;
    int nLocal9 = nLocal3 * nLocal7 >> 20;
    *pArg4 = nLocal9 + g_0000000141C814C0 / 2;
    *pArg5 = nLocal8 + g_0000000141C814B0 / 2 - 16;
    nLocal7 = g_0000000141DFF370[nLocal6 + 0x1080 & 0x1FFF];
    int nLocal10 = nLocal8 - ((nLocal5 + 0x37400) * nLocal7 >> 20);
    if (nArg6 != 0)
        nLocal10 = nLocal10 * 0x4CC >> 10;
    else
        nLocal10 = nLocal10 * 0x466 >> 10;
    sub_0000000141135730(nLocal10);
}

}
namespace dbg_1416CC9D0 {
extern int g_0000000141999C28;   // 0x0000000141999C28
extern int g_0000000141999C2C;   // 0x0000000141999C2C

static __forceinline int sub_00000001416CC9D0()
{
    if (g_0000000141999C2C != 0)
        return g_0000000141999C28;
    else
        return 0;
}

}
#define BC_ASSERT(...) ((void)0)
struct D2SkillStrc;
struct UNIT;
struct D2SkillStrc
{
    char _unk0x00[0x24];
    int nParam1;                            // 0x24
};

static __forceinline int sub_00000001403F3050() { return dbg_1403F3050::sub_00000001403F3050(); }
static __forceinline int sub_00000001403F3070() { return dbg_1403F3070::sub_00000001403F3070(); }
static __forceinline int sub_000000014041DF40(int a0) { return dbg_14041DF40::sub_000000014041DF40(a0); }
struct D2UnitStrc;
int sub_00000001400CA7C0(D2UnitStrc*, int, int, int, int, int);   // 0x00000001400CA7C0
static __forceinline int Call_sub_00000001400CA7C0(void* a0, int a1, int a2, int a3, int a4, int a5) { return (int)sub_00000001400CA7C0((D2UnitStrc*)a0, a1, a2, a3, a4, a5); }
static __forceinline void sub_00000001409E7A80(UNIT* a0, int* a1, int* a2) { dbg_1409E7A80::sub_00000001409E7A80((dbg_1409E7A80::UNIT*)a0, (int*)a1, (int*)a2); }
static __forceinline int UNITS_GetCurrentSequenceFrame(UNIT const* a0) { return dbg_1409F55C0::UNITS_GetCurrentSequenceFrame((const dbg_1409F55C0::UNIT*)a0); }
static __forceinline void sub_00000001409F5610(void* a0, int a1) { dbg_1409F5610::sub_00000001409F5610((dbg_1409F5610::Object_1409F5610*)a0, a1); }
static __forceinline D2SkillStrc* UNITS_GetUsedSkill(UNIT* a0) { return (D2SkillStrc*)dbg_1409F64E0::UNITS_GetUsedSkill((dbg_1409F64E0::UNIT*)a0); }
struct Unit_140237420;
int sub_0000000140237420(Unit_140237420*);   // 0x0000000140237420
static __forceinline int Call_sub_0000000140237420(void* a0) { return (int)sub_0000000140237420((Unit_140237420*)a0); }
struct D2UnitStrc;
int sub_00000001402374A0(D2UnitStrc*);   // 0x00000001402374A0
static __forceinline int Call_sub_00000001402374A0(void* a0) { return (int)sub_00000001402374A0((D2UnitStrc*)a0); }
static __forceinline int UNITS_GetClientCoordX(UNIT const* a0) { return dbg_1409F6E70::UNITS_GetClientCoordX((const dbg_1409F6E70::UNIT*)a0); }
static __forceinline int UNITS_GetClientCoordY(UNIT const* a0) { return dbg_1409F6F10::UNITS_GetClientCoordY((const dbg_1409F6F10::UNIT*)a0); }
static __forceinline void sub_00000001411354D0(int a0, int a1, int a2, int* a3, int* a4, int a5) { dbg_1411354D0::sub_00000001411354D0(a0, a1, a2, (int*)a3, (int*)a4, a5); }
static __forceinline int sub_00000001416CC9D0() { return dbg_1416CC9D0::sub_00000001416CC9D0(); }

// 0x0000000140192710
void sub_0000000140192710(UNIT* pArg1, int nArg2, int nArg3)
{
    D2SkillStrc* hSkill = UNITS_GetUsedSkill(pArg1);
    if (!hSkill)
        return;
    int nLocal1 = UNITS_GetClientCoordX((UNIT const*)pArg1);
    int nLocal2 = UNITS_GetClientCoordY((UNIT const*)pArg1);
    int nLocal3 = 0;
    int nLocal4 = 0;
    sub_00000001409E7A80(pArg1, &nLocal3, &nLocal4);
    if (nArg3 != 0 && nLocal4 < 0)
        return;
    if (nArg3 == 0 && nLocal4 >= 0)
        return;
    int nLocal5 = 0;
    int nLocal6 = sub_000000014041DF40(nLocal3);
    int nLocal7 = sub_000000014041DF40(nLocal4);
    if (nLocal6 > nLocal7)
        nLocal5 = (nLocal7 + nLocal6 * 2) / 2;
    else
        nLocal5 = (nLocal6 + nLocal7 * 2) / 2;
    if (nLocal5 == 0)
        nLocal5 = 1;
    int nLocal8 = nLocal3 * 15 / nLocal5;
    int nLocal9 = nLocal4 * 15 / nLocal5;
    int nLocal10 = sub_00000001416CC9D0();
    D2SkillStrc* pLocal11 = hSkill;
    int nLocal12 = UNITS_GetCurrentSequenceFrame((UNIT const*)pArg1);
    int nLocal13 = nLocal12;
    int nLocal14 = pLocal11->nParam1;
    for (int nLocal15 = 0; nLocal15 < nLocal14; ++nLocal15)
    {
        int nLocal16 = 0;
        int nLocal17 = 0;
        --nLocal13;
        if (nLocal13 < 0)
            nLocal13 += 8;
        sub_00000001409F5610(pArg1, nLocal13);
        if (nLocal10 != 0)
        {
            int nLocal18 = Call_sub_00000001402374A0(pArg1);
            int nLocal19 = Call_sub_0000000140237420(pArg1);
            sub_00000001411354D0(nLocal19, nLocal18, 0, &nLocal16, &nLocal17, 0);
            int nLocal20 = sub_00000001403F3050();
            int nLocal21 = nLocal16;
            nLocal16 = nLocal21 + nLocal20;
            int nLocal22 = sub_00000001403F3070();
            int nLocal23 = nLocal17;
            nLocal17 = nLocal23 + nLocal22;
        }
        else
        {
            nLocal16 = nLocal1;
            nLocal17 = nLocal2;
        }
        if (nArg3 != 0)
        {
            nLocal16 -= nLocal8 * (nLocal14 - nLocal15);
            nLocal17 -= nLocal9 * (nLocal14 - nLocal15);
        }
        else
        {
            nLocal16 -= nLocal8 * (nLocal15 + 1);
            nLocal17 -= nLocal9 * (nLocal15 + 1);
        }
        Call_sub_00000001400CA7C0(pArg1, nArg2, nLocal16, nLocal17, 1, 0);
    }
    sub_00000001409F5610(pArg1, nLocal12);
}
