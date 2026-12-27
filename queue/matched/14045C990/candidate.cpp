#include "D2Assert.h"
// The body of a function this one calls: the release was linked with it known, so its registers are known too.
namespace Known_14038CB80
{

typedef unsigned char uint8_t;

extern "C" void* __cdecl memset(void* pDest, int nValue, size_t nSize);

struct Record_1400670E0;

struct Linked_140067150
{
    char unk0x000[0x104];
    unsigned char aFlags[0x24];             // 0x104
};

struct Holder_14038CB80
{
    char unk0x00[0x18];
    void* pCurrent;                         // 0x18
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char unk0x008[0x100 - 0x008];
    Holder_14038CB80* pHolder;              // 0x100
    char unk0x108[0x12C - 0x108];
    int dwOwnerGUID;                        // 0x12C
    char unk0x130[0x1BD - 0x130];
    uint8_t tableIndex;                     // 0x1BD
};

struct SlotRule_14038CB80
{
    int bAlways;                            // 0x00
    int bNever;                             // 0x04
    int bByFlag;                            // 0x08
};

struct ModeChange
{
    int nSlot;                              // 0x00
    int nValue;                             // 0x04
    D2UnitStrc* pUnit;                      // 0x08
    char unk0x10[0x21 - 0x10];
    uint8_t nState;                         // 0x21
    char unk0x22[0x29 - 0x22];
    uint8_t bDone;                          // 0x29
    char unk0x2A[0x30 - 0x2A];
};

extern SlotRule_14038CB80 g_0000000141646380[];   // 0x0000000141646380
extern int g_dwBitMasks[];   // 0x0000000141578EC0

Record_1400670E0* sub_00000001400670E0(uint8_t nVersion, int nId);   // 0x00000001400670E0
Linked_140067150* sub_0000000140067150(uint8_t nVersion, int nIndex);   // 0x0000000140067150

inline int HasClassFlag_14038CB80(D2UnitStrc* pUnit, int nFlag)
{
    Linked_140067150* pLinked = sub_0000000140067150(pUnit->tableIndex, pUnit->dwClassId);
    if (!pLinked)
        return 0;
    return pLinked->aFlags[nFlag >> 3] & g_dwBitMasks[nFlag & 7];
}

// Starts the state of one of a unit's 16 slots: clears it, then marks it 101 when the slot's rule says it is
// always on, or when the rule goes by the unit's class flags and the class has that slot's flag set; else 100.
// 0x000000014038CB80
static __declspec(noinline) void sub_000000014038CB80(D2UnitStrc* pUnit, int nSlot, ModeChange* pState)
{
    D2_ASSERT(nSlot < 16);
    D2_ASSERT(pState);
    D2_ASSERT(pUnit);

    if (pUnit->pHolder)
        pUnit->pHolder->pCurrent = nullptr;
    pUnit->dwOwnerGUID = -1;

    memset(pState, 0, sizeof(*pState));
    pState->nSlot = nSlot;
    pState->pUnit = pUnit;

    sub_00000001400670E0(pUnit->tableIndex, (short)pUnit->dwClassId);

    int nState = 100;
    if (g_0000000141646380[nSlot].bAlways
        || !g_0000000141646380[nSlot].bNever && g_0000000141646380[nSlot].bByFlag && HasClassFlag_14038CB80(pUnit, nSlot))
    {
        nState = 101;
    }
    pState->nState = nState;
    pState->bDone = 0;
}

template<class A0, class A1, class A2> __forceinline void Call(A0&& a0, A1&& a1, A2&& a2)
{
    sub_000000014038CB80((D2UnitStrc*)a0, (int)a1, (ModeChange*)a2);
}
}
// The Debug build's source for this function (Iblis-2R-Debug 0x140ECC420) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17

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

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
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
namespace dbg_140CC8BA0 {
struct D2GameStrc;
struct UNIT;

static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }
struct D2GameStrc;
struct D2UnitStrc;
int AITACTICS_MoveToTarget(D2GameStrc*, D2UnitStrc*, void*, int, int, int, unsigned char, unsigned short);   // 0x00000001403D4A30
// iblis: differs the debug build's source gives it this prototype
static __forceinline int Call_AITACTICS_MoveToTarget(D2GameStrc* a0, UNIT* a1, void* a2, int a3, int a4, int a5, unsigned char a6, unsigned short a7) { return (int)AITACTICS_MoveToTarget((D2GameStrc*)a0, (D2UnitStrc*)a1, (void*)a2, a3, a4, a5, (unsigned char)a6, (unsigned short)a7); }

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
static __forceinline void Ask_sub_000000014038CB80(D2UnitStrc* a0, int a1, ModeChange* a2) { ::Known_14038CB80::Call(a0, a1, a2); }
static __forceinline void Call_sub_000000014038CB80(UNIT* a0, int a1, D2MonsterModeEvent* a2) { Ask_sub_000000014038CB80((D2UnitStrc*)a0, a1, (ModeChange*)a2); }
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
struct Object_140ECC420;
struct Object_140ECC420_1;
struct UNIT;
struct Object_140ECC420_1
{
    char _unk0x00[0x90];
    short an90[1];                          // 0x90
    char _unk0x92[0x4];
    short an96[1];                          // 0x96
    char _unk0x98[0x4];
    short an9C[1];                          // 0x9C
    char _unk0x9E[0x4];
    short anA2[1];                          // 0xA2
};
struct Object_140ECC420
{
    char _unk0x00[0x10];
    UNIT* p10;                              // 0x10
    char _unk0x18[0xC];
    int n24;                                // 0x24
    Object_140ECC420_1* p28;                // 0x28
    char _unk0x30[0x8];
    unsigned char n38;                      // 0x38
};

