#include <stdarg.h>
// The Debug build's source for this function (Iblis-2R-Debug 0x1403A00E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstdarg>
#include "D2Assert.h"
#define D2HALT_() ((void)0)
namespace dbg_140367E00 {
extern int g_PlayerIndex;   // 0x0000000141DD2314

static __forceinline int sub_0000000140367E00()
{
    return g_PlayerIndex;
}

}
namespace dbg_140511370 {
struct Object_140511FB0;
struct Object_140511370;
struct Object_140511370
{
    char _unk0x00[0x8];
    int n08;                            // 0x08
    char _unk0x0C[0x10];
    int n1C;                            // 0x1C
    char _unk0x20[0x10];
    void* p30;                          // 0x30
};

extern Object_140511FB0* g_0000000141DEAAD0;   // 0x0000000141DEAAD0
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline int sub_0000000140511370(int nArg1)
{
    Object_140511370* pLocal1 = (Object_140511370*)g_0000000141DEAAD0;
    while (pLocal1)
    {
        if (pLocal1->n08 == nArg1)
        {
            return pLocal1->n1C;
        }
        pLocal1 = (Object_140511370*)pLocal1->p30;
    }
    return 0;
}

}
namespace dbg_14090D300 {
struct ROOM;
struct Room;

static __forceinline int DungeonTestRoomTown(Room* pArg1)
{
    if (!pArg1)
        return 0;
    // room -> room ex -> level -> id
    struct L { char a[0x1F8]; int nId; }; struct E { char a[0x90]; L* pLevel; }; struct R { char a[0x18]; E* pEx; };
    switch (((R*)pArg1)->pEx->pLevel->nId)
    {
    case 1:
    case 40:
    case 75:
    case 103:
    case 109:
        return 1;
    }
    return 0;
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
    BC_ASSERT(hUnit);
    if (!hUnit)
        return 0;
    D2StatListExStrc* ptList = UNITS_GetStatListEx(hUnit);
    if (!ptList)
        return 0;
    ItemStatCostTxt* ptData = Call_sub_00000001400DD5D0((GameVersion)(!hUnit ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)hUnit)->nDataSet), nStat);
    BC_ASSERT(ptData);
    if (!ptData)
        return 0;
    int nStatAndLayer = (nStat << 16) + (nLayer & 0xFFFF);
    return Call_sub_000000014020BB70(ptList, nStatAndLayer, ptData);
}
#undef BC_ASSERT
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
namespace dbg_1409F4750 {
static __forceinline void* sub_00000001409F3900(void* a0, void* a1) { return (void*)(unsigned long long)dbg_1409F3900::UnitTestFlag((dbg_1409F3900::UNIT*)a0, (unsigned int)(unsigned long long)a1); }

static __forceinline void* sub_00000001409F4750(void* pArg1)
{
    return sub_00000001409F3900(pArg1, (void*)4);
}

}
struct ROOM;
struct Room;
struct UNIT;

static __forceinline int sub_0000000140367E00() { return dbg_140367E00::sub_0000000140367E00(); }
struct Unit;
Unit* sub_000000014006B290(unsigned int);   // 0x000000014006B290
static __forceinline UNIT* Call_sub_000000014006B290(int a0) { return (UNIT*)sub_000000014006B290((unsigned int)a0); }
struct D2UnitStrc;
int sub_000000014006D0B0(D2UnitStrc*, D2UnitStrc*, int);   // 0x000000014006D0B0
static __forceinline int Call_sub_000000014006D0B0(void* a0, void* a1, int a2) { return (int)sub_000000014006D0B0((D2UnitStrc*)a0, (D2UnitStrc*)a1, a2); }
static __forceinline int sub_0000000140511370(int a0) { return dbg_140511370::sub_0000000140511370(a0); }
static __forceinline int DungeonTestRoomTown(Room* a0) { return dbg_14090D300::DungeonTestRoomTown((dbg_14090D300::Room*)a0); }
static __forceinline int StatsGetCurrentStat(UNIT* a0, int a1, unsigned short a2) { return dbg_140912380::StatsGetCurrentStat((dbg_140912380::UNIT*)a0, a1, (unsigned short)a2); }
struct Unit;
int STATLIST_GetMaxLifeFromUnit(Unit*);   // 0x000000014020FA50
static __forceinline int Call_STATLIST_GetMaxLifeFromUnit(UNIT* a0) { return (int)STATLIST_GetMaxLifeFromUnit((Unit*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_00000001409F4750(void* a0) { return (int)(unsigned long long)dbg_1409F4750::sub_00000001409F4750((void*)a0); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }

// 0x000000014006E360
int sub_000000014006E360(UNIT* pArg1)
{
    UNIT* pLocal1 = Call_sub_000000014006B290(sub_0000000140367E00());
    bool bLocal2 = sub_00000001409F4750(pArg1) && Call_sub_000000014006D0B0(pLocal1, pArg1, -1) && !DungeonTestRoomTown((Room*)Call_UNITS_GetRoom(pLocal1));
    int nLocal3 = sub_0000000140511370(UnitGetIdEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 0x1035));
    if (!bLocal2 && nLocal3 > 0)
        return nLocal3;
    int nLocal4 = Call_STATLIST_GetMaxLifeFromUnit(pArg1);
    if (nLocal4 != 0)
    {
        if (pLocal1 != pArg1)
            nLocal4 = 0x8000;
        int nLocal5 = StatsGetCurrentStat(pArg1, 6, 0);
        return nLocal5 * 100 / nLocal4;
    }
    return 0;
}
