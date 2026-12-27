// The Debug build's source for this function (Iblis-2R-Debug 0x140AF6300) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_140914E10 {
struct StatList;
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short);   // 0x000000014020E3E0
static __forceinline int Call_STATLIST_SetStatValue(unsigned char a0, void* a1, int a2, int a3, unsigned short a4) { return (int)STATLIST_SetStatValue((unsigned char)a0, (StatList*)a1, a2, a3, (unsigned short)a4); }

static __forceinline void StatListSetStat(unsigned char nArg1, void* pArg2, int nArg3, int nArg4, unsigned short nArg5)
{
    if (!pArg2)
        return;
    Call_STATLIST_SetStatValue(nArg1, pArg2, nArg3, nArg4, nArg5);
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
namespace dbg_1409F3D30 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x8];
    int dwUnitId;                           // +0x08
};

#define DebugTrace(...) ((void)0)

static __forceinline int UnitGetIdEx(UNIT* hUnit, const char* szFile, int nLine)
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
namespace dbg_140AEFDC0 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AEFDC0;
struct UNIT;
struct Object_140AEFDC0
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AEFDC0* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AEFDC0(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AEFDC0* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n1C;
}
#undef BC_ASSERT
}
namespace dbg_140AEFE90 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AEFE90;
struct UNIT;
struct Object_140AEFE90
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AEFE90* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void sub_0000000140AEFE90(UNIT* hMissile, int nArg2)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return;
    UNIT* pLocal1 = hMissile;
    Object_140AEFE90* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return;
    ptMissileData->n1C = nArg2;
}
#undef BC_ASSERT
}
#define BC_ASSERT(...) ((void)0)
struct UNIT;

static __forceinline void StatListSetStat(unsigned char a0, void* a1, int a2, int a3, unsigned short a4) { dbg_140914E10::StatListSetStat((unsigned char)a0, (void*)a1, a2, a3, (unsigned short)a4); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int sub_0000000140AEFDC0(UNIT* a0) { return dbg_140AEFDC0::sub_0000000140AEFDC0((dbg_140AEFDC0::UNIT*)a0); }
static __forceinline void sub_0000000140AEFE90(UNIT* a0, int a1) { dbg_140AEFE90::sub_0000000140AEFE90((dbg_140AEFE90::UNIT*)a0, a1); }

// 0x0000000140295740
void sub_0000000140295740(void* pArg1, UNIT* hMissile)
{
    BC_ASSERT(hMissile != nullptr);
    if (hMissile)
    {
        unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)hMissile);
        StatListSetStat(nLocal1, pArg1, 354, UnitGetIdEx(hMissile, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Units\\Missile.cpp", 0x1017), 0);
        StatListSetStat(nLocal1, pArg1, 353, UnitGetType(hMissile), 0);
        sub_0000000140AEFE90(hMissile, sub_0000000140AEFDC0(hMissile) | 8);
    }
}
