// The Debug build's source for this function (Iblis-2R-Debug 0x140CC0E60) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include <assert.h>
#include "D2Assert.h"
namespace dbg_14049F0B0 {
#define BC_ASSERT(...) ((void)0)
struct Object_14049F0B0;
struct Object_14049F0B0
{
    char _unk0x00[0xF0];
    unsigned char anF0[1];                  // 0xF0
};

static const int g_dwBitMasks[32] = {0x1, 0x2, 0x4, 0x8, 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x400, 0x800, 0x1000, 0x2000, 0x4000, 0x8000, 0x10000, 0x20000, 0x40000, 0x80000, 0x100000, 0x200000, 0x400000, 0x800000, 0x1000000, 0x2000000, 0x4000000, 0x8000000, 0x10000000, 0x20000000, 0x40000000, (int)0x80000000};   // 0x0000000141578EC0
struct MonsterStats;
MonsterStats* sub_0000000140067150(unsigned char, int);   // 0x0000000140067150
static __forceinline void* Call_sub_0000000140067150(unsigned char a0, int a1) { return (void*)sub_0000000140067150((unsigned char)a0, a1); }

static __forceinline int sub_000000014049F0B0(unsigned char nArg1, int nArg2, int nArg3)
{
    Object_14049F0B0* ptStatsEx = (Object_14049F0B0*)Call_sub_0000000140067150(nArg1, nArg2);
    BC_ASSERT(ptStatsEx);
    if (!ptStatsEx)
        return 0;
    return ptStatsEx->anF0[nArg3 >> 3] & ((unsigned int*)g_dwBitMasks)[nArg3 & 7];
}
#undef BC_ASSERT
}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline unsigned int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
{
    if (!hUnit)
    {
        DebugTrace("UnitGetClass() called with nullptr Unit from FILE:%s  LINE:%d\n", szFile, nLine);
    BC_ASSERT(hUnit);
        return -1;
    }
    return hUnit->dwClassId;
}
#undef BC_ASSERT
#undef DebugTrace
}
namespace dbg_1409F3900 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x124];
    unsigned int dwFlags;                   // 0x124
};

static __forceinline int UnitTestFlag(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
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
namespace dbg_1409F3EF0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0xC];
    int dwAnimMode;                          // +0x0C
};

static __forceinline unsigned int UnitGetMode(const UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    return hUnit->dwAnimMode;
}
#undef BC_ASSERT
}
namespace dbg_1409F67C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline int sub_00000001409F3900(void* a0, int a1) { return dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline unsigned int UNITS_GetUnitMode(UNIT const* a0) { return (unsigned int)dbg_1409F3EF0::UnitGetMode((const dbg_1409F3EF0::UNIT*)a0); }

static __forceinline int UnitIsDead(UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 1;
    if (sub_00000001409F3900(hUnit, 0x10000))
        return 1;
    switch (UnitGetType(hUnit))
    {
    case 1:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 12:
            return 1;
        }
        return 0;
    case 0:
        switch ((int)UNITS_GetUnitMode((UNIT const*)hUnit))
        {
        case 0:
        case 17:
            return 1;
        }
        return 0;
    }
    if (sub_00000001409F3980(hUnit, 0x4000000))
        return 1;
    return 0;
}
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
    BC_ASSERT(hUnit);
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
struct Object_140C9ED20;
struct Object_140CC0E60;
struct UNIT;
struct Object_140CC0E60
{
    char _unk0x00[0x3C];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
};
struct Object_140C9ED20
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
};

static __forceinline int sub_000000014049F0B0(unsigned char a0, int a1, int a2) { return dbg_14049F0B0::sub_000000014049F0B0((unsigned char)a0, a1, a2); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int UnitIsDead(UNIT* a0) { return dbg_1409F67C0::UnitIsDead((dbg_1409F67C0::UNIT*)a0); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }
struct D2UnitStrc;
void sub_00000001403D5630(void*, void*, D2UnitStrc*, unsigned char, unsigned short);   // 0x00000001403D5630
static __forceinline void Call_sub_00000001403D5630(void* a0, void* a1, UNIT* a2, unsigned char a3, unsigned short a4) { sub_00000001403D5630((void*)a0, (void*)a1, (D2UnitStrc*)a2, (unsigned char)a3, (unsigned short)a4); }
static __forceinline int sub_0000000140CC88D0(void* a0, UNIT* a1, UNIT* a2, unsigned char a3, int a4) { return dbg_140CC88D0::sub_0000000140CC88D0((void*)a0, (dbg_140CC88D0::UNIT*)a1, (dbg_140CC88D0::UNIT*)a2, (unsigned char)a3, a4); }
static __forceinline void sub_0000000140CC9B00(UNIT* a0, int a1, int a2, unsigned char a3) { dbg_140CC9B00::sub_0000000140CC9B00((dbg_140CC9B00::UNIT*)a0, a1, a2, (unsigned char)a3); }
struct Unit;
int sub_00000001403BACE0(Unit*, Unit*);   // 0x00000001403BACE0
static __forceinline int Call_sub_00000001403BACE0(UNIT* a0, UNIT* a1) { return (int)sub_00000001403BACE0((Unit*)a0, (Unit*)a1); }

// 0x00000001403F62A0
int D2GAME_AICORE_MinionLeash(Object_140C9ED20* pArg1, UNIT* pArg2, Object_140CC0E60** pArg3)
{
    Object_140CC0E60* pLocal1 = *pArg3;
    if (pLocal1->n3C != -1)
    {
        int nLocal2;
        unsigned char nLocal3;
        if (!(nLocal2 = UnitGetClassEx(pArg2, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Game\\src\\Ai\\AiThink.cpp", 679), (nLocal3 = pArg1->n106, sub_000000014049F0B0(nLocal3, nLocal2, 2))))
        {
            pLocal1->n3C = -1;
            return 0;
        }
        UNIT* pLocal4 = (UNIT*)Call_sub_000000014032BC80(pArg1, pLocal1->n40, pLocal1->n3C);
        if (!pLocal4)
        {
            pLocal1->n3C = -1;
            return 0;
        }
        if (UnitIsDead(pLocal4))
        {
            pLocal1->n3C = -1;
            return 0;
        }
        int nLocal5 = Call_sub_00000001403BACE0(pArg2, pLocal4);
        if (nLocal5 <= 1 && pLocal1->n40 == 0)
        {
            if (sub_0000000140CC88D0(pArg1, pArg2, pLocal4, 19, 1))
                return 1;
            Call_sub_00000001403D5630(pArg1, pArg2, pLocal4, 19, 0);
            return 1;
        }
        if (nLocal5 > 20)
        {
            sub_0000000140CC9B00(pArg2, 7, 0, 40);
            Call_sub_00000001403D5630(pArg1, pArg2, pLocal4, 19, 0);
            return 1;
        }
    }
    return 0;
}
