// The Debug build's source for this function (Iblis-2R-Debug 0x140EE18C0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <assert.h>
#include "D2Assert.h"
namespace dbg_1403A9280 {
struct Object_1403A9280;
struct Object_1403A9280
{
    unsigned int n00;                   // 0x00
    unsigned int n04;                   // 0x04
    int n08;                            // 0x08
};

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* pArg1)
{
    unsigned long long lSeed = 0x6AC690C5ull * pArg1->n00 + pArg1->n04;
    pArg1->n04 = (unsigned int)(lSeed >> 32);
    pArg1->n00 = (unsigned int)lSeed;
    return pArg1->n00;
}

}
namespace dbg_140491090 {
struct D2SeedStrc;

static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline int sub_0000000140491090(D2SeedStrc* pArg1, int nArg2)
{
    if (nArg2 <= 0)
        return 0;
    if (!(nArg2 & nArg2 - 1))
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
    return SEED_RollRandomNumber(pArg1) % nArg2;
}

}
namespace dbg_1409F4E40 {
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;

struct UNIT
{
    unsigned char pad0[0x88];
    D2StatListExStrc* pStatListEx;
};

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    return hUnit->pStatListEx;
}
#undef BC_ASSERT
}
namespace dbg_1409F3830 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x1BD];
    unsigned char nDataSet;                  // +0x1BD
};

