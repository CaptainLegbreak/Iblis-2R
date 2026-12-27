// The Debug build's source for this function (Iblis-2R-Debug 0x140EDD030) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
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
    struct W_pLocal1_0 { void* v; }; W_pLocal1_0 w_pLocal1; w_pLocal1.v = (void*)((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(int*)((char*)&w_pLocal1.v + 4);
    pArg1->n00 = *(int*)((char*)&w_pLocal1.v + 0);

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
    if (nArg2 & nArg2 - 1)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    else
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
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
namespace dbg_140CC8380 {
struct D2GameStrc;
struct UNIT;

struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_MoveToTarget(D2GameStrc*, D2UnitStrc*, UNIT*, int, int, int, unsigned char, unsigned short);   // 0x00000001403D4A30
// iblis: differs the original passes the whole target pointer here, not an int
static __forceinline int Call_AITACTICS_MoveToTarget(D2GameStrc* a0, UNIT* a1, UNIT* a2, int a3, int a4, int a5, unsigned char a6, unsigned short a7) { return (int)AITACTICS_MoveToTarget((D2GameStrc*)a0, (D2UnitStrc*)a1, a2, a3, a4, a5, (unsigned char)a6, (unsigned short)a7); }

static __forceinline int sub_0000000140CC8380(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, unsigned short nSteps)
{
    return Call_AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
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
struct Object_140EDD030;
struct UNIT;
struct Object_140EDD030
{
    char _unk0x00[0x10];
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline int sub_0000000140CC8380(D2GameStrc* a0, UNIT* a1, UNIT* a2, unsigned short a3) { return dbg_140CC8380::sub_0000000140CC8380((dbg_140CC8380::D2GameStrc*)a0, (dbg_140CC8380::UNIT*)a1, (dbg_140CC8380::UNIT*)a2, (unsigned short)a3); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(void* a0, void* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }

// 0x0000000140467B50
void sub_0000000140467B50(D2GameStrc* pArg1, UNIT* pArg2, Object_140EDD030* pArg3)
{
    UNIT* pLocal1 = pArg3->p10;
    int nLocal2 = pArg3->n20;
    int nLocal3 = pArg3->n24;
    D2SeedStrc* pLocal4 = UNITS_GetSeed(pArg2);
    if (nLocal3 != 0)
    {
        if (sub_0000000140491090(pLocal4, 100) < 80)
        {
            sub_0000000140CC9740(pArg1, pArg2, 4, pLocal1);
            return;
        }
        Call_sub_00000001403D47E0(pArg1, pArg2, 10);
        return;
    }
    if (sub_0000000140491090(pLocal4, 100) < 50)
    {
        sub_0000000140CC8380(pArg1, pArg2, pLocal1, 7);
        return;
    }
    Call_sub_00000001403D47E0(pArg1, pArg2, 10);
}
