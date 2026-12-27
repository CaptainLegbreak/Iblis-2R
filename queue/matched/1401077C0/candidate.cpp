// The Debug build's source for this function (Iblis-2R-Debug 0x14062BFC0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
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
#define D2_ASSERT(...) ((void)0)
struct UNIT
{
    int dwUnitType;                          // +0x00
};

static __forceinline int UnitGetType(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    if (!hUnit)
        return 6;
    return hUnit->dwUnitType;
}
#undef D2_ASSERT
}
namespace dbg_140AF0030 {
#define D2_ASSERT(...) ((void)0)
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
    D2_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0030* ptMissileData = pLocal1->pMonsterData;
    D2_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0E;
}
#undef D2_ASSERT
}
namespace dbg_140AF0260 {
#define D2_ASSERT(...) ((void)0)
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
    D2_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return 0;
    UNIT* pLocal1 = hMissile;
    Object_140AF0260* ptMissileData = pLocal1->pMonsterData;
    D2_ASSERT(ptMissileData);
    if (!ptMissileData)
        return 0;
    return ptMissileData->n0C;
}
#undef D2_ASSERT
}
namespace dbg_140AF7D60 {
#define D2_ASSERT(...) ((void)0)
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
    D2_ASSERT(hMissile && UnitGetType(hMissile) == UNIT_MISSILE);
    if (!hMissile || UnitGetType(hMissile) != 3)
        return nullptr;
    UNIT* pLocal1 = hMissile;
    Object_140AF7D60* ptMissileData = pLocal1->pMonsterData;
    D2_ASSERT(ptMissileData);
    if (!ptMissileData)
        return nullptr;
    return &ptMissileData->n30;
}
#undef D2_ASSERT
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
    char _unk0x00[0x8];
    void* p08;                              // 0x08
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    char _unk0x24[0x18];
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x24];
    int n68;                                // 0x68
    char _unk0x6C[0x34];
};

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline int GetUnitCastId(UNIT* a0) { return dbg_1409F65F0::GetUnitCastId((dbg_1409F65F0::UNIT*)a0); }
static __forceinline int sub_0000000140AF0030(UNIT* a0) { return dbg_140AF0030::sub_0000000140AF0030((dbg_140AF0030::UNIT*)a0); }
static __forceinline int sub_0000000140AF0260(UNIT* a0) { return dbg_140AF0260::sub_0000000140AF0260((dbg_140AF0260::UNIT*)a0); }
static __forceinline int sub_0000000140AF1AE0(void* a0) { return dbg_140AF1AE0::sub_0000000140AF1AE0((void*)a0); }
static __forceinline void sub_0000000140AF1B20(void* a0, int a1) { dbg_140AF1B20::sub_0000000140AF1B20((void*)a0, a1); }

// 0x00000001401077C0
int MISSILE_SpawnOwnerSubMissile(UNIT* pArg1, void* pArg2)
{
    Object_14057F5D0 tLocal1;
    sub_000000014057F5D0(&tLocal1);
    void* pLocal2 = Call_sub_0000000140067500(pArg1);
    if (pLocal2)
    {
        memset(&tLocal1, 0, 152);
        tLocal1.p08 = pLocal2;
        tLocal1.p10 = pArg1;
        tLocal1.n20 = 375;
        tLocal1.n3C = sub_0000000140AF0260(pArg1);
        tLocal1.n40 = sub_0000000140AF0030(pArg1);
        tLocal1.n68 = GetUnitCastId(pArg1);
        void* pLocal3 = Call_MISSILE_CreateClientMissile(&tLocal1, 0);
        if (pLocal3)
            sub_0000000140AF1B20(pLocal3, sub_0000000140AF1AE0(pArg1));
    }
    return 1;
}
