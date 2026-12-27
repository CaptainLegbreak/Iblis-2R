// The Debug build's source for this function (Iblis-2R-Debug 0x140ED7780) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
const unsigned int g_dwBitMasks[32] =   // 0x0000000141578EC0
{
    0x00000001, 0x00000002, 0x00000004, 0x00000008, 0x00000010, 0x00000020, 0x00000040, 0x00000080,
    0x00000100, 0x00000200, 0x00000400, 0x00000800, 0x00001000, 0x00002000, 0x00004000, 0x00008000,
    0x00010000, 0x00020000, 0x00040000, 0x00080000, 0x00100000, 0x00200000, 0x00400000, 0x00800000,
    0x01000000, 0x02000000, 0x04000000, 0x08000000, 0x10000000, 0x20000000, 0x40000000, 0x80000000,
};
struct D2AssertSite;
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
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_1405780A0 {
static __forceinline long long sub_00000001405780A0(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    (nArg1 >= 1 && nArg1 <= 3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return g_aDataTables[nArg1].pDataTables;
}
#undef _wassert
}
namespace dbg_140573F50 {
struct D2DataTablesStrc;
struct Object_140573F50;
struct Object_140573F50
{
    char _unk0x00[0x290];
    unsigned char n290;                     // 0x290
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001405780A0(void* a0) { return (void*)(unsigned long long)dbg_1405780A0::sub_00000001405780A0((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumStates(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001405780A0(&((Object_140573F50*)DATATBLS_GetDataTables(nArg1))->n290));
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
namespace dbg_140913CA0 {
#define BC_ASSERT(...) ((void)0)
struct TStats { char unk0x000[0x1C]; unsigned int dwFlags; char unk0x020[0xAF0 - 0x20]; unsigned int aBits[1]; };
struct Unit;
typedef Unit* UnitHandle;
static __forceinline TStats* UnitGetStats(UnitHandle a0) { return (TStats*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }
#define STATS_UNITSTATS_FLAG 31
#define MAX_STATES 511
static __forceinline unsigned int StatsGetState(UnitHandle hUnit, int nState)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    TStats* ptStats = UnitGetStats(hUnit);
    if (!ptStats)
        return 0;
    BC_ASSERT(((((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG))));
    if (!(((TStats*)ptStats)->dwFlags & (1 << STATS_UNITSTATS_FLAG)))
        return 0;
    BC_ASSERT(nState >= 0 && nState < MAX_STATES);
    if (nState < 0 || nState >= MAX_STATES)
        return 0;
    return ptStats->aBits[nState >> 5] & g_dwBitMasks[nState & 31];
}
#undef BC_ASSERT
#undef STATS_UNITSTATS_FLAG
#undef MAX_STATES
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
namespace dbg_1409D1C80 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct UNIT;
struct Unit;

static __forceinline int DataTablesGetNumStates(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
static __forceinline unsigned int StatsGetState(Unit* a0, int a1) { return (unsigned int)dbg_140913CA0::StatsGetState((dbg_140913CA0::UnitHandle)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int StatsGetState_1409D1C80(void* pArg1, int nArg2)
{
    switch (UnitGetType((UNIT*)pArg1))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return 0;
    }
    BC_ASSERT_TEXT(nArg2 >= 0 && nArg2 < DataTablesGetNumStates(UnitGetGameVersion((UNIT const*)pArg1)), "nShift >= 0 && nShift < DataTablesGetNumStates(UnitGetGameVersion(hUnit))");
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumStates(UnitGetGameVersion((UNIT const*)pArg1)))
    {
        return 0;
    }
    return StatsGetState((Unit*)pArg1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
namespace dbg_1409DDA70 {
#define BC_ASSERT(...) ((void)0)
struct D2SkillListStrc;
struct Object_1409DDA70;
struct UNIT;
struct Object_1409DDA70
{
    short* p00;                             // 0x00
    Object_1409DDA70* p08;                  // 0x08
    char _unk0x10[0x3C];
    int n4C;                                // 0x4C
};
struct D2SkillListStrc
{
    Object_1409DDA70* p00;                  // 0x00
};

static __forceinline D2SkillListStrc* UNITS_GetSkillList(UNIT* a0) { return (D2SkillListStrc*)dbg_1409F5D10::UNITS_GetSkillList((dbg_1409F5D10::UNIT*)a0); }

static __forceinline void* sub_00000001409DDA70(UNIT* pArg1, int nArg2, int nArg3)
{
    D2SkillListStrc* ptInfo = UNITS_GetSkillList(pArg1);
    BC_ASSERT(ptInfo);
    if (!ptInfo)
        return nullptr;
    Object_1409DDA70* pLocal1 = ptInfo->p00;
    if (!pLocal1)
        return nullptr;
    while (pLocal1)
    {
        if (*pLocal1->p00 == nArg2 && pLocal1->n4C == nArg3)
            return pLocal1;
        pLocal1 = pLocal1->p08;
    }
    return nullptr;
}
#undef BC_ASSERT
}
namespace dbg_1409D4A50 {
struct UNIT;

static __forceinline void* sub_00000001409DDA70(UNIT* a0, int a1, int a2) { return (void*)dbg_1409DDA70::sub_00000001409DDA70((dbg_1409DDA70::UNIT*)a0, a1, a2); }

static __forceinline void* sub_00000001409D4A50(UNIT* pUnit, int nArg1, int nArg2)
{
    return (void*)sub_00000001409DDA70(pUnit, nArg1, nArg2);
}

}
namespace dbg_140680250 {
static __forceinline int DataTablesGetNumPlayerClass(unsigned char nArg1)
{
    return 8;
}

}
namespace dbg_140949DB0 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Element_140949DB0
{
    char aData[0x24];
};
struct Vector_140949DB0
{
    Element_140949DB0* m_data;              // 0x00
    unsigned long long m_size;              // 0x08
    Element_140949DB0& operator[](unsigned long long n);
};

__forceinline Element_140949DB0& Vector_140949DB0::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < m_size, "n < m_size", "n", sub_0000000140334FE0, n, m_size);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140924C10 {
struct D2DataTablesStrc;
struct Object_140949DB0;
struct Object_140924C10;
struct Object_140924C10
{
    char _unk0x00[0x14E0];
    unsigned char n14E0;                // 0x14E0
};

static __forceinline int DataTablesGetNumPlayerClass(unsigned char a0) { return dbg_140680250::DataTablesGetNumPlayerClass((unsigned char)a0); }
static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }
static __forceinline void* sub_0000000140949DB0(Object_140949DB0* a0, unsigned long long a1) { return (void*)&((dbg_140949DB0::Vector_140949DB0*)a0)->operator[]((unsigned long long)a1); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int DATATBLS_GetMaxLevel(unsigned char nArg1, int nArg2)
{
    nArg2 >= 0 && nArg2 < DataTablesGetNumPlayerClass(nArg1) || (_wassert(L"nClass >= 0 && nClass < DataTablesGetNumPlayerClass(ver)", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 594), 0);
    if (nArg2 < 0 || nArg2 >= DataTablesGetNumPlayerClass(nArg1))
    {
        nArg2 = 0;
    }
    void* pLocal1 = &((Object_140924C10*)DataTablesGetInstance(nArg1))->n14E0;
    return ((int*)sub_0000000140949DB0((Object_140949DB0*)pLocal1, 0))[nArg2];
}
#undef _wassert
}
namespace dbg_1409D5AE0 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409D5AE0;
struct UNIT;
struct Object_1409D5AE0
{
    char _unk0x00[0x40];
    int n40;                                // 0x40
    char _unk0x44[0x8];
    int n4C;                                // 0x4C
};

static __forceinline int sub_0000000140924C10(unsigned char a0, int a1) { return dbg_140924C10::DATATBLS_GetMaxLevel((unsigned char)a0, a1); }
struct Game_14024AAB0;
struct Entry_14024AAB0;
int SKILLS_GetBonusSkillLevel(Game_14024AAB0*, Entry_14024AAB0*, int);   // 0x000000014024B130
static __forceinline int Call_SKILLS_GetBonusSkillLevel(void* a0, void* a1, unsigned char a2) { return (int)SKILLS_GetBonusSkillLevel((Game_14024AAB0*)a0, (Entry_14024AAB0*)a1, (int)a2); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

static __forceinline int SkillsGetLevel(UNIT* hUnit, Object_1409D5AE0* pArg2, int nArg3, unsigned char nArg4)
{
    D2_ASSERT(hUnit);
    if (!hUnit || !pArg2)
        return 0;
    Object_1409D5AE0* pLocal1 = pArg2;
    int nLocal2 = pLocal1->n40;
    if (nArg3 != 0 && pLocal1->n4C == -1)
        nLocal2 += Call_SKILLS_GetBonusSkillLevel(hUnit, pLocal1, nArg4);
    nLocal2 = (nLocal2 > 0 ? nLocal2 : 0) < sub_0000000140924C10(UnitGetGameVersion((UNIT const*)hUnit), 0) ? nLocal2 > 0 ? nLocal2 : 0 : sub_0000000140924C10(UnitGetGameVersion((UNIT const*)hUnit), 0);
    return nLocal2;
}
#undef BC_ASSERT
}
namespace dbg_1409F4D40 {
#define BC_ASSERT(...) ((void)0)
struct D2SeedStrc { unsigned int nLowSeed; unsigned int nHighSeed; };
struct UNIT { unsigned char pad0000[0x28]; D2SeedStrc pSeed; };
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return &hUnit->pSeed;
}
#undef BC_ASSERT
}
namespace dbg_140CC8380 {
struct D2GameStrc;
struct UNIT;

int AITACTICS_MoveToTarget(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001403D4A30
// iblis: differs the debug build's source gives it this prototype

static __forceinline int sub_0000000140CC8380(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, unsigned short nSteps)
{
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
}

}
namespace dbg_140490FC0 {
#define BC_VERIFY_WITH(expr, text, message, report, ...) ((bool)(expr))
#define BC_VERIFY_VALUE_WITH(expr, text, message, report, ...) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct VerifySite { const char* szFile; int nLine; const char* szMessage; const char* szTitle; const char* szExpression; unsigned char nKind; };

struct D2AssertSite;
struct Object_1403A9280;

static __forceinline unsigned int SEED_RollRandomNumber(Object_1403A9280* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }

static __forceinline unsigned int sub_0000000140490FC0(void* pArg1, int nArg2, void* pArg3, int nArg4)
{
    if (!(nArg2 & nArg2 - 1))
    {
        return (SEED_RollRandomNumber((Object_1403A9280*)pArg1) & nArg2 - 1);
    }
    else
    {
        BC_VERIFY_WITH(false, "false", "\"Bad RANDFAST call\"", sub_0000000140490840, "Bad RANDFAST call");
        return 0;
    }
}
#undef BC_VERIFY_WITH
#undef BC_VERIFY_VALUE_WITH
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
namespace dbg_140CC84A0 {
struct D2GameStrc;
struct D2SeedStrc;
struct UNIT;

static __forceinline void* sub_0000000140490FC0(void* a0, int a1, void* a2, int a3) { return (void*)(unsigned long long)dbg_140490FC0::sub_0000000140490FC0((void*)a0, a1, (void*)a2, a3); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_MoveToTarget(D2GameStrc*, D2UnitStrc*, void*, int, int, int, unsigned char, unsigned short);   // 0x00000001403D4A30
// iblis: differs the third parameter is the target unit: the original moves the whole 64-bit register
static __forceinline int Call_AITACTICS_MoveToTarget(D2GameStrc* a0, UNIT* a1, void* a2, int a3, int a4, int a5, unsigned char a6, unsigned short a7) { return (int)AITACTICS_MoveToTarget((D2GameStrc*)a0, (D2UnitStrc*)a1, (void*)a2, a3, a4, a5, (unsigned char)a6, (unsigned short)a7); }

static __forceinline int sub_0000000140CC84A0(void* pArg1, void* pArg2, void* pArg3, unsigned char nArg4, int nArg5)
{
    int nLocal1 = 6;
    if ((unsigned int)(long long)sub_0000000140490FC0(UNITS_GetSeed((UNIT*)pArg2), 256, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiTactics.cpp", 744) < 128)
    {
        nLocal1 = 5;
    }
    sub_0000000140CC9B00((UNIT*)pArg2, nLocal1, 0, nArg4);
    return Call_AITACTICS_MoveToTarget((D2GameStrc*)pArg1, (UNIT*)pArg2, pArg3, 2, 0, 0, 1, nArg5 ? (unsigned short)4 : (unsigned short)0);
}

}
namespace dbg_140CC9740 {
struct D2GameStrc;
struct UNIT;

struct D2MonsterModeEvent
{
    int nMode;                                         // +0x00
    UNIT* pUnit;                                 // +0x08
    UNIT* pOwner;                                // +0x10
    int nX;                                            // +0x18
    int nY;                                            // +0x1C
    long long nUnk20;                                  // +0x20
    long long nUnk28;                                  // +0x28
};

struct D2UnitStrc;
struct ModeChange;
void sub_000000014038CB80(D2UnitStrc*, int, ModeChange*);   // 0x000000014038CB80
static __forceinline void Call_sub_000000014038CB80(UNIT* a0, int a1, D2MonsterModeEvent* a2) { sub_000000014038CB80((D2UnitStrc*)a0, a1, (ModeChange*)a2); }
struct D2GameStrc;
struct ModeChange;
void D2GAME_ModeChange(D2GameStrc*, ModeChange*, int);   // 0x000000014038C4A0
static __forceinline void Call_D2GAME_ModeChange(D2GameStrc* a0, D2MonsterModeEvent* a1, int a2) { D2GAME_ModeChange((D2GameStrc*)a0, (ModeChange*)a1, a2); }

static __forceinline void sub_0000000140CC9740(D2GameStrc* pGame, UNIT* pUnit, int nMode, UNIT* pTarget)
{
    D2MonsterModeEvent tEvent;
    Call_sub_000000014038CB80(pUnit, nMode, &tEvent);
    tEvent.pOwner = pTarget;
    Call_D2GAME_ModeChange(pGame, &tEvent, 1);
}

}
struct D2GameStrc;
struct D2SeedStrc;
struct Object_1409D5AE0;
struct Object_140ED7780;
struct Object_140ED7780_1;
struct Object_140ED7780_2;
struct UNIT;
struct Object_140ED7780_2
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
};
struct Object_140ED7780_1
{
    char _unk0x00[0x90];
    short an90[1];                          // 0x90
    char _unk0x92[0x4];
    short an96[1];                          // 0x96
    char _unk0x98[0x4];
    short an9C[1];                          // 0x9C
    char _unk0x9E[0x4];
    short anA2[1];                          // 0xA2
    char _unk0xA4[0x4];
    short anA8[1];                          // 0xA8
    char _unk0xAA[0x4];
    short anAE[1];                          // 0xAE
    char _unk0xB0[0x114];
    short an1C4[1];                         // 0x1C4
    char _unk0x1C6[0xE];
    unsigned char an1D4[1];                 // 0x1D4
};
struct Object_140ED7780
{
    Object_140ED7780_2* p00;                // 0x00
    char _unk0x08[0x8];
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
    Object_140ED7780_1* p28;                // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                      // 0x38
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
struct D2UnitStrc;
void sub_00000001402554A0(D2UnitStrc*, int, int);   // 0x00000001402554A0
static __forceinline void Call_sub_00000001402554A0(void* a0, int a1, int a2) { sub_00000001402554A0((D2UnitStrc*)a0, a1, a2); }
static __forceinline int StatsGetState(UNIT* a0, int a1) { return dbg_1409D1C80::StatsGetState_1409D1C80((void*)a0, a1); }
static __forceinline void* sub_00000001409D4A50(void* a0, int a1, int a2) { return (void*)dbg_1409D4A50::sub_00000001409D4A50((dbg_1409D4A50::UNIT*)a0, a1, a2); }
static __forceinline int SkillsGetLevel(UNIT* a0, Object_1409D5AE0* a1, int a2, unsigned char a3) { return dbg_1409D5AE0::SkillsGetLevel((dbg_1409D5AE0::UNIT*)a0, (dbg_1409D5AE0::Object_1409D5AE0*)a1, a2, (unsigned char)a3); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
struct Game;
struct Unit;
int AITACTICS_UseSkill(Game*, Unit*, unsigned char, int, Unit*, int, int, unsigned char);   // 0x00000001403D4660
static __forceinline int Call_AITACTICS_UseSkill(D2GameStrc* a0, UNIT* a1, unsigned char a2, int a3, void* a4, int a5, int a6, unsigned char a7) { return (int)AITACTICS_UseSkill((Game*)a0, (Unit*)a1, (unsigned char)a2, a3, (Unit*)a4, a5, a6, (unsigned char)a7); }
static __forceinline int sub_0000000140CC8380(D2GameStrc* a0, UNIT* a1, UNIT* a2, unsigned short a3) { return dbg_140CC8380::sub_0000000140CC8380((dbg_140CC8380::D2GameStrc*)a0, (dbg_140CC8380::UNIT*)a1, (dbg_140CC8380::UNIT*)a2, (unsigned short)a3); }
static __forceinline int sub_0000000140CC84A0(void* a0, void* a1, void* a2, unsigned char a3, int a4) { return dbg_140CC84A0::sub_0000000140CC84A0((void*)a0, (void*)a1, (void*)a2, (unsigned char)a3, a4); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }

// 0x000000014045F8B0
void sub_000000014045F8B0(D2GameStrc* pArg1, UNIT* pArg2, Object_140ED7780* pArg3)
{
    int nLocal1 = pArg3->n20;
    int nLocal2 = pArg3->n24;
    UNIT* pLocal3 = pArg3->p10;
    D2SeedStrc* pLocal4 = UNITS_GetSeed(pArg2);
    Object_140ED7780_1* pLocal5 = pArg3->p28;
    Object_140ED7780_2* pLocal6 = pArg3->p00;
    unsigned char nLocal7 = pArg3->n38;
    int nLocal8 = 0;
    if (pLocal5->an1C4[0] >= 0)
    {
        Object_1409D5AE0* pLocal9 = (Object_1409D5AE0*)sub_00000001409D4A50(pArg2, pLocal5->an1C4[0], -1);
        if (pLocal9)
            nLocal8 = SkillsGetLevel(pArg2, pLocal9, 1, 0);
    }
    if (nLocal8 <= 0)
        nLocal8 = 1;
    int nLocal10 = StatsGetState(pArg2, 12);
    if (pLocal5->an1C4[0] >= 0 && nLocal2 == 0 && nLocal1 < nLocal8 && nLocal10 == 0 && pArg1->dwGameFrame > pLocal6->n44 && sub_0000000140491090(pLocal4, 100) < pLocal5->an90[(unsigned long long)(unsigned int)nLocal7])
    {
        pLocal6->n44 = pLocal5->anAE[(unsigned long long)(unsigned int)nLocal7] + pArg1->dwGameFrame;
        Call_AITACTICS_UseSkill(pArg1, pArg2, pLocal5->an1D4[0], pLocal5->an1C4[0], pLocal3, 0, 0, 0);
        return;
    }
    if (nLocal10 != 0)
        Call_sub_00000001402554A0(pArg2, 12, 0);
    if (nLocal2 != 0)
    {
        if (pLocal5->an1C4[0] >= 0 && pArg1->dwGameFrame > pLocal6->n44 && sub_0000000140491090(pLocal4, 100) < pLocal5->an96[(unsigned long long)(unsigned int)nLocal7])
        {
            pLocal6->n44 = pLocal5->anAE[(unsigned long long)(unsigned int)nLocal7] + pArg1->dwGameFrame;
            Call_AITACTICS_UseSkill(pArg1, pArg2, pLocal5->an1D4[0], pLocal5->an1C4[0], pLocal3, 0, 0, 0);
            return;
        }
        if (sub_0000000140491090(pLocal4, 100) < pLocal5->an9C[(unsigned long long)(unsigned int)nLocal7])
        {
            sub_0000000140CC9740(pArg1, pArg2, 4, pLocal3);
            return;
        }
        if (sub_0000000140491090(pLocal4, 100) < pLocal5->anA8[(unsigned long long)(unsigned int)nLocal7])
        {
            sub_0000000140CC84A0(pArg1, pArg2, pLocal3, 3, 0);
            return;
        }
        Call_sub_00000001403D47E0(pArg1, pArg2, 5);
        return;
    }
    if (sub_0000000140491090(pLocal4, 100) < pLocal5->anA2[(unsigned long long)(unsigned int)nLocal7])
    {
        sub_0000000140CC8380(pArg1, pArg2, pLocal3, 7);
        return;
    }
    Call_sub_00000001403D47E0(pArg1, pArg2, 10);
}
