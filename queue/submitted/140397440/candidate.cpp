// The Debug build's source for this function (Iblis-2R-Debug 0x140C31C80) with the calls the Release build inlines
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
namespace dbg_140AF1CE0 {
static __forceinline void* sub_0000000140AF7D60(void* a0) { return (void*)dbg_140AF7D60::sub_0000000140AF7D60((dbg_140AF7D60::UNIT*)a0); }

static __forceinline int sub_0000000140AF1CE0(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7D60(pArg1);
    if (!pLocal1)
        return 6;
    return *pLocal1;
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
namespace dbg_140AF2360 {
static __forceinline void* sub_0000000140AF7F00(void* a0) { return (void*)dbg_140AF7F00::sub_0000000140AF7F00((dbg_140AF7F00::UNIT*)a0); }

static __forceinline int sub_0000000140AF2360(void* pArg1)
{
    int* pLocal1 = (int*)sub_0000000140AF7F00(pArg1);
    if (!pLocal1)
        return 0;
    return *pLocal1;
}

}
namespace dbg_140AF2980 {
#define BC_ASSERT(...) ((void)0)
enum
{
    UNIT_MISSILE = 3,
};
struct Object_140AF2980;
struct UNIT;
struct Object_140AF2980
{
    char _unk0x00[0x28];
    int n28;                                // 0x28
    int n2C;                                // 0x2C
};
struct UNIT
{
    char _unk0x00[0x10];
    Object_140AF2980* pMonsterData;         // 0x10
};

static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }

static __forceinline void sub_0000000140AF2980(UNIT* hMissile, int* pArg2, int* pArg3)
{
    BC_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
    {
        *pArg2 = 0;
        *pArg3 = -1;
        return;
    }
    UNIT* pLocal1 = hMissile;
    Object_140AF2980* ptMissileData = pLocal1->pMonsterData;
    BC_ASSERT(ptMissileData);
    if (!ptMissileData)
    {
        *pArg2 = 0;
        *pArg3 = -1;
        return;
    }
    *pArg2 = ptMissileData->n28;
    *pArg3 = ptMissileData->n2C;
}
#undef BC_ASSERT
}
namespace dbg_140AF2AA0 {
static __forceinline int sub_0000000140AF1CE0(void* a0) { return dbg_140AF1CE0::sub_0000000140AF1CE0((void*)a0); }
static __forceinline int sub_0000000140AF2360(void* a0) { return dbg_140AF2360::sub_0000000140AF2360((void*)a0); }
static __forceinline void sub_0000000140AF2980(void* a0, void* a1, void* a2) { dbg_140AF2980::sub_0000000140AF2980((dbg_140AF2980::UNIT*)a0, (int*)a1, (int*)a2); }

static __forceinline void sub_0000000140AF2AA0(void* pArg1, int* pArg2, int* pArg3)
{
    sub_0000000140AF2980(pArg1, pArg2, pArg3);
    if (*pArg3 == -1)
    {
        *pArg2 = sub_0000000140AF1CE0(pArg1);
        *pArg3 = sub_0000000140AF2360(pArg1);
    }
}

}
struct Object_140C9ED20;

static __forceinline void sub_0000000140AF2AA0(void* a0, void* a1, void* a2) { dbg_140AF2AA0::sub_0000000140AF2AA0((void*)a0, (int*)a1, (int*)a2); }
struct D2UnitStrc;
struct D2GameStrc;
D2UnitStrc* sub_000000014032BC80(D2GameStrc*, int, int);   // 0x000000014032BC80
static __forceinline void* Call_sub_000000014032BC80(Object_140C9ED20* a0, int a1, int a2) { return (void*)sub_000000014032BC80((D2GameStrc*)a0, a1, a2); }

// 0x0000000140397440
void* sub_0000000140397440(void* pArg1, void* pArg2)
{
    int nLocal1 = -1;
    int nLocal2 = 6;
    sub_0000000140AF2AA0(pArg2, &nLocal2, &nLocal1);
    void* pLocal3 = 0;
    if (nLocal1 != -1 && nLocal2 < 6)
    {
        pLocal3 = Call_sub_000000014032BC80((Object_140C9ED20*)pArg1, nLocal2, nLocal1);
    }
    return pLocal3;
}
