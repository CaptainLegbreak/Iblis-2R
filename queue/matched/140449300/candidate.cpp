// The Debug build's source for this function (Iblis-2R-Debug 0x140EBA020) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <cstring>
#include "intrin.h"
#include "D2Assert.h"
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
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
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
namespace dbg_140CC84A0 {
struct D2GameStrc;
struct D2SeedStrc;
struct UNIT;

static __forceinline void* sub_0000000140490FC0(void* a0, int a1, void* a2, int a3) { return (void*)(unsigned long long)dbg_140490FC0::sub_0000000140490FC0((void*)a0, a1, (void*)a2, a3); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_MoveToTarget(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int, unsigned char, unsigned short);   // 0x00000001403D4A30
// iblis: differs the third parameter is the target unit: the original moves the whole 64-bit register
static __forceinline int Call_AITACTICS_MoveToTarget(D2GameStrc* a0, UNIT* a1, void* a2, int a3, int a4, int a5, unsigned char a6, unsigned short a7) { return (int)AITACTICS_MoveToTarget((D2GameStrc*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, a3, a4, a5, (unsigned char)a6, (unsigned short)a7); }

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
namespace dbg_140CC8BA0 {
struct D2GameStrc;
struct UNIT;

static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_MoveToTarget(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int, unsigned char, unsigned short);   // 0x00000001403D4A30
// iblis: differs the third parameter is the target unit: the original moves the whole 64-bit register
static __forceinline int Call_AITACTICS_MoveToTarget(D2GameStrc* a0, UNIT* a1, void* a2, int a3, int a4, int a5, unsigned char a6, unsigned short a7) { return (int)AITACTICS_MoveToTarget((D2GameStrc*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, a3, a4, a5, (unsigned char)a6, (unsigned short)a7); }

static __forceinline int sub_0000000140CC8BA0(void* pArg1, void* pArg2, void* pArg3, unsigned short nArg4)
{
    sub_0000000140CC9B00((UNIT*)pArg2, 13, 0, 0);
    return Call_AITACTICS_MoveToTarget((D2GameStrc*)pArg1, (UNIT*)pArg2, pArg3, 2, 0, 0, 1, nArg4);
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
struct Object_140EBA020;
struct Object_140EBA020_1;
struct UNIT;
struct Object_140EBA020_1
{
    char _unk0x00[0x9C];
    short an9C[1];                          // 0x9C
    char _unk0x9E[0x4];
    short anA2[1];                          // 0xA2
};
struct Object_140EBA020
{
    char _unk0x00[0x10];
    UNIT* p10;                              // 0x10
    char _unk0x18[0xC];
    int n24;                                // 0x24
    Object_140EBA020_1* p28;                // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                      // 0x38
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
struct Unit;
int sub_000000014023A4B0(Unit*);   // 0x000000014023A4B0
static __forceinline int Call_sub_000000014023A4B0(void* a0) { return (int)sub_000000014023A4B0((Unit*)a0); }
static __forceinline int sub_0000000140CC84A0(void* a0, void* a1, void* a2, unsigned char a3, int a4) { return dbg_140CC84A0::sub_0000000140CC84A0((void*)a0, (void*)a1, (void*)a2, (unsigned char)a3, a4); }
static __forceinline int sub_0000000140CC8BA0(void* a0, void* a1, void* a2, unsigned short a3) { return dbg_140CC8BA0::sub_0000000140CC8BA0((void*)a0, (void*)a1, (void*)a2, (unsigned short)a3); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }

// 0x0000000140449300
void sub_0000000140449300(D2GameStrc* pArg1, UNIT* pArg2, Object_140EBA020* pArg3)
{
    int nLocal1 = pArg3->n24;
    UNIT* pLocal2 = pArg3->p10;
    D2SeedStrc* pLocal3 = UNITS_GetSeed(pArg2);
    Object_140EBA020_1* pLocal4 = pArg3->p28;
    unsigned char nLocal5 = pArg3->n38;
    if (nLocal1 != 0)
    {
        if (sub_0000000140491090(pLocal3, 100) < pLocal4->an9C[(unsigned long long)(unsigned int)nLocal5])
        {
            if (sub_0000000140491090(pLocal3, 100) < pLocal4->anA2[(unsigned long long)(unsigned int)nLocal5])
                sub_0000000140CC9740(pArg1, pArg2, 4, pLocal2);
            else
                sub_0000000140CC9740(pArg1, pArg2, 5, pLocal2);
            return;
        }
        if (sub_0000000140491090(pLocal3, 100) < pLocal4->an9C[(unsigned long long)(unsigned int)nLocal5])
            sub_0000000140CC84A0(pArg1, pArg2, pLocal2, 4, 0);
        else
            Call_sub_00000001403D47E0(pArg1, pArg2, 15);
        return;
    }
    int nLocal6 = Call_sub_000000014023A4B0(pArg2);
    if (nLocal6 < 40)
        nLocal6 = 40;
    if (nLocal6 > 100)
        nLocal6 = 100;
    sub_0000000140CC9B00(pArg2, 0, 100 - nLocal6, 0);
    sub_0000000140CC8BA0(pArg1, pArg2, pLocal2, 7);
}
