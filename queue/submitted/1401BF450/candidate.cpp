// The Debug build's source for this function (Iblis-2R-Debug 0x14089D040) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <assert.h>
#include <cstring>
#include "D2Assert.h"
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
    unsigned long long pLocal1 = ((unsigned long long)pArg1->n00 * 0x6AC690C5 + (unsigned long long)pArg1->n04);
    pArg1->n04 = *(unsigned int*)((char*)&pLocal1 + 4);
    pArg1->n00 = *(unsigned int*)((char*)&pLocal1 + 0);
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
    if ((static_cast<unsigned int>(nArg2) - 1) & nArg2)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    return SEED_RollRandomNumber(pArg1) & (nArg2 - 1);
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
namespace dbg_14039D1F0 {
struct Object_14039D1F0;
struct Object_14039D1F0
{
    char _unk0x00[0x78];
    void* p78;                          // 0x78
};

#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014039D1F0(void* pArg1)
{
    if (!pArg1)
    {
        return 0;
    }
    Object_14039D1F0* pLocal1 = (Object_14039D1F0*)pArg1;
    pLocal1 || (_wassert(L"ptUnit", L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Unit\\CUnit.cpp", 0x75C), 0);
    return pLocal1->p78;
}
#undef _wassert
}
namespace dbg_14053BBD0 {
struct Object_14053BBD0;
struct Object_14053BBD0
{
    char _unk0x00[0x448];
    void* p448;                             // 0x448
};

static __forceinline void* sub_000000014039D1F0(void* a0) { return (void*)dbg_14039D1F0::sub_000000014039D1F0((void*)a0); }
#define _wassert(...) ((void)(FOG_DisplayHalt(6, "", FOG_GetReturnAddress(), 0), exit(-1), 0))

static __forceinline void* sub_000000014053BBD0(void* pArg1)
{
    Object_14053BBD0* pLocal1 = (Object_14053BBD0*)sub_000000014039D1F0(pArg1);
    if (pLocal1)
    {
        (void)(pLocal1 || (_wassert((const wchar_t*)L"ptGfxInfo", (const wchar_t*)L"D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Client\\src\\Engine\\Gfx.cpp", 0xCF2), 0));
        return pLocal1->p448;
    }
    return nullptr;
}
#undef _wassert
}
namespace dbg_1405F0F40 {
static __forceinline void* sub_000000014053BBD0(void* a0) { return (void*)dbg_14053BBD0::sub_000000014053BBD0((void*)a0); }

static __forceinline void* sub_00000001405F0F40(void* pArg1)
{
    void* pLocal1 = sub_000000014053BBD0(pArg1);
    return pLocal1;
}

}
namespace dbg_1405F1200 {
struct UNIT;
struct Object_1405F1200;
struct Object_1405F1200
{
    char _unk0x00[0x4];
    int n04;                            // 0x04
    int n08;                            // 0x08
    int n0C;                            // 0x0C
};

static __forceinline void* sub_00000001405F0F40(UNIT* a0) { return (void*)dbg_1405F0F40::sub_00000001405F0F40((void*)a0); }

static __forceinline void GFXUTIL_SetMotionVectorA(void* pArg1, int nArg2, int nArg3, int nArg4)
{
    Object_1405F1200* pLocal1 = (Object_1405F1200*)sub_00000001405F0F40((UNIT*)pArg1);
    if (pLocal1)
    {
        pLocal1->n04 = nArg2 << 11;
        pLocal1->n08 = nArg3 << 11;
        pLocal1->n0C = nArg4 << 11;
    }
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
namespace dbg_140AF1AA0 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline void sub_0000000140AF1AA0(void* pArg1, int nArg2)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return;
    *pLocal1 = nArg2;
}

}
namespace dbg_140AF7F00 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF7F00;
struct UNIT;
struct Object_140AF7F00
{
    char _unk0x00[0x34];
    unsigned char n34;                      // 0x34
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF7F00* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void* sub_0000000140AF7F00(UNIT* hMissile)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF7F00* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    return &ptMissileData->n34;
}
#undef BC_ASSERT
}
namespace dbg_140AF2220 {
static __forceinline void* sub_0000000140AF7F00(void* a0) { return (void*)dbg_140AF7F00::sub_0000000140AF7F00((dbg_140AF7F00::UNIT*)a0); }

static __forceinline void sub_0000000140AF2220(void* pArg1, int nArg2)
{
    int* pLocal1 = (int*)sub_0000000140AF7F00(pArg1);
    if (!pLocal1)
        return;
    *pLocal1 = nArg2;
}

}
struct D2SeedStrc;
struct Object_1401B5340;
struct Object_14057F5D0;
struct Object_14089D040;
struct UNIT;
struct Object_14089D040
{
    char _unk0x00[0x140];
    short an140[1];                         // 0x140
    char _unk0x142[0x2A];
    int an16C[1];                           // 0x16C
};
struct Object_14057F5D0
{
    int n00;                                // 0x00
    char _unk0x04[0x4];
    UNIT* p08;                              // 0x08
    char _unk0x10[0x10];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int n2C;                                // 0x2C
    int n30;                                // 0x30
    char _unk0x34[0xC];
    int n40;                                // 0x40
    char _unk0x44[0x5C];
};

extern int g_0000000145CA3E08[];   // 0x00000001416358A0
extern int g_0000000145CA3E30[];   // 0x00000001416358C0
static __forceinline int UnitGetGameX(UNIT* a0) { return dbg_140391D20::UnitGetGameX((dbg_140391D20::UNIT*)a0); }
static __forceinline int UnitGetGameY(UNIT* a0) { return dbg_140391DF0::UnitGetGameY((dbg_140391DF0::UNIT*)a0); }
static __forceinline int sub_0000000140491090(void* a0, int a1) { return dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
static __forceinline void sub_00000001405F1200(void* a0, int a1, int a2, int a3) { dbg_1405F1200::GFXUTIL_SetMotionVectorA((void*)a0, a1, a2, a3); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline unsigned char UnitGetGameVersion(UNIT const* a0) { return (unsigned char)dbg_1409F3830::UnitGetGameVersion((const dbg_1409F3830::UNIT*)a0); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
int sub_000000014028D240(unsigned char, Object_1401B5340*, int, int, int);   // 0x000000014028D240
static __forceinline void sub_0000000140AF1AA0(void* a0, int a1) { dbg_140AF1AA0::sub_0000000140AF1AA0((void*)a0, a1); }
static __forceinline void sub_0000000140AF2220(void* a0, int a1) { dbg_140AF2220::sub_0000000140AF2220((void*)a0, a1); }

// 0x00000001401BF450
void sub_00000001401BF450(UNIT* pArg1, Object_14089D040* pArg2, int nArg3, int nArg4)
{
    int nLocal1 = sub_0000000140491090(UNITS_GetSeed(pArg1), 8);
    int nLocal2 = UnitGetGameX(pArg1);
    int nLocal3 = UnitGetGameY(pArg1);
    int nLocal4 = g_0000000145CA3E08[nLocal1];
    int nLocal5 = g_0000000145CA3E30[nLocal1];
    int nLocal6 = nLocal2 + nLocal4;
    int nLocal7 = nLocal3 + nLocal5;
    int nLocal8 = pArg2->an140[0];
    if (nLocal8 < 0)
        return;
    if (pArg2->an140[1] >= 0)
    {
        if (pArg2->an140[2] >= 0)
        {
            switch (sub_0000000140491090(UNITS_GetSeed(pArg1), 3))
            {
            case 0:
                nLocal8 = pArg2->an140[1];
                break;
            case 1:
                nLocal8 = pArg2->an140[2];
            }
        }
        else
        {
            switch (sub_0000000140491090(UNITS_GetSeed(pArg1), 2))
            {
            case 0:
                nLocal8 = pArg2->an140[1];
            }
        }
    }
    Object_14057F5D0 tLocal9;
    sub_000000014057F5D0(&tLocal9);
    memset(&tLocal9, 0, 152);
    tLocal9.n00 = 3;
    tLocal9.p08 = pArg1;
    tLocal9.n20 = nLocal8;
    tLocal9.n24 = nLocal6;
    tLocal9.n28 = nLocal7;
    tLocal9.n40 = nArg4;
    tLocal9.n2C = nLocal5;
    tLocal9.n30 = -nLocal4;
    void* pLocal10 = Call_MISSILE_CreateClientMissile(&tLocal9, 0);
    if (!pLocal10)
        return;
    int nLocal11 = pArg2->an16C[1];
    unsigned char nLocal12 = UnitGetGameVersion((UNIT const*)pArg1);
    int nLocal13 = sub_000000014028D240(nLocal12, (Object_1401B5340*)pArg1, nLocal11, nArg3, nArg4);
    int nLocal14 = sub_0000000140491090(UNITS_GetSeed(pArg1), nLocal13);
    sub_00000001405F1200(pLocal10, 0, 0, nLocal14);
    sub_0000000140AF1AA0(pLocal10, UnitGetGameX(pArg1));
    sub_0000000140AF2220(pLocal10, UnitGetGameY(pArg1));
}
