// The Debug build's source for this function (Iblis-2R-Debug 0x1406289A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
namespace dbg_1409E8C20 {
#define _wassert(...) ((void)0)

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
#define _wassert(...) ((void)0)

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
namespace dbg_140628810 {
struct Object_14057F5D0;
struct Record_1400C5F30;
struct UNIT;
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    UNIT* p08;                              // 0x08
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char _unk0x34[0x4];
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    int n44;                                // 0x44
    char _unk0x48[0x20];
    int n68;                                // 0x68
    char _unk0x6C[0x34];
};
struct Record_1400C5F30
{
    char _unk0x00[0x5C];
    int an5C[1];                            // 0x5C
};

extern int g_0000000141630820[];   // 0x0000000141630820
extern int g_0000000141630758[];   // 0x0000000141630758
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }

static __forceinline int sub_0000000140628810(UNIT* pArg1, UNIT* pArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7)
{
    unsigned char nLocal1 = UnitGetGameVersion((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30(nLocal1, nArg3);
    if (!pLocal2)
        return 0;
    Object_14057F5D0 tLocal3;
    sub_000000014057F5D0(&tLocal3);
    memset(&tLocal3, 0, 152);
    tLocal3.n00 = 31;
    tLocal3.p08 = pArg1;
    tLocal3.p10 = pArg2;
    tLocal3.n20 = nArg3;
    tLocal3.n24 = UnitGetGameX(pArg2);
    tLocal3.n28 = UnitGetGameY(pArg2);
    tLocal3.n3C = nArg4;
    tLocal3.n40 = nArg5;
    tLocal3.n68 = nArg6;
    tLocal3.n44 = tLocal3.n40 - 1;
    tLocal3.n38 = pLocal2->an5C[0] << 7;
    for (int nLocal4 = 0; nLocal4 < 8; nLocal4 += nArg7)
    {
        tLocal3.n2C = g_0000000141630820[nLocal4];
        tLocal3.n30 = g_0000000141630758[nLocal4];
        Call_MISSILE_CreateClientMissile(&tLocal3, 0);
    }
    return 1;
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
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline int GetUnitCastId(UNIT* pArg1)
{
    if (!pArg1)
        return -1;
    return pArg1->n12C;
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
struct Record_1400C5F30;
struct UNIT;
struct Record_1400C5F30
{
    char _unk0x00[0x4E];
    short an4E[1];                          // 0x4E
    char _unk0x50[0x40];
    int an90[1];                            // 0x90
};

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline void sub_0000000140628810(void* a0, void* a1, int a2, int a3, int a4, int a5, int a6) { dbg_140628810::sub_0000000140628810((dbg_140628810::UNIT*)a0, (dbg_140628810::UNIT*)a1, a2, a3, a4, a5, a6); }
static __forceinline unsigned char UNITS_GetDataSet(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline int UNITS_GetUnitClassId(UNIT* a0, char const* a1, int a2) { return dbg_1409F3E10::UnitGetClassEx((dbg_1409F3E10::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }

// 0x0000000140104340
int sub_0000000140104340(UNIT* pArg1, UNIT* pArg2)
{
    unsigned char nLocal1 = UNITS_GetDataSet((UNIT const*)pArg1);
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30(nLocal1, UNITS_GetUnitClassId(pArg1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x1090));
    if (!pLocal2 || pLocal2->an4E[0] < 0)
        return 1;
    void* pLocal3 = Call_sub_0000000140067500(pArg1);
    if (!pLocal3)
        return 1;
    if (!pArg2)
        pArg2 = pArg1;
    int nLocal4 = pLocal2->an90[0] < 1 ? 1 : pLocal2->an90[0];
    int nLocal5 = GetUnitCastId(pArg1);
    int nLocal6 = sub_0000000140AF0030(pArg1);
    int nLocal7 = sub_0000000140AF0260(pArg1);
    int nLocal8 = pLocal2->an4E[0];
    sub_0000000140628810(pLocal3, pArg2, nLocal8, nLocal7, nLocal6, nLocal5, nLocal4);
    return 1;
}