static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline int sub_0000000140CC8BA0(void* a0, void* a1, void* a2, unsigned short a3) { return dbg_140CC8BA0::sub_0000000140CC8BA0((void*)a0, (void*)a1, (void*)a2, (unsigned short)a3); }
static __forceinline void sub_0000000140CC9740(D2GameStrc* a0, UNIT* a1, int a2, UNIT* a3) { dbg_140CC9740::sub_0000000140CC9740((dbg_140CC9740::D2GameStrc*)a0, (dbg_140CC9740::UNIT*)a1, a2, (dbg_140CC9740::UNIT*)a3); }
struct D2GameStrc;
struct D2UnitStrc;
void sub_00000001403D47E0(D2GameStrc*, D2UnitStrc*, int);   // 0x00000001403D47E0
static __forceinline void Call_sub_00000001403D47E0(D2GameStrc* a0, UNIT* a1, int a2) { sub_00000001403D47E0((D2GameStrc*)a0, (D2UnitStrc*)a1, a2); }

// 0x000000014045C990
void sub_000000014045C990(D2GameStrc* pArg1, UNIT* pArg2, Object_140ECC420* pArg3)
{
    int nLocal1 = pArg3->n24;
    UNIT* pLocal2 = pArg3->p10;
    D2SeedStrc* pLocal3 = UNITS_GetSeed(pArg2);
    Object_140ECC420_1* pLocal4 = pArg3->p28;
    unsigned char nLocal5 = pArg3->n38;
    if (nLocal1 != 0)
    {
        if (sub_0000000140491090(pLocal3, 100) < pLocal4->an90[(unsigned long long)(unsigned int)nLocal5])
        {
            sub_0000000140CC9740(pArg1, pArg2, 4, pLocal2);
            return;
        }
        Call_sub_00000001403D47E0(pArg1, pArg2, pLocal4->an96[(unsigned long long)(unsigned int)nLocal5]);
        return;
    }
    if (sub_0000000140491090(pLocal3, 100) < pLocal4->an9C[(unsigned long long)(unsigned int)nLocal5])
    {
        sub_0000000140CC8BA0(pArg1, pArg2, pLocal2, 7);
        return;
    }
    Call_sub_00000001403D47E0(pArg1, pArg2, pLocal4->anA2[(unsigned long long)(unsigned int)nLocal5]);
}
