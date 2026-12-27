// The Debug build's source for this function (Iblis-2R-Debug 0x140717C90) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "intrin.h"
#include <cstdarg>
#include "D2Assert.h"
#define D2HALT_() (FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1))
struct D2AssertSite;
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
    D2_ASSERT(hUnit);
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
    D2_ASSERT(hUnit);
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
    unsigned long long lSeed = 0x6AC690C5ull * pArg1->n00 + pArg1->n04;
    pArg1->n04 = (unsigned int)(lSeed >> 32);
    pArg1->n00 = (unsigned int)lSeed;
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
    if (!(nArg2 & nArg2 - 1))
        return SEED_RollRandomNumber(pArg1) & nArg2 - 1;
    return SEED_RollRandomNumber(pArg1) % nArg2;
}

}
namespace dbg_140340C30 {
static __forceinline int sub_0000000140340C30(int* pArg1)
{
    return *pArg1 < 0 ? -1 : 1;
}

}
namespace dbg_1403823D0 {
static __forceinline int sub_00000001403823D0(void* pArg1)
{
    return 1;
}

}
namespace dbg_140382210 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
static __forceinline int sub_0000000140340C30(int* a0) { return dbg_140340C30::sub_0000000140340C30((int*)a0); }
static __forceinline int sub_00000001403823D0(void* a0) { return dbg_1403823D0::sub_00000001403823D0((void*)a0); }

