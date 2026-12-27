// The Debug build's source for this function (Iblis-2R-Debug 0x140E22F10) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{
    BC_ASSERT(hUnit);
    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_140C99D50 {
#define BC_ASSERT_TEXT(expr, text) ((void)0)
#define BC_ASSERT(...) ((void)0)
struct Object_140C9ED20;
struct UNIT;
struct Object_140C99D50;
struct Object_140C99D50
{
    char _unk0x00[0xE8];
    int nE8;                            // 0xE8
    int nEC;                            // 0xEC
};

static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }

static __forceinline UNIT* SUNIT_GetOwner(void* pArg1, void* hUnit)
{
    BC_ASSERT_TEXT(hUnit, "hUnit");
    if (!hUnit)
    {
        return 0;
    }
    Object_140C99D50* pLocal1 = (Object_140C99D50*)hUnit;
    if (!sub_00000001409F3980((UNIT*)hUnit, 0x400))
    {
        return 0;
    }
    return (UNIT*)Call_sub_000000014032BC80((Object_140C9ED20*)pArg1, pLocal1->nE8, pLocal1->nEC);
}
#undef BC_ASSERT_TEXT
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
namespace dbg_140AF1D60 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline int sub_0000000140AF1D60(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return 0;
    return *pLocal1;
}

}
namespace dbg_140AF1DA0 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline void sub_0000000140AF1DA0(void* pArg1, int nArg2)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return;
    *pLocal1 = nArg2;
}

}
struct D2GameStrc;
struct D2UnitStrc;
struct Object_140E03880;
struct UNIT;

static __forceinline UNIT* SUNIT_GetOwner(D2GameStrc* a0, UNIT* a1) { return (UNIT*)dbg_140C99D50::SUNIT_GetOwner((void*)a0, (void*)a1); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }
static __forceinline int sub_0000000140AF1D60(void* a0) { return dbg_140AF1D60::sub_0000000140AF1D60((void*)a0); }
struct D2GameStrc;
struct D2UnitStrc;
void Remove(D2GameStrc*, D2UnitStrc*);   // 0x000000014032A3A0
static __forceinline void Call_Remove(Object_140E03880* a0, D2UnitStrc* a1) { Remove((D2GameStrc*)a0, (D2UnitStrc*)a1); }
static __forceinline void sub_0000000140AF1DA0(void* a0, int a1) { dbg_140AF1DA0::sub_0000000140AF1DA0((void*)a0, a1); }

// 0x00000001403F9BF0
int sub_00000001403F9BF0(D2GameStrc* ptGame, UNIT* hMissile, UNIT* hOwner)
{
    if (SUNIT_GetOwner(ptGame, hMissile) == hOwner && sub_0000000140AF0260(hMissile) == 51)
    {
        int nHits = sub_0000000140AF1D60(hMissile);
        --nHits;
        if (nHits <= 0)
            Call_Remove((Object_140E03880*)ptGame, (D2UnitStrc*)hMissile);
        else
            sub_0000000140AF1DA0(hMissile, nHits);
    }
    return 0;
}
