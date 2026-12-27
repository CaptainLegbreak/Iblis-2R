// The Debug build's source for this function (Iblis-2R-Debug 0x140631590) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

namespace dbg_1403A13D0 {
extern char g_0000000141DCF310[];   // 0x0000000141DCF310
// iblis: differs the debug build's source gives it this type

static __forceinline void* sub_00000001403A13D0(int nArg1)
{
    return (void*)((long long)g_0000000141DCF310 + (long long)nArg1 * 0x400);
}

}
namespace dbg_14039C750 {
static __forceinline void* sub_00000001403A13D0(int a0) { return (void*)dbg_1403A13D0::sub_00000001403A13D0(a0); }
void* sub_0000000140067470(void*, int, int, int);   // 0x0000000140067470
// iblis: differs the debug build's source gives it this prototype

static __forceinline void* sub_000000014039C750(int nArg1, int nArg2)
{
    int nLocal1 = nArg1 & 0x7F;
    void* pLocal2 = sub_00000001403A13D0(nArg2);
    void* pLocal3 = sub_0000000140067470(pLocal2, nLocal1, nArg1, nArg2);
    return pLocal3;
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
static __forceinline void* sub_000000014039C750(int a0, int a1) { return (void*)dbg_14039C750::sub_000000014039C750(a0, a1); }
static __forceinline void sub_0000000140AF2AA0(void* a0, void* a1, void* a2) { dbg_140AF2AA0::sub_0000000140AF2AA0((void*)a0, (int*)a1, (int*)a2); }

// 0x000000014010E380
void* sub_000000014010E380(void* pArg1)
{
    int nLocal1 = 6;
    int nLocal2 = -1;
    sub_0000000140AF2AA0(pArg1, &nLocal1, &nLocal2);
    if (nLocal1 != 6 && nLocal2 != -1)
        return sub_000000014039C750(nLocal2, nLocal1);
    return nullptr;
}
