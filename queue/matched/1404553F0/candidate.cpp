// The Debug build's source for this function (Iblis-2R-Debug 0x140EC5730) with the calls the Release build inlines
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

int AITACTICS_MoveToTarget(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, int nPathType, int nTargetX, int nTargetY, unsigned char nFlags, unsigned short nSteps);   // 0x00000001403D4A30
// iblis: differs the debug build's source gives it this prototype

static __forceinline int sub_0000000140CC8380(D2GameStrc* pGame, UNIT* pUnit, UNIT* pTarget, unsigned short nSteps)
{
    return AITACTICS_MoveToTarget(pGame, pUnit, pTarget, 2, 0, 0, 1, nSteps);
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
namespace dbg_140618EF0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};

struct MonsterData;

struct UNIT
{
    char _unk0x00[0x10];
    union
    {
        MonsterData* pMonsterData;
    } uTypeData;                              // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline MonsterData* UnitGetMonsterData(UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != UNIT_MONSTER)
        return nullptr;
    UNIT* ptUnit = hUnit;
    return ptUnit->uTypeData.pMonsterData;
}
#undef BC_ASSERT
}
namespace dbg_140E03C00 {
struct Object_140E03C00;
struct Object_140E03C00
{
    char _unk0x00[0x68];
    int n68;                                // 0x68
};

static __forceinline void* sub_0000000140618EF0(void* a0) { return (void*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline int sub_0000000140E03C00(void* pArg1)
{
    Object_140E03C00* pLocal1 = (Object_140E03C00*)sub_0000000140618EF0(pArg1);
    if (!pLocal1)
        return 1;
    return pLocal1->n68;
}

}
namespace dbg_140E90660 {
static __forceinline int sub_0000000140E03C00(void* a0) { return dbg_140E03C00::sub_0000000140E03C00((void*)a0); }

static __forceinline int sub_0000000140E90660(void* pArg1)
{
    int nLocal1 = sub_0000000140E03C00(pArg1);
    if (nLocal1 == 3 || nLocal1 == 19)
        return 1;
    return 0;
}

}
struct D2GameStrc;
struct D2SeedStrc;
struct Game;
struct Object_140EC5730;
struct Object_140EC5730_1;
struct Object_140EC5730_2;
struct UNIT;
struct Unit;
struct Object_140EC5730_2
{
    char _unk0x00[0x44];
    int n44;                                // 0x44
};
struct Object_140EC5730_1
{
    char _unk0x00[0x90];
    short an90[1];                          // 0x90
    char _unk0x92[0x4];
    short an96[1];                          // 0x96
    char _unk0x98[0x4];
    short an9C[1];                          // 0x9C
};
struct Object_140EC5730
{
    Object_140EC5730_2* p00;                // 0x00
    char _unk0x08[0x8];
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
    Object_140EC5730_1* p28;                // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                      // 0x38
};
struct D2GameStrc
{
    char _unk0x00[0x170];
    int dwGameFrame;                        // 0x170
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
struct D2GameStrc;
struct D2UnitStrc;
void SUNITDMG_KillMonster(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int);   // 0x000000014034E540
static __forceinline void Call_SUNITDMG_KillMonster(D2GameStrc* a0, UNIT* a1, UNIT* a2, int a3) { SUNITDMG_KillMonster((D2GameStrc*)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, a3); }
void EVENT_SetEvent(Game*, Unit*, int, unsigned int, int, int, int);   // 0x00000001402EC310
// iblis: differs the debug build's source gives it this prototype
static __forceinline int sub_0000000140CC8380(D2GameStrc* a0, UNIT* a1, UNIT* a2, unsigned short a3) { return dbg_140CC8380::sub_0000000140CC8380((dbg_140CC8380::D2GameStrc*)a0, (dbg_140CC8380::UNIT*)a1, (dbg_140CC8380::UNIT*)a2, (unsigned short)a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_WalkCloseToUnit(D2GameStrc*, D2UnitStrc*, unsigned char);   // 0x00000001403D5110
static __forceinline int Call_AITACTICS_WalkCloseToUnit(D2GameStrc* a0, UNIT* a1, unsigned char a2) { return (int)AITACTICS_WalkCloseToUnit((D2GameStrc*)a0, (D2UnitStrc*)a1, (unsigned char)a2); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }
static __forceinline int sub_0000000140E90660(void* a0) { return dbg_140E90660::sub_0000000140E90660((void*)a0); }

// 0x00000001404553F0
void sub_00000001404553F0(D2GameStrc* pArg1, UNIT* pArg2, Object_140EC5730* pArg3)
{
    int nLocal1 = pArg3->n20;
    int nLocal2 = pArg3->n24;
    UNIT* pLocal3 = pArg3->p10;
    D2SeedStrc* pLocal4 = UNITS_GetSeed(pArg2);
    Object_140EC5730_1* pLocal5 = pArg3->p28;
    Object_140EC5730_2* pLocal6 = pArg3->p00;
    unsigned char nLocal7 = pArg3->n38;
    if (pLocal6->n44 == 2)
    {
        Call_SUNITDMG_KillMonster(pArg1, pArg2, pLocal3, 1);
        return;
    }
    if (pLocal6->n44 == 0 && (nLocal1 < pLocal5->an96[(unsigned long long)(unsigned int)nLocal7] || sub_0000000140E90660(pArg2)))
    {
        sub_0000000140CC9740(pArg1, pArg2, 8, pLocal3);
        pLocal6->n44 = 1;
        return;
    }
    if (pLocal6->n44 == 1)
    {
        if (nLocal2 == 0)
        {
            if (sub_0000000140491090(pLocal4, 100) < pLocal5->an90[(unsigned long long)(unsigned int)nLocal7])
            {
                sub_0000000140CC8380(pArg1, pArg2, pLocal3, 0);
                return;
            }
            else
            {
                Call_AITACTICS_WalkCloseToUnit(pArg1, pArg2, 8);
                return;
            }
        }
        else
        {
            sub_0000000140CC9740(pArg1, pArg2, 8, pLocal3);
            EVENT_SetEvent((Game*)pArg1, (Unit*)pArg2, 0, pArg1->dwGameFrame + 1, 0, 0, 0);
            pLocal6->n44 = 2;
            return;
        }
    }
    Call_sub_00000001403D47E0(pArg1, pArg2, pLocal5->an9C[(unsigned long long)(unsigned int)nLocal7]);
}