static __forceinline int sub_0000000140382210(void* pArg1)
{
    int nLocal1 = (int)pArg1;
    BC_ASSERT_TEXT((long long)nLocal1 == (long long)pArg1 && sub_0000000140340C30(&nLocal1) == sub_00000001403823D0(&pArg1), "t_sourceType(result) == val && signof(result) == signof(val)");
    return nLocal1;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_14039A190 {
static __forceinline long long sub_000000014039A190(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140388CA0 {
static __forceinline int sub_0000000140388CA0(unsigned char nValue)
{
    return nValue;
}

}
namespace dbg_140949B90 {
#define BC_ASSERT_ARGS(expr, text, message, report, ...) ((void)0)
#define BC_ASSERT(...) ((void)0)

struct Element_140949B90
{
    char aData[0x10];
};
struct Array_140949B90
{
    Element_140949B90 m_data[4];
    Element_140949B90& operator[](unsigned long long n);
};

__forceinline Element_140949B90& Array_140949B90::operator[](unsigned long long n)
{
    BC_ASSERT_ARGS(n < 4, "n < N", "n", sub_0000000140334FE0, n, 4);
    return m_data[n];
}
#undef BC_ASSERT_ARGS
#undef BC_ASSERT
}
namespace dbg_140959A50 {
static __forceinline long long sub_0000000140959A50(char* pThis)
{
    return *(long long*)(pThis + 0);
}

}
namespace dbg_140924590 {
struct D2DataTablesStrc;

struct D2DataTablesSlotStrc { D2DataTablesStrc* pDataTables; void* pUnused; };
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
static __forceinline unsigned char sub_0000000140388CA0(unsigned char a0) { return (unsigned char)dbg_140388CA0::sub_0000000140388CA0((unsigned char)a0); }
static __forceinline void* sub_0000000140949B90(void* a0, void* a1) { return (void*)&((dbg_140949B90::Array_140949B90*)a0)->operator[]((unsigned long long)(unsigned long long)a1); }
static __forceinline void* sub_0000000140959A50(void* a0) { return (void*)(unsigned long long)dbg_140959A50::sub_0000000140959A50((char*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline D2DataTablesStrc const* DataTablesGetInstance(unsigned char nArg1)
{
    sub_0000000140388CA0(nArg1) >= sub_0000000140388CA0(1) && sub_0000000140388CA0(nArg1) <= sub_0000000140388CA0(3) || (_wassert(L"+gameVersion >= +GameVersion::First && +gameVersion <= +GameVersion::Last", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\DataTbls\\DataTbls.cpp", 126), 0);
    return (D2DataTablesStrc const*)sub_0000000140959A50(sub_0000000140949B90(g_aDataTables, (void*)(unsigned long long)(unsigned int)sub_0000000140388CA0(nArg1)));
}
#undef _wassert
}
namespace dbg_1404D4850 {
struct D2DataTablesStrc;
struct Object_1404D4850;
struct Object_1404D4850
{
    char _unk0x00[0x11B0];
    unsigned char n11B0;                    // 0x11B0
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_000000014039A190(void* a0) { return (void*)(unsigned long long)dbg_14039A190::sub_000000014039A190((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumSkills(unsigned char nArg1)
{
    return sub_0000000140382210(sub_000000014039A190(&((Object_1404D4850*)DATATBLS_GetDataTables(nArg1))->n11B0));
}

}
namespace dbg_14057F560 {
struct Object_1404AAC00;
struct Object_1404AAC00
{
    char _unk0x00[0x8];
    unsigned char n08;                      // 0x08
};

static __forceinline void* sub_000000014057F560(Object_1404AAC00* pArg1)
{
    pArg1->n08 = 0;
    return pArg1;
}

}
namespace dbg_14057F580 {
struct Object_14057F580;
struct Object_14057F580
{
    unsigned char n00;                      // 0x00
    char _unk0x01[0xB];
    unsigned char n0C;                      // 0x0C
    unsigned char n0D;                      // 0x0D
    short n0E;                              // 0x0E
};

static __forceinline void* sub_000000014057F560(void* a0) { return (void*)dbg_14057F560::sub_000000014057F560((dbg_14057F560::Object_1404AAC00*)a0); }

static __forceinline void* sub_000000014057F580(Object_14057F580* pArg1)
{
    sub_000000014057F560(&pArg1->n00);
    pArg1->n0C = 0;
    pArg1->n0D = 0;
    pArg1->n0E = 0;
    return pArg1;
}

}
namespace dbg_14057F5D0 {
struct Object_14057F5D0;
struct Object_14057F5D0
{
    char _unk0x00[0x78];
    int n78;                                // 0x78
    char _unk0x7C[0x8];
    unsigned char n84;                      // 0x84
};

static __forceinline void* sub_000000014057F580(void* a0) { return (void*)dbg_14057F580::sub_000000014057F580((dbg_14057F580::Object_14057F580*)a0); }

static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* pArg1)
{
    pArg1->n78 = 0;
    sub_000000014057F580(&pArg1->n84);
    return pArg1;
}

}
namespace dbg_1403A9650 {
static __forceinline long long sub_00000001403A9650(char* pThis)
{
    return *(long long*)(pThis + 8);
}

}
namespace dbg_140639C30 {
struct D2DataTablesStrc;
struct Object_140639C30;
struct Object_140639C30
{
    char _unk0x00[0x1120];
    unsigned char n1120;                    // 0x1120
};

static __forceinline int sub_0000000140382210(void* a0) { return dbg_140382210::sub_0000000140382210((void*)a0); }
static __forceinline void* sub_00000001403A9650(void* a0) { return (void*)(unsigned long long)dbg_1403A9650::sub_00000001403A9650((char*)a0); }
static __forceinline D2DataTablesStrc const* DATATBLS_GetDataTables(unsigned char a0) { return (D2DataTablesStrc const*)dbg_140924590::DataTablesGetInstance((unsigned char)a0); }

static __forceinline int DataTablesGetNumMissileStats(unsigned char nArg1)
{
    return sub_0000000140382210(sub_00000001403A9650(&((Object_140639C30*)DATATBLS_GetDataTables(nArg1))->n1120));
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
namespace dbg_140919B40 {
#define BC_ASSERT(...) ((void)0)
struct Object_140919B40;
struct Object_140919B40_1;
struct Object_140919B40_1
{
    char _unk0x00[0x20];
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40_1* p68;                // 0x68
};
struct Object_140919B40
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
    int n20;                                // 0x20
    char _unk0x24[0x44];
    Object_140919B40* p68;                  // 0x68
    char _unk0x70[0x20];
    Object_140919B40* p90;                  // 0x90
    Object_140919B40_1* p98;                // 0x98
};

static __forceinline void* sub_0000000140919B40(Object_140919B40* pArg1, int dwState)
{
    if (!pArg1)
        return nullptr;
    D2_ASSERT(dwState);
    if (dwState == 0)
        return nullptr;
    if (pArg1->n1C & 0x80000000)
    {
        Object_140919B40* pLocal1 = pArg1;
        pLocal1 = pLocal1->p90;
        while (pLocal1)
        {
            if (pLocal1->n20 == dwState)
                return pLocal1;
            pLocal1 = pLocal1->p68;
        }
    }
    if (!(pArg1->n1C & 0x80000000))
        return nullptr;
    Object_140919B40_1* pLocal2 = pArg1->p98;
    while (pLocal2)
    {
        if (pLocal2->n20 == dwState)
            return pLocal2;
        pLocal2 = pLocal2->p68;
    }
    return nullptr;
}
#undef BC_ASSERT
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
    D2_ASSERT(hUnit);
    return hUnit->pStatListEx;
}
#undef BC_ASSERT
}
namespace dbg_140911C30 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2StatListExStrc;
struct D2StatListStrc;
struct D2UnitStrc;
struct UNIT;
struct D2StatListExStrc
{
    char _unk0x00[0x1C];
    int n1C;                                // 0x1C
};

static __forceinline void* sub_0000000140919B40(void* a0, int a1) { return (void*)dbg_140919B40::sub_0000000140919B40((dbg_140919B40::Object_140919B40*)a0, a1); }
static __forceinline D2StatListExStrc* UNITS_GetStatListEx(UNIT* a0) { return (D2StatListExStrc*)dbg_1409F4E40::UNITS_GetStatListEx((dbg_1409F4E40::UNIT*)a0); }

static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* hUnit, int nArg2)
{
    D2_ASSERT(hUnit);
    D2StatListExStrc* pLocal1 = UNITS_GetStatListEx((UNIT*)hUnit);
    if (!pLocal1)
        return nullptr;
    if (!(pLocal1->n1C & 0x80000000))
        return nullptr;
    return (D2StatListStrc*)sub_0000000140919B40(pLocal1, nArg2);
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
}
namespace dbg_140914B70 {
struct D2StatListStrc;

struct StatRecord;
StatRecord* sub_00000001400DD5D0(unsigned char, int);   // 0x00000001400DD5D0
static __forceinline void* Call_sub_00000001400DD5D0(unsigned char a0, int a1) { return (void*)sub_00000001400DD5D0((unsigned char)a0, a1); }
struct StatList;
struct StatRecord;
int sub_000000014020BB00(StatList*, int, StatRecord*);   // 0x000000014020BB00
static __forceinline int Call_sub_000000014020BB00(void* a0, int a1, void* a2) { return (int)sub_000000014020BB00((StatList*)a0, a1, (StatRecord*)a2); }

static __forceinline int STATLIST_GetBaseStatValue(unsigned char nArg1, D2StatListStrc* pArg2, int nArg3, unsigned short nArg4)
{
    if (!pArg2)
        return 0;
    void* pLocal1 = Call_sub_00000001400DD5D0(nArg1, nArg3);
    if (!pLocal1)
        return 0;
    D2StatListStrc* pLocal2 = pArg2;
    int nLocal3 = (nArg3 << 16) + (nArg4 & 0xFFFF);
    return Call_sub_000000014020BB00(pLocal2, nLocal3, pLocal1);
}

}
namespace dbg_1409162E0 {
struct D2StatListStrc;
struct D2ItemStatCostTxt;

#define STAT_MAKE(nStatId, nLayer) (((nStatId) << 16) + (nLayer))

D2ItemStatCostTxt* ITEMS_GetItemStatCostTxtRecord(unsigned char nDataFlag, int nStatId);
int STATLIST_GetBaseStat(D2StatListStrc* pStatList, int nLayer_StatId, D2ItemStatCostTxt* pItemStatCostTxtRecord);

static __forceinline int STATLIST_GetBaseStatValue(unsigned char a0, D2StatListStrc* a1, int a2, unsigned short a3) { return dbg_140914B70::STATLIST_GetBaseStatValue((unsigned char)a0, (dbg_140914B70::D2StatListStrc*)a1, a2, (unsigned short)a3); }

static __forceinline int STATLIST_GetStatValue(unsigned char nDataFlag, D2StatListStrc* pStatList, int nStatId, unsigned short nLayer)
{
    return STATLIST_GetBaseStatValue(nDataFlag, pStatList, nStatId, nLayer);
}
#undef STAT_MAKE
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
    if (!hUnit)
        return 0;
    return hUnit->nDataSet;
}
#undef BC_ASSERT
}
namespace dbg_1409F41F0 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct D2DynamicPathStrc;
enum { UNIT_PLAYER, UNIT_MONSTER, UNIT_OBJECT, UNIT_MISSILE, UNIT_ITEM, UNIT_ROOMTILE };
struct UNIT
{
    int dwUnitType;
    unsigned char pad[0x34];
    D2DynamicPathStrc* pDynamicPath;
};
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* ptUnit)
{
    UNIT* pUnit = ptUnit;
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType != UNIT_ROOMTILE);
    return pUnit->pDynamicPath;
}
#undef BC_ASSERT_TEXT
#undef BC_ASSERT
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
namespace dbg_140A65920 {
struct Object_140A65920;
struct Object_140A65920
{
    char _unk0x00[0x48];
    int n48;                            // 0x48
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline int sub_0000000140A65920(Object_140A65920* pArg1)
{
    pArg1 || (_wassert(L"hPath", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Common\\src\\Path\\Step.cpp", 0x647), 0);
    if (!pArg1)
    {
        return 0;
    }
    return pArg1->n48 & 8;
}
#undef _wassert
}
#define BC_ASSERT(...) ((void)0)
struct D2DynamicPathStrc;
struct D2SeedStrc;
struct D2SkillsTxt;
struct D2StatListStrc;
struct D2UnitStrc;
struct Object_14057F5D0;
struct ROOM;
struct Room;
struct UNIT;
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    UNIT* p08;                              // 0x08
    char _unk0x10[0x10];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    char _unk0x2C[0x10];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x5C];
};
struct D2SkillsTxt
{
    char _unk0x00[0x140];
    short an140[1];                         // 0x140
};

struct Record_1401B7560;
Record_1401B7560* sub_0000000140067390(unsigned char, int);   // 0x0000000140067390
static __forceinline D2SkillsTxt const* Call_sub_0000000140067390(unsigned char a0, int a1) { return (D2SkillsTxt const*)sub_0000000140067390((unsigned char)a0, a1); }
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline int DataTablesGetNumSkills(unsigned char a0) { return dbg_1404D4850::DataTablesGetNumSkills((unsigned char)a0); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline int DataTablesGetNumMissileStats(unsigned char a0) { return dbg_140639C30::DataTablesGetNumMissileStats((unsigned char)a0); }
static __forceinline int DungeonTestRoomTown(Room* a0) { return dbg_14090D300::DungeonTestRoomTown((dbg_14090D300::Room*)a0); }
static __forceinline D2StatListStrc* STATLIST_GetStatListFromUnitAndState(D2UnitStrc* a0, int a1) { return (D2StatListStrc*)dbg_140911C30::STATLIST_GetStatListFromUnitAndState((dbg_140911C30::D2UnitStrc*)a0, a1); }
static __forceinline int STATLIST_GetStatValue(unsigned char a0, D2StatListStrc* a1, int a2, unsigned short a3) { return dbg_1409162E0::STATLIST_GetStatValue((unsigned char)a0, (dbg_1409162E0::D2StatListStrc*)a1, a2, (unsigned short)a3); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline D2DynamicPathStrc* sub_00000001409F41F0(UNIT* a0) { return (D2DynamicPathStrc*)dbg_1409F41F0::sub_00000001409F41F0((dbg_1409F41F0::UNIT*)a0); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
struct D2ActiveRoomStrc;
struct D2UnitStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*);   // 0x0000000140237CA0
static __forceinline ROOM* Call_UNITS_GetRoom(UNIT* a0) { return (ROOM*)UNITS_GetRoom((D2UnitStrc*)a0); }
static __forceinline int sub_0000000140A65920(void* a0) { return dbg_140A65920::sub_0000000140A65920((dbg_140A65920::Object_140A65920*)a0); }

// 0x000000014017B1E0
void sub_000000014017B1E0(UNIT* pArg1)
{
    D2DynamicPathStrc* pLocal1 = sub_00000001409F41F0(pArg1);
    if (!pLocal1)
        return;
    if (!sub_0000000140A65920(pLocal1))
        return;
    D2StatListStrc* pLocal2 = STATLIST_GetStatListFromUnitAndState((D2UnitStrc*)pArg1, 13);
    if (!pLocal2)
        return;
    unsigned char ver = UnitGetGameVersion((UNIT const*)pArg1);
    int nSkill = STATLIST_GetStatValue(ver, pLocal2, 350, 0);
    int nLevel = STATLIST_GetStatValue(ver, pLocal2, 351, 0);
    if (nSkill <= 0 || nSkill >= DataTablesGetNumSkills(ver))
        return;
    BC_ASSERT(nLevel > 0);
    if (nLevel < 0)
        nLevel = 1;
    D2SkillsTxt* pLocal3 = (D2SkillsTxt*)Call_sub_0000000140067390(ver, nSkill);
    if (!pLocal3)
        return;
    int nMissile = pLocal3->an140[0];
    if (nMissile < 0 || nMissile >= DataTablesGetNumMissileStats(ver))
        return;
    ROOM* pLocal4 = Call_UNITS_GetRoom(pArg1);
    if (DungeonTestRoomTown((Room*)pLocal4))
        return;
    int nLocal5 = UnitGetGameX(pArg1);
    int nLocal6 = UnitGetGameY(pArg1);
    Object_14057F5D0 tLocal7;
    sub_000000014057F5D0(&tLocal7);
    memset(&tLocal7, 0, 152);
    tLocal7.n00 = 33;
    tLocal7.p08 = pArg1;
    tLocal7.n24 = nLocal5;
    tLocal7.n28 = nLocal6;
    tLocal7.n3C = nSkill;
    tLocal7.n40 = nLevel;
    tLocal7.n20 = pLocal3->an140[0];
    if (pLocal3->an140[1] >= 0)
    {
        if (pLocal3->an140[2] >= 0)
        {
            switch (sub_0000000140491090(UNITS_GetSeed(pArg1), 3))
            {
            case 0:
                tLocal7.n20 = pLocal3->an140[1];
                break;
            case 1:
                tLocal7.n20 = pLocal3->an140[2];
            }
        }
        else
        {
            switch (sub_0000000140491090(UNITS_GetSeed(pArg1), 2))
            {
            case 0:
                tLocal7.n20 = pLocal3->an140[1];
            }
        }
    }
    Call_MISSILE_CreateClientMissile(&tLocal7, 0);
}
