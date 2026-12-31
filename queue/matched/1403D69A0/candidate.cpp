// The Debug build's source for this function (Iblis-2R-Debug 0x140CAB2E0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140A80670 {
struct MonsterData
{
    char _unk0x00[0x1A];
    unsigned short nTypeFlag;               // 0x1A
};

struct UNIT;

static __forceinline MonsterData* UnitGetMonsterData(UNIT* a0) { return (MonsterData*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline void MonsterUniqueSetFlag(UNIT* hMonster, unsigned short wFlag, bool bSet)
{
    MonsterData* ptMonsterData = UnitGetMonsterData(hMonster);
    if (!ptMonsterData)
        return;
    if (bSet)
        ptMonsterData->nTypeFlag |= wFlag;
    else
        ptMonsterData->nTypeFlag &= ~wFlag;
}

}
namespace dbg_140D89DA0 {
struct D2MonsterRegionStrc;
struct D2MonsterRegionListStrc { D2MonsterRegionStrc* apRegions[1]; };
static __forceinline D2MonsterRegionStrc* sub_0000000140D89DA0(D2MonsterRegionListStrc* pList, int nLevelId)
{
    return pList->apRegions[nLevelId];
}

}
namespace dbg_140E03B80 {
struct Object_140E03B80;
struct Object_140E03B80
{
    char _unk0x00[0x6C];
    int n6C;                                // 0x6C
};

static __forceinline void* sub_0000000140618EF0(void* a0) { return (void*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline int sub_0000000140E03B80(void* pArg1)
{
    Object_140E03B80* pLocal1 = (Object_140E03B80*)sub_0000000140618EF0(pArg1);
    if (!pLocal1)
        return 0;
    return pLocal1->n6C;
}

}
namespace dbg_140E03C40 {
struct MonsterData
{
    char _unk0x00[0x70];
    unsigned short wSummonerFlag;           // 0x70
};

struct UNIT;

static __forceinline MonsterData* UnitGetMonsterData(UNIT* a0) { return (MonsterData*)dbg_140618EF0::UnitGetMonsterData((dbg_140618EF0::UNIT*)a0); }

static __forceinline int MonsterTestSummonerFlag(UNIT* hMonster, unsigned short wFlag)
{
    MonsterData* ptMonsterData = UnitGetMonsterData(hMonster);
    if (!ptMonsterData)
        return 0;
    if (ptMonsterData->wSummonerFlag & wFlag)
        return 1;
    return 0;
}

}
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MONSTER = 1,
};
struct D2MonsterRegionListStrc;
struct D2MonsterRegionStrc;
struct Object_140CAB2E0;
struct UNIT;
struct Object_140CAB2E0
{
    char _unk0x00[0x1D0];
    unsigned char n1D8;                     // 0x1D8
};
struct D2MonsterRegionStrc
{
    char _unk0x00[0x2C8];
    int n2C8;                               // 0x2C8
};

struct D2UnitStrc;
int STATLIST_GetUnitAlignment(D2UnitStrc*);   // 0x000000014020F240
static __forceinline int Call_STATLIST_GetUnitAlignment(UNIT* a0) { return (int)STATLIST_GetUnitAlignment((D2UnitStrc*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline bool sub_0000000140A80620(void* a0, unsigned short a1) { return dbg_140A80620::MonsterUniqueTestFlag((dbg_140A80620::UNIT*)a0, (unsigned short)a1); }
static __forceinline void sub_0000000140A80670(void* a0, unsigned short a1, unsigned char a2) { dbg_140A80670::MonsterUniqueSetFlag((dbg_140A80670::UNIT*)a0, (unsigned short)a1, (bool)a2); }
static __forceinline D2MonsterRegionStrc* sub_0000000140D89DA0(D2MonsterRegionListStrc* a0, int a1) { return (D2MonsterRegionStrc*)dbg_140D89DA0::sub_0000000140D89DA0((dbg_140D89DA0::D2MonsterRegionListStrc*)a0, a1); }
static __forceinline int sub_0000000140E03B80(void* a0) { return dbg_140E03B80::sub_0000000140E03B80((void*)a0); }
static __forceinline int sub_0000000140E03C40(UNIT* a0, unsigned short a1) { return dbg_140E03C40::MonsterTestSummonerFlag((dbg_140E03C40::UNIT*)a0, (unsigned short)a1); }

// 0x00000001403D69A0
void sub_00000001403D69A0(Object_140CAB2E0* pArg1, UNIT* hUnit)
{
    BC_ASSERT(hUnit && UnitGetType(hUnit) == UNIT_MONSTER);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return;
    if (!sub_0000000140E03C40(hUnit, 2))
    {
        D2MonsterRegionStrc* pLocal1 = sub_0000000140D89DA0((D2MonsterRegionListStrc*)(&pArg1->n1D8), sub_0000000140E03B80(hUnit));
        if (pLocal1 && !sub_0000000140A80620(hUnit, 8) && Call_STATLIST_GetUnitAlignment(hUnit) != 2)
            ++pLocal1->n2C8;
    }
    sub_0000000140A80670(hUnit, 8, 1);
}
