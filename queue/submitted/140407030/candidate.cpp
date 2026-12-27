// The Debug build's source for this function (Iblis-2R-Debug 0x140DE3C20) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
// iblis: std:c++17
#include "D2Assert.h"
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
namespace dbg_140A80620 {
struct MonsterData
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlag;               // 0x1A
};

struct UNIT;

static __forceinline MonsterData* UnitGetMonsterData(UNIT* a0) { return (MonsterData*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline bool MonsterUniqueTestFlag(UNIT* hMonster, unsigned short wFlag)
{
    MonsterData* ptMonsterData = UnitGetMonsterData(hMonster);
    if (!ptMonsterData)
        return false;
    if (ptMonsterData->nTypeFlag & wFlag)
        return true;
    return false;
}

}
namespace dbg_1409F3E10 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4];
    int dwClassId;                           // +0x04
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetClassEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140A80850 {
struct MonsterData
{
    char _unk0x00[0x2A];
    short wBossHcIdx;                       // 0x2A
};

struct UNIT;

static __forceinline MonsterData* UnitGetMonsterData(UNIT* a0) { return (MonsterData*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline int MonsterGetBossHcIdx(UNIT* hMonster)
{
    MonsterData* ptMonsterData = UnitGetMonsterData(hMonster);
    if (!ptMonsterData)
        return -1;
    return (unsigned short)ptMonsterData->wBossHcIdx;
}

}
namespace dbg_140A8FA20 {
struct UNIT;

static __forceinline unsigned char UNITS_GetDataSet(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UNITS_GetUnitClassId(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline bool sub_0000000140A80620(void* a0, unsigned short a1) { return dbg_140A80620::MonsterUniqueTestFlag((dbg_140A80620::UNIT*)a0, (unsigned short)a1); }
static __forceinline short sub_0000000140A80850(void* a0) { return (short)dbg_140A80850::MonsterGetBossHcIdx((dbg_140A80850::UNIT*)a0); }
struct MonStatsRecord_140273F80;
MonStatsRecord_140273F80* sub_0000000140273F80(unsigned char, short);   // 0x0000000140273F80
static __forceinline void* Call_sub_0000000140273F80(unsigned char a0, short a1) { return (void*)sub_0000000140273F80((unsigned char)a0, a1); }
struct MonStatsRecord_140273F80;
MonStatsRecord_140273F80* sub_0000000140274000(unsigned char, int);   // 0x0000000140274000
static __forceinline void* Call_sub_0000000140274000(unsigned char a0, int a1) { return (void*)sub_0000000140274000((unsigned char)a0, a1); }

static __forceinline void* sub_0000000140A8FA20(void* pArg1)
{
    if (!pArg1 || UnitGetType((UNIT*)pArg1) != 1)
        return nullptr;
    if (sub_0000000140A80620(pArg1, 2))
        return Call_sub_0000000140274000(UNITS_GetDataSet((UNIT const*)pArg1), sub_0000000140A80850(pArg1));
    else
        return Call_sub_0000000140273F80(UNITS_GetDataSet((UNIT const*)pArg1), UNITS_GetUnitClassId((UNIT*)pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\MonsterTbls.cpp", 0xD0D));
}

}
namespace dbg_140ADCFD0 {
enum class Byte : unsigned char {};
struct Object_140ADCFD0;
struct UNIT;
struct Object_140ADCFD0
{
    char _unk0x00[0xC];
    int n0C;                                // 0x0C
};

static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct Record_14026DE80;
Record_14026DE80* sub_000000014026DE80(unsigned char, int, int);   // 0x000000014026DE80
static __forceinline void* Call_sub_000000014026DE80(unsigned char a0, int a1, int a2) { return (void*)sub_000000014026DE80((unsigned char)a0, a1, a2); }

static __forceinline unsigned int MONSTERS_GetHirelingAct(UNIT* pArg1)
{
    if (UnitGetType(pArg1) != 1)
        return 0;
    int nLocal1 = UnitGetClassEx(pArg1, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 778);
    int nLocal2;
    if (Byte(UnitGetGameVersion((UNIT const*)pArg1)) != Byte(1))
        nLocal2 = 1;
    else
        nLocal2 = 0;
    unsigned char nLocal3 = UnitGetGameVersion((UNIT const*)pArg1);
    Object_140ADCFD0* pLocal4 = (Object_140ADCFD0*)Call_sub_000000014026DE80(nLocal3, nLocal2, nLocal1);
    if (pLocal4)
        return pLocal4->n0C;
    return 0;
}

}
struct Object_140DE3C20;
struct Object_140DE3C20_1;
struct UNIT;
struct Object_140DE3C20_1
{
    char _unk0x00[0x40];
    int n40;                                // 0x40
};
struct Object_140DE3C20
{
    char _unk0x00[0xA0];
    short nA0;                              // 0xA0
};

static __forceinline int sub_0000000140573F50(unsigned char a0) { return dbg_140573F50::DataTablesGetNumStates((unsigned char)a0); }
struct D2UnitStrc;
int STATLIST_GetUnitAlignment(D2UnitStrc*);   // 0x000000014020F240
static __forceinline int Call_STATLIST_GetUnitAlignment(UNIT* a0) { return (int)STATLIST_GetUnitAlignment((D2UnitStrc*)a0); }
static __forceinline unsigned char UNITS_GetDataSet(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct D2UnitStrc;
bool sub_000000014023D130(D2UnitStrc*, bool, bool, bool, bool);   // 0x000000014023D130
static __forceinline bool Call_sub_000000014023D130(void* a0, unsigned char a1, unsigned char a2, unsigned char a3, unsigned char a4) { return (bool)sub_000000014023D130((D2UnitStrc*)a0, (bool)a1, (bool)a2, (bool)a3, (bool)a4); }
static __forceinline bool sub_0000000140A80620(void* a0, unsigned short a1) { return dbg_140A80620::MonsterUniqueTestFlag((dbg_140A80620::UNIT*)a0, (unsigned short)a1); }
static __forceinline void* sub_0000000140A8FA20(void* a0) { return (void*)dbg_140A8FA20::sub_0000000140A8FA20((void*)a0); }
static __forceinline unsigned int MONSTERS_GetHirelingAct(UNIT* a0) { return (unsigned int)dbg_140ADCFD0::MONSTERS_GetHirelingAct((dbg_140ADCFD0::UNIT*)a0); }

// 0x0000000140407030
unsigned char sub_0000000140407030(UNIT* pArg1, UNIT* pArg2, Object_140DE3C20* pArg3)
{
    if (!pArg3)
        return 0;
    if (pArg3->nA0 < 0 || pArg3->nA0 >= sub_0000000140573F50(UNITS_GetDataSet((UNIT const*)pArg1)))
        return 0;
    if (UnitGetType(pArg2) != 1 || Call_STATLIST_GetUnitAlignment(pArg2))
        return 0;
    if (sub_0000000140A80620(pArg2, 0x600))
        return 0;
    Object_140DE3C20_1* pLocal1 = (Object_140DE3C20_1*)sub_0000000140A8FA20(pArg2);
    if (!pLocal1 || pLocal1->n40 == -1)
        return 0;
    if (MONSTERS_GetHirelingAct(pArg2))
        return 0;
    if (!Call_sub_000000014023D130(pArg2, 1, 0, 0, 0))
        return 0;
    return 1;
}
