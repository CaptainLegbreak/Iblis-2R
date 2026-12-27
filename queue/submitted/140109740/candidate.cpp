// The Debug build's source for this function (Iblis-2R-Debug 0x14062D6A0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <string.h>
#include <cstring>
extern "C" float ceilf(float);   // 0x0000000141518C38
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
namespace dbg_1403A1400 {
extern char g_0000000141DD0B10[];   // 0x0000000141DD0B10
// iblis: differs the parameters the caller really passes, and types of this unit

static __forceinline void* sub_00000001403A1400(int nArg1)
{
    return (void*)((long long)g_0000000141DD0B10 + (long long)nArg1 * 0x400);
}

}
namespace dbg_14039C7B0 {
static __forceinline void* sub_00000001403A1400(int a0) { return (void*)dbg_1403A1400::sub_00000001403A1400(a0); }
void* sub_0000000140067470(void*, int, int, int);   // 0x0000000140067470
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014039C7B0(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A1400(nArg2);
    void* pLocal3 = sub_0000000140067470(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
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
namespace dbg_1409F65F0 {
struct UNIT
{
    char _unk0x00[0x12C];
    int n12C;                               // 0x12C
};

static __forceinline unsigned int GetUnitCastId(UNIT* pArg1)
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
namespace dbg_1404200A0 {
static __forceinline float bcAbs(float fArg1)
{
    return ceilf(fArg1);
}

}
namespace dbg_140AF0670 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF0670;
struct UNIT;
struct Object_140AF0670
{
    char _unk0x00[0x14];
    float f14;                              // 0x14
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF0670* pMonsterData;         // 0x10
};

static __forceinline float sub_00000001404200A0(float a0) { return dbg_1404200A0::bcAbs(a0); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline int MISSILE_GetFramesLeft(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0670* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return (int)sub_00000001404200A0(ptMissileData->f14 / 4e+01f);
}
#undef BC_ASSERT
}
namespace dbg_140AF7D60 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF7D60;
struct UNIT;
struct Object_140AF7D60
{
    char _unk0x00[0x30];
    unsigned char n30;                      // 0x30
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF7D60* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void* sub_0000000140AF7D60(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF7D60* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    return &ptMissileData->n30;
}
#undef BC_ASSERT
}
namespace dbg_140AF1AE0 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline int sub_0000000140AF1AE0(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return 0;
    return *pLocal1;
}

}
namespace dbg_140AF1B20 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline void sub_0000000140AF1B20(void* pArg1, int nArg2)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return;
    *pLocal1 = nArg2;
}

}
struct Object_14057F5D0;
struct UNIT;
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    void* p08;                              // 0x08
    char _unk0x10[0x10];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char _unk0x34[0x8];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x18];
    int n5C;                                // 0x5C
    char _unk0x60[0x8];
    int n68;                                // 0x68
    char _unk0x6C[0x34];
};

static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
static __forceinline void* sub_000000014039C7B0(int a0, int a1) { return (void*)dbg_14039C7B0::sub_000000014039C7B0(a0, a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline int UnitGetIdEx(UNIT* a0, char const* a1, int a2) { return dbg_1409F3D30::UnitGetIdEx((dbg_1409F3D30::UNIT*)a0, (const char*)a1, a2); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }
static __forceinline int MISSILE_GetFramesLeft(UNIT* a0) { return dbg_140AF0670::MISSILE_GetFramesLeft((dbg_140AF0670::UNIT*)a0); }
static __forceinline int sub_0000000140AF1AE0(void* a0) { return dbg_140AF1AE0::sub_0000000140AF1AE0((void*)a0); }
static __forceinline void sub_0000000140AF1B20(void* a0, int a1) { dbg_140AF1B20::sub_0000000140AF1B20((void*)a0, a1); }

// 0x0000000140109740
int MISSILE_CltHitLinkMissile(UNIT* pArg1, void* pArg2)
{
    if (pArg2)
        return 0;
    UNIT* pLocal1 = (UNIT*)sub_000000014039C7B0(sub_0000000140AF1AE0(pArg1), 3);
    if (!pLocal1)
        return 1;
    Object_14057F5D0 tLocal2;
    sub_000000014057F5D0(&tLocal2);
    memset(&tLocal2, 0, 152);
    tLocal2.n00 = 0xA021;
    tLocal2.p08 = Call_sub_0000000140067500(pArg1);
    tLocal2.n20 = 352;
    tLocal2.n3C = sub_0000000140AF0260(pArg1);
    tLocal2.n40 = sub_0000000140AF0030(pArg1);
    tLocal2.n68 = GetUnitCastId(pArg1);
    tLocal2.n5C = MISSILE_GetFramesLeft(pLocal1);
    tLocal2.n24 = UnitGetGameX(pArg1);
    tLocal2.n28 = UnitGetGameY(pArg1);
    tLocal2.n2C = UnitGetGameX(pLocal1);
    tLocal2.n30 = UnitGetGameY(pLocal1);
    void* pLocal3 = Call_MISSILE_CreateClientMissile(&tLocal2, 0);
    if (pLocal3)
        sub_0000000140AF1B20(pLocal3, UnitGetIdEx(pLocal1, (char const*)"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\Missile.cpp", 0x1864));
    return 1;
}
