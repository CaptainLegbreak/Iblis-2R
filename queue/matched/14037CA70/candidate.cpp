// The Debug build's source for this function (Iblis-2R-Debug 0x140E684D0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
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
namespace dbg_140ADBD30 {
#define BC_ASSERT(...) ((void)0)
struct Object_140ADBD30;
struct UNIT;
struct Object_140ADBD30
{
    char _unk0x00[0x3C];
    unsigned char an3C[1];                  // 0x3C
};

struct Record_1400670E0;
Record_1400670E0* sub_00000001400670E0(unsigned char, int);   // 0x00000001400670E0
static __forceinline void* Call_sub_00000001400670E0(unsigned char a0, int a1) { return (void*)sub_00000001400670E0((unsigned char)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline int UnitGetClassEx(void* a0, void* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }

static __forceinline int sub_0000000140ADBD30(Object_140ADBD30* pArg1, UNIT* hUnit)
{
    BC_ASSERT(hUnit);
    if (!hUnit || UnitGetType(hUnit) != 1)
        return 0;
    if (!pArg1)
    {
        int nLocal1 = UnitGetClassEx(hUnit, (void*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Monsters\\Monsters.cpp", 336);
        unsigned char nLocal2 = UnitGetGameVersion((UNIT const*)hUnit);
        pArg1 = (Object_140ADBD30*)Call_sub_00000001400670E0(nLocal2, nLocal1);
        if (!pArg1)
            return 0;
    }
    return pArg1->an3C[0] & 64;
}
#undef BC_ASSERT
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
struct D2CurseStrc;
struct Object_140ADBD30;
struct Object_140E684D0;
struct UNIT;
struct Object_140E684D0
{
    char _unk0x00[0x106];
    unsigned char n106;                     // 0x106
};
struct D2CurseStrc
{
    void* p00;                              // 0x00
    UNIT* p08;                              // 0x08
    int n10;                                // 0x10
    int n14;                                // 0x14
    int n18;                                // 0x18
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    int n24;                                // 0x24
    void* _unk0x28[1];
};

struct D2UnitStrc;
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*, int, unsigned short);   // 0x000000014020E7C0
static __forceinline int Call_STATLIST_UnitGetItemStatOrSkillStatValue(void* a0, int a1, unsigned short a2) { return (int)STATLIST_UnitGetItemStatOrSkillStatValue((D2UnitStrc*)a0, a1, (unsigned short)a2); }
struct StatList;
int STATLIST_SetStatValue(unsigned char, StatList*, int, int, unsigned short);   // 0x000000014020E3E0
static __forceinline int Call_STATLIST_SetStatValue(unsigned char a0, void* a1, int a2, int a3, unsigned short a4) { return (int)STATLIST_SetStatValue((unsigned char)a0, (StatList*)a1, a2, a3, (unsigned short)a4); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
struct D2UnitStrc;
void UnitUpdateAnimRateAndVel(D2UnitStrc*, char const*, int);   // 0x0000000140238EB0
static __forceinline void Call_UnitUpdateAnimRateAndVel(void* a0, void* a1, int a2) { UnitUpdateAnimRateAndVel((D2UnitStrc*)a0, (char const*)a1, a2); }
static __forceinline bool MonsterUniqueTestFlag(UNIT* a0, unsigned short a1) { return dbg_140A80620::MonsterUniqueTestFlag((dbg_140A80620::UNIT*)a0, (unsigned short)a1); }
static __forceinline int sub_0000000140ADBD30(Object_140ADBD30* a0, UNIT* a1) { return dbg_140ADBD30::sub_0000000140ADBD30((dbg_140ADBD30::Object_140ADBD30*)a0, (dbg_140ADBD30::UNIT*)a1); }
static __forceinline unsigned int MonsterIsHireable(UNIT* a0) { return (unsigned int)dbg_140ADCFD0::MONSTERS_GetHirelingAct((dbg_140ADCFD0::UNIT*)a0); }
struct D2StatListStrc;
struct D2CurseStrc;
D2StatListStrc* sub_0000000140363230(D2CurseStrc*);   // 0x0000000140363230
static __forceinline void* Call_sub_0000000140363230(D2CurseStrc* a0) { return (void*)sub_0000000140363230((D2CurseStrc*)a0); }

// 0x000000014037CA70
int SKILLITEM_EventFunc19_Slow(Object_140E684D0* pArg1, int nArg2, void* pArg3, UNIT* pArg4, void* pArg5, int nArg6)
{
    if (!pArg3 || !pArg4)
        return 0;
    int nLocal1 = Call_STATLIST_UnitGetItemStatOrSkillStatValue(pArg3, (unsigned int)nArg6 >> 16 & 0xFFFF, (unsigned short)(nArg6 & 0xFFFF));
    if (nLocal1 == 0)
        return 0;
    if (!UnitGetType(pArg4))
        nLocal1 = nLocal1 < 50 ? nLocal1 : 50;
    else if (UnitGetType(pArg4) == 1)
    {
        if (MonsterUniqueTestFlag(pArg4, 12))
            nLocal1 = nLocal1 < 50 ? nLocal1 : 50;
        else if (sub_0000000140ADBD30(nullptr, pArg4))
            nLocal1 = nLocal1 < 50 ? nLocal1 : 50;
        else if (MonsterIsHireable(pArg4))
            nLocal1 = nLocal1 < 50 ? nLocal1 : 50;
        else if (MonsterUniqueTestFlag(pArg4, 2))
            nLocal1 = nLocal1 < 75 ? nLocal1 : 75;
        else
            nLocal1 = nLocal1 < 90 ? nLocal1 : 90;
    }
    else
        return 0;
    D2CurseStrc tLocal2;
    memset(&tLocal2, 0, 48);
    tLocal2.p00 = pArg3;
    tLocal2.p08 = pArg4;
    tLocal2.n10 = 0;
    tLocal2.n14 = 1;
    tLocal2.n18 = 750;
    tLocal2.n1C = 67;
    tLocal2.n20 = -nLocal1;
    tLocal2.n24 = 24;
    void* pLocal3 = Call_sub_0000000140363230(&tLocal2);
    if (!pLocal3)
        return 0;
    Call_STATLIST_SetStatValue(pArg1->n106, pLocal3, 68, -nLocal1, 0);
    Call_STATLIST_SetStatValue(pArg1->n106, pLocal3, 69, -nLocal1, 0);
    Call_UnitUpdateAnimRateAndVel(pArg4, (void*)"", 0);
    return 1;
}