static __forceinline unsigned char UnitGetGameVersion(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_140912380 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct ItemStatCostTxt;
struct D2StatListExStrc;
enum GameVersion : unsigned char;

static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline ItemStatCostTxt* Call_sub_00000001400DD5D0(GameVersion a0, int a1) { return (ItemStatCostTxt*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB70(StatList*, int, StatRecord*);   // 0x000000014020BB70
static __forceinline int Call_sub_000000014020BB70(D2StatListExStrc* a0, int a1, ItemStatCostTxt* a2) { return (int)sub_000000014020BB70((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int StatsGetCurrentStat(UNIT* hUnit, int nStat, unsigned short nLayer)
{
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    ItemStatCostTxt* ptData = Call_sub_00000001400DD5D0((GameVersion)(!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet), nStat);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return Call_sub_000000014020BB70(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
}
namespace dbg_1409E9DD0 {
struct D2DynamicPathStrc
{
    char _unk0x00[0xBF];
    unsigned char nBF;                      // 0xBF
};

static __forceinline void sub_00000001409E9DD0(D2DynamicPathStrc* pArg1, bool bArg2)
{
    D2DynamicPathStrc* pLocal1 = pArg1;
    if (!pLocal1)
        return;
    if (bArg2 > 0 && bArg2 < 20)
    {
        pLocal1->nBF = (unsigned char)(bArg2 - 1);
        return;
    }
    pLocal1->nBF = 0;
}

}
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("Invalid unit in UnitGetIdEx() called from FILE:%s  LINE:%d", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwUnitId;
}
#undef BC_ASSERT
#undef DebugTrace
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
namespace dbg_140C9B810 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C9B810;
struct Object_140C9B810
{
    char _unk0x00[0x148];
    void* p148;                         // 0x148
};

static __forceinline void* UnitGetEventList(void* hUnit)
{
    if (!hUnit)
    {
        return 0;
    }
    Object_140C9B810* pLocal1 = (Object_140C9B810*)hUnit;
    return pLocal1->p148;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140C94A50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2EventTimerStrc;
struct D2GameStrc;
struct UNIT;
struct D2EventTimerStrc
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0x7];
    UNIT* pUnit;                            // 0x08
    char _unk0x10[0x8];
    int an18[1];                            // 0x18
    char _unk0x1C[0x1C];
    D2EventTimerStrc* pNext;                // 0x38
};

struct Game;
struct UnitEvent;
void sub_00000001402EB5B0(Game*, UnitEvent*);   // 0x00000001402EB5B0
static __forceinline void Call_sub_00000001402EB5B0(D2GameStrc* a0, D2EventTimerStrc* a1) { sub_00000001402EB5B0((Game*)a0, (UnitEvent*)a1); }
static __forceinline void* UnitGetEventList(void* a0) { return (void*)dbg_140C9B810::UnitGetEventList((void*)a0); }

static __forceinline void EVENT_DeleteEvent(D2GameStrc* pArg1, UNIT* pArg2, int nArg3, int nArg4)
{
    D2_ASSERT(nArg3 != 14);
    D2EventTimerStrc* pLocal1 = (D2EventTimerStrc*)UnitGetEventList(pArg2);
    while (pLocal1)
    {
        D2EventTimerStrc* pLocal2 = pLocal1->pNext;
        BC_ASSERT_TEXT(pLocal1->pUnit == pArg2, "ptEvent->hUnit == hUnit");
        if (pLocal1->n00 == nArg3 && (nArg4 == 0 || pLocal1->an18[0] == nArg4))
            Call_sub_00000001402EB5B0(pArg1, pLocal1);
        pLocal1 = pLocal2;
    }
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C20(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionX >> 16);
}
#undef _wassert
}
namespace dbg_140391D20 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x10];
    int nX;                                  // +0x10
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C20(void* a0) { return dbg_1409E8C20::sub_00000001409E8C20((void*)a0); }

static __forceinline int UnitGetGameX(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nX;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C20(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409E8C70 {
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

struct D2DynamicPathStrc
{
    unsigned int dwPrecisionX;               // +0x00
    unsigned int dwPrecisionY;               // +0x04
};

static __forceinline int sub_00000001409E8C70(void* hPath)
{
    D2DynamicPathStrc* ptPath = (D2DynamicPathStrc*)hPath;
    assert(hPath != nullptr);
    return (unsigned short)(ptPath->dwPrecisionY >> 16);
}
#undef _wassert
}
namespace dbg_140391DF0 {
#define BC_ASSERT(...) ((void)0)
enum D2C_UnitTypes
{
    UNIT_OBJECT = 2,
    UNIT_ITEM = 4,
    UNIT_TILE = 5
};

struct D2StaticPathStrc
{
    char _unk0x00[0x14];
    int nY;                                  // +0x14
};

struct UNIT
{
    int dwUnitType;                          // +0x00
    char _unk0x04[0x34];
    void* pPath;                             // +0x38, a D2StaticPathStrc or a dynamic path
};

static __forceinline int sub_00000001409E8C70(void* a0) { return dbg_1409E8C70::sub_00000001409E8C70((void*)a0); }

static __forceinline int UnitGetGameY(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    UNIT* ptUnit = hUnit;
    switch (ptUnit->dwUnitType)
    {
    case UNIT_OBJECT:
    case UNIT_ITEM:
    case UNIT_TILE:
    {
        D2StaticPathStrc* ptPath = (D2StaticPathStrc*)ptUnit->pPath;
        return ptPath->nY;
    }
    default:
        if (ptUnit->pPath)
            return sub_00000001409E8C70(ptUnit->pPath);
        else
            return 0;
    }
}
#undef BC_ASSERT
}
namespace dbg_1409F3CD0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef BC_ASSERT
}
namespace dbg_140C17420 {
struct Object_140C17420;
struct Object_140C17420
{
    char _unk0x00[0x20];
    int n20;                            // 0x20
    int n24;                            // 0x24
    unsigned char n28;                  // 0x28
};

static __forceinline void MONSTERMODE_SetVelocityParams(void* pArg1, int nArg2, int nArg3, unsigned char nArg4)
{
    Object_140C17420* pLocal1 = (Object_140C17420*)pArg1;
    if (nArg2)
    {
        pLocal1->n20 = nArg2;
    }
    if (nArg3)
    {
        pLocal1->n24 = nArg3;
    }
    if (nArg4)
    {
        if (nArg4 >= 78)
        {
            nArg4 = 77;
        }
        pLocal1->n28 = nArg4;
    }
}

}
namespace dbg_140C1DED0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2AiParamStrc;
struct Object_140C1DED0;
struct UNIT;
struct Object_140C1DED0
{
    char _unk0x00[0x38];
    void* p38;                              // 0x38
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140C1DED0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline D2AiParamStrc* MONSTER_GetAiParam(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return nullptr;
    UNIT* pLocal1 = hUnit;
    BC_ASSERT_TEXT(pLocal1->pMonsterData, "ptUnit->uTypeData.ptMonsterInfo");
    if (!pLocal1->pMonsterData)
        return nullptr;
    return (D2AiParamStrc*)pLocal1->pMonsterData->p38;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140CC9B00 {
#define BC_ASSERT(...) ((void)0)
struct D2AiParamStrc;

struct D2MonsterDataStrc
{
    char _unk0x00[0x38];
    D2AiParamStrc* pAiParam;                         // +0x38
};

struct UNIT
{
    int dwUnitType;                                  // +0x00
    int dwClassId;                                   // +0x04
    char _unk0x08[0x8];
    D2MonsterDataStrc* pMonsterData;                 // +0x10
};

static __forceinline void sub_0000000140C17420(D2AiParamStrc* a0, int a1, int a2, unsigned char a3) { dbg_140C17420::MONSTERMODE_SetVelocityParams((void*)a0, a1, a2, (unsigned char)a3); }

static __forceinline D2AiParamStrc* MONSTER_GetAiParam(UNIT* a0) { return (D2AiParamStrc*)dbg_140C1DED0::MONSTER_GetAiParam((dbg_140C1DED0::UNIT*)a0); }

static __forceinline void sub_0000000140CC9B00(UNIT* pUnit, int nMode, int nArg, unsigned char nFlag)
{
    if (nMode == 1)
    {
        nMode = 7;
    }

    sub_0000000140C17420(MONSTER_GetAiParam(pUnit), nMode, nArg, nFlag);
}
#undef BC_ASSERT
}
namespace dbg_140CC88D0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
int sub_00000001403D4E40(void*, void*, int, int, unsigned char, int, short);   // 0x00000001403D4E40
static __forceinline int Call_sub_00000001403D4E40(void* a0, void* a1, unsigned int a2, unsigned int a3, unsigned char a4, int a5, unsigned short a6) { return (int)sub_00000001403D4E40((void*)a0, (void*)a1, (int)a2, (int)a3, (unsigned char)a4, a5, (short)a6); }
static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }

static __forceinline int sub_0000000140CC88D0(void* pArg1, UNIT* hUnit, UNIT* hTarget, unsigned char nArg4, int nArg5)
{
    BC_ASSERT(hUnit && hTarget);
    if (!hUnit || !hTarget)
        return 0;
    if (nArg4 > 5)
        sub_0000000140CC9B00(hUnit, 0, 0, nArg4);
    short nLocal1;
    if (nArg5 != 0)
        nLocal1 = 4;
    else
        nLocal1 = 0;
    int nLocal2 = UnitGetGameY(hTarget);
    int nLocal3 = UnitGetGameX(hTarget);
    return Call_sub_00000001403D4E40(pArg1, hUnit, nLocal3, nLocal2, nArg4, 0, nLocal1);
}
#undef BC_ASSERT
}
namespace dbg_140CC8C70 {
struct D2GameStrc;
struct UNIT;

int AITACTICS_MoveToTarget(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001403D4A30
// iblis: differs the debug build's source gives it this prototype

static __forceinline int sub_0000000140CC8C70(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, unsigned short nSteps)
{
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 15, 0, 0, 1, nSteps);
}

}
struct D2DynamicPathStrc;
struct D2GameStrc;
struct Object_140EE18C0;
struct Object_140EE18C0_1;
struct Object_140EE18C0_2;
struct Object_140EE18C0_3;
struct UNIT;
struct Object_140EE18C0_3
{
    char _unk0x00[0xE];
    bool b0E;                               // 0x0E
};
struct Object_140EE18C0_2
{
    char _unk0x00[0x8];
    int n08;                                // 0x08
};
struct Object_140EE18C0_1
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
};
struct Object_140EE18C0
{
    Object_140EE18C0_1* p00;                // 0x00
    char _unk0x08[0x20];
    void* p28;                              // 0x28
    Object_140EE18C0_3* p30;                // 0x30
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline unsigned long long StatsGetCurrentStat(UNIT* a0, int a1, unsigned short a2) { return (unsigned long long)dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }
static __forceinline void sub_00000001409E9DD0(D2DynamicPathStrc* a0, bool a1) { dbg_1409E9DD0::sub_00000001409E9DD0((dbg_1409E9DD0::D2DynamicPathStrc*)a0, a1); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
struct D2UnitStrc;
int sub_000000014023C6E0(D2UnitStrc*, D2UnitStrc*, int, int*);   // 0x000000014023C6E0
static __forceinline int Call_sub_000000014023C6E0(UNIT* a0, UNIT* a1, int a2, int* a3) { return (int)sub_000000014023C6E0((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2, (int*)a3); }
static __forceinline void EVENT_DeleteEvent(D2GameStrc* a0, UNIT* a1, int a2, int a3) { dbg_140C94A50::EVENT_DeleteEvent((dbg_140C94A50::D2GameStrc*)a0, (dbg_140C94A50::UNIT*)a1, a2, a3); }
int sub_00000001403D5630(void*, void*, UNIT*, unsigned char, unsigned short);   // 0x00000001403D5630
// iblis: differs the debug build's source gives it this prototype
static __forceinline int sub_0000000140CC88D0(void* a0, UNIT* a1, UNIT* a2, unsigned char a3, int a4) { return dbg_140CC88D0::sub_0000000140CC88D0((void*)a0, (dbg_140CC88D0::UNIT*)a1, (dbg_140CC88D0::UNIT*)a2, (unsigned char)a3, a4); }
static __forceinline int sub_0000000140CC8C70(D2GameStrc* a0, UNIT* a1, UNIT* a2, unsigned short a3) { return dbg_140CC8C70::sub_0000000140CC8C70((dbg_140CC8C70::D2GameStrc*)a0, (dbg_140CC8C70::UNIT*)a1, (dbg_140CC8C70::UNIT*)a2, (unsigned short)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
struct D2PetInfo_363FA0;
struct Unit_363FA0;
D2PetInfo_363FA0* sub_0000000140318C20(Unit_363FA0*, int);   // 0x0000000140318C20
static __forceinline void* Call_sub_0000000140318C20(void* a0, int a1) { return (void*)sub_0000000140318C20((Unit_363FA0*)a0, a1); }
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*);   // 0x00000001403BACE0
static __forceinline int Call_sub_00000001403BACE0(UNIT* a0, UNIT* a1) { return (int)sub_00000001403BACE0((Unit*)a0, (Unit*)a1); }
void sub_0000000140466510(void*, void*, short, int, void*, void*, void*);   // 0x0000000140466510

// 0x0000000140466C20
void sub_0000000140466C20(D2GameStrc* pArg1, UNIT* pArg2, unsigned short nArg3, UNIT* pArg4, UNIT* pArg5, void* pArg6, Object_140EE18C0* pArg7, short* pArg8)
{
    Object_140EE18C0_1* pLocal2 = pArg7->p00;
    int nLocal3 = 10;
    int nLocal4;
    if (*pArg8 != 2)
    {
        nLocal4 = pLocal2->n44 + 40;
        nLocal4 = (int)StatsGetCurrentStat(pArg2, 12, 0) * 2 + nLocal4;
        nLocal4 = nLocal4 < 95 ? nLocal4 : 95;
    }
    else
        nLocal4 = 98;
    int nLocal5 = Call_sub_00000001403BACE0(pArg2, pArg5);
    Object_140EE18C0_2* pLocal6 = (Object_140EE18C0_2*)Call_sub_0000000140318C20(pArg4, UnitGetIdEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiThink3.cpp", 0xD1B));
    if (!pLocal6)
    {
        Call_sub_00000001403D47E0(pArg1, pArg2, nLocal3);
        return;
    }
    int nLocal7 = pLocal6->n08;
    int nLocal8 = 0;
    if (sub_0000000140491090(pArg6, 100) < nLocal4)
    {
        nLocal8 = 1;
        pLocal2->n44 = 0;
    }
    else
        pLocal2->n44 += 10;
    if (*pArg8 != 2)
    {
        if (nLocal5 < 4 && sub_0000000140491090(pArg6, 100) < 50)
        {
            if (sub_00000001403D5630(pArg1, pArg2, pArg4, 4, 0))
                return;
            EVENT_DeleteEvent(pArg1, pArg2, 2, 0);
            if (sub_0000000140CC88D0(pArg1, pArg2, pArg5, 4, 1))
                return;
            nLocal8 = 1;
        }
        if (nLocal8 != 0)
        {
            sub_0000000140466510(pArg1, pArg2, nArg3, nLocal7, pArg5, pArg6, pArg8);
            return;
        }
        Call_sub_00000001403D47E0(pArg1, pArg2, nLocal3);
        return;
    }
    if (nLocal5 < 3 && Call_sub_000000014023C6E0(pArg2, pArg5, 0, nullptr))
    {
        if (nLocal8 != 0)
        {
            sub_0000000140466510(pArg1, pArg2, nArg3, nLocal7, pArg5, pArg6, pArg8);
            return;
        }
        Call_sub_00000001403D47E0(pArg1, pArg2, nLocal3);
        return;
    }
    bool bLocal9 = pArg7->p30->b0E;
    D2DynamicPathStrc* pLocal10 = sub_00000001409F41F0(pArg2);
    sub_00000001409E9DD0(pLocal10, bLocal9);
    sub_0000000140CC8C70(pArg1, pArg2, pArg5, 1);
}
