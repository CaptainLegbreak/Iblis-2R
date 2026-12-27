// The Debug build's source for this function (Iblis-2R-Debug 0x140626C10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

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
namespace dbg_140AF0030 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0030;
struct UNIT;
struct Object_140AF0030
{
    char _unk0x00[0xE];
    short n0E;                              // 0x0E
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0030* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0030(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef BC_ASSERT
}
namespace dbg_140AF0260 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0260;
struct UNIT;
struct Object_140AF0260
{
    char _unk0x00[0xC];
    short n0C;                              // 0x0C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0260* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int sub_0000000140AF0260(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0260* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0C;
}
#undef BC_ASSERT
}
struct D2SkillsTxt;
struct Object_1401B5340;
struct Object_140626C10;
struct Record_1400C5F30;
struct UNIT;
struct Object_140626C10
{
    int an00[1];                            // 0x00
    char _unk0x04[0xC];
};
struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
    char _unk0x94[0x18];
    int anAC[1];                            // 0xAC
    char _unk0xB0[0xC];
    int nBC;                                // 0xBC
};
struct D2SkillsTxt
{
    char _unk0x00[0x190];
    int an190[1];                           // 0x190
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
struct D2UnitStrc;
void MISSILE_SpawnMissilesInRange(D2UnitStrc*, int const*, int, int, int, int);   // 0x00000001400F5EF0
static __forceinline void Call_MISSILE_SpawnMissilesInRange(void* a0, void* a1, int a2, int a3, int a4, int a5) { MISSILE_SpawnMissilesInRange((D2UnitStrc*)a0, (int const*)a1, a2, a3, a4, a5); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetClassEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
struct D2UnitStrc;
int MISSILE_EvaluateMissileFormula(unsigned char, D2UnitStrc*, D2UnitStrc*, unsigned int, int, int);   // 0x000000014028D750
static __forceinline int Call_MISSILE_EvaluateMissileFormula(unsigned char a0, void* a1, void* a2, int a3, int a4, int a5) { return (int)MISSILE_EvaluateMissileFormula((unsigned char)a0, (D2UnitStrc*)a1, (D2UnitStrc*)a2, (unsigned int)a3, a4, a5); }
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }

// 0x0000000140102920
int MISSILE_CltHitSpawnSubMissiles(UNIT* pArg1, void* pArg2)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30(nLocal1, UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0xDCD));
    if (!pLocal2)
        return 1;
    int nLocal3 = sub_0000000140AF0260(pArg1);
    int nLocal4 = sub_0000000140AF0030(pArg1);
    D2SkillsTxt* pLocal5 = (D2SkillsTxt*)Call_sub_0000000140067390(nLocal1, nLocal3);
    if (!pLocal5)
        return 1;
    int nLocal6 = 0;
    Object_140626C10 tLocal7;
    for (; nLocal6 < 3; ++nLocal6)
    {
        if (pLocal2->an4E[nLocal6] < 0)
            break;
        tLocal7.an00[nLocal6] = pLocal2->an4E[nLocal6];
    }
    if (nLocal6 <= 0)
        return 1;
    int nLocal8 = pLocal2->an90[0];
    if (nLocal8 <= 0)
    {
        int nLocal9 = pLocal5->an190[0];
        Object_1401B5340* pLocal10 = (Object_1401B5340*)Call_sub_0000000140067500(pArg1);
        nLocal8 = sub_000000014028D240(nLocal1, pLocal10, nLocal9, nLocal3, nLocal4);
        nLocal8 = nLocal8 < 1 ? 1 : nLocal8;
    }
    int nLocal11 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0xDEF);
    int nLocal12 = pLocal2->anAC[0];
    void* pLocal13 = Call_sub_0000000140067500(pArg1);
    int nLocal14 = Call_MISSILE_EvaluateMissileFormula(nLocal1, pArg1, pLocal13, nLocal12, nLocal11, nLocal4);
    if (nLocal14 <= 0)
    {
        int nLocal15 = UnitGetClassEx(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0xDF2);
        int nLocal16 = pLocal2->nBC;
        void* pLocal17 = Call_sub_0000000140067500(pArg1);
        nLocal14 = Call_MISSILE_EvaluateMissileFormula(nLocal1, pArg1, pLocal17, nLocal16, nLocal15, nLocal4 - 1);
    }
    Call_MISSILE_SpawnMissilesInRange(pArg1, &tLocal7, nLocal6, nLocal8, nLocal14, pLocal2->an90[1]);
    return 1;
}
