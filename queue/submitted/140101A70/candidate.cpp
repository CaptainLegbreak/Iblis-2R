// The Debug build's source for this function (Iblis-2R-Debug 0x14061A630) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "D2Assert.h"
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
    if ((static_cast<unsigned int>(nArg2) - 1) & nArg2)
        return SEED_RollRandomNumber(pArg1) % nArg2;
    return SEED_RollRandomNumber(pArg1) & (nArg2 - 1);
}

}
namespace dbg_140491100 {
static __forceinline int sub_0000000140491090(void* a0, unsigned int a1) { return (int)dbg_140491090::sub_0000000140491090((dbg_140491090::D2SeedStrc*)a0, (int)a1); }

static __forceinline int sub_0000000140491100(void* pArg1, int nArg2)
{
    return (int)sub_0000000140491090(pArg1, nArg2);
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
namespace dbg_1409E8D60 {
struct Object_1409E8D60;
struct Object_1409E8D60
{
    char _unk0x00[0x20];
    void* p20;                              // 0x20
};

static __forceinline void* sub_00000001409E8D60(Object_1409E8D60* pArg1)
{
    Object_1409E8D60* pLocal1 = pArg1;
    return pLocal1->p20;
}

}
namespace dbg_1409F7870 {
#define BC_ASSERT(...) ((void)0)
struct Object_1409E8D60;
struct ROOM;
struct UNIT;
struct UNIT
{
    int dwUnitType;                         // 0x00
    char _unk0x04[0x34];
    Object_1409E8D60* p38;                  // 0x38
};
struct Object_1409E8D60
{
    void* p00;                              // 0x00
};

static __forceinline void* sub_00000001409E8D60(Object_1409E8D60* a0) { return (void*)dbg_1409E8D60::sub_00000001409E8D60((dbg_1409E8D60::Object_1409E8D60*)a0); }

static __forceinline ROOM* UnitGetRoom(UNIT* pArg1)
{
    UNIT* ptUnit = pArg1;
    D2_ASSERT(ptUnit);
    Object_1409E8D60* pLocal1;
    switch (ptUnit->dwUnitType)
    {
    case 2:
    case 4:
    case 5:
        pLocal1 = ptUnit->p38;
        return (ROOM*)pLocal1->p00;
    }
    if (ptUnit->p38)
        return (ROOM*)sub_00000001409E8D60(ptUnit->p38);
    else
        return nullptr;
}
#undef BC_ASSERT
}
struct D2SeedStrc;
struct Object_14057F5D0;
struct ROOM;
struct Record_1400C5F30;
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
    char _unk0x44[0xC];
    int n50;                                // 0x50
    char _unk0x54[0x14];
    int n68;                                // 0x68
    char _unk0x6C[0x34];
};
struct Record_1400C5F30
{
    char _unk0x00[0x1A4];
    int n1A4;                               // 0x1A4
};

struct Unit;
struct Unit_140067500;
Unit* sub_0000000140067500(Unit_140067500*);   // 0x0000000140067500
static __forceinline void* Call_sub_0000000140067500(UNIT* a0) { return (void*)sub_0000000140067500((Unit_140067500*)a0); }
Record_1400C5F30* sub_00000001400C5F30(unsigned char, int);   // 0x00000001400C5F30
static __forceinline int sub_0000000140491100(void* a0, int a1) { return (int)dbg_140491100::sub_0000000140491100((void*)a0, a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
struct D2MissileStrc;
void* MISSILE_CreateClientMissile(D2MissileStrc*, int);   // 0x0000000140110210
static __forceinline void* Call_MISSILE_CreateClientMissile(void* a0, int a1) { return (void*)MISSILE_CreateClientMissile((D2MissileStrc*)a0, a1); }
static __forceinline int UnitGetType(UNIT* a0) { return dbg_1409F3CD0::UnitGetType((dbg_1409F3CD0::UNIT*)a0); }
static __forceinline D2SeedStrc* UNITS_GetSeed(UNIT* a0) { return (D2SeedStrc*)dbg_1409F4D40::UNITS_GetSeed((dbg_1409F4D40::UNIT*)a0); }
static __forceinline ROOM* UnitGetRoom(UNIT* a0) { return (ROOM*)dbg_1409F7870::UnitGetRoom((dbg_1409F7870::UNIT*)a0); }
struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*, int, int);   // 0x0000000140255D60
static __forceinline ROOM* Call_COLLISION_GetRoomBySubTileCoordinates(ROOM* a0, int a1, int a2) { return (ROOM*)COLLISION_GetRoomBySubTileCoordinates((D2ActiveRoomStrc*)a0, a1, a2); }

// 0x0000000140101A70
void MISSILE_CreateBurstAt(UNIT* pArg1, int nArg2, int nArg3, int nArg4, int nArg5, int nArg6, int nArg7, int nArg8, int nArg9, int nArg10)
{
    Record_1400C5F30* pLocal2 = sub_00000001400C5F30((!pArg1 ? (unsigned char)0 : ((dbg_1409F3830::UNIT*)pArg1)->nDataSet), nArg5);
    UNIT* pLocal3 = pArg1;
    if (UnitGetType(pArg1) && UnitGetType(pArg1) != 1)
    {
        pLocal3 = (UNIT*)Call_sub_0000000140067500(pArg1);
        if (!pLocal3)
            return;
    }
    Object_14057F5D0 tLocal4;
    sub_000000014057F5D0(&tLocal4);
    memset(&tLocal4, 0, 152);
    tLocal4.n00 = 513;
    if (pLocal2->n1A4 != 0)
        tLocal4.n00 |= 512;
    tLocal4.p08 = pLocal3;
    tLocal4.n3C = nArg6;
    tLocal4.n40 = nArg7;
    tLocal4.n68 = nArg8;
    tLocal4.n20 = nArg5;
    tLocal4.n68 = nArg8;
    int nLocal5 = 0;
    int nLocal6 = nArg4 * nArg4;
    for (int nLocal7 = -nArg4; nLocal7 <= nArg4; nLocal7 += nArg10)
    {
        int nLocal8 = nLocal7 * nLocal7;
        for (int nLocal9 = -nArg4; nLocal9 <= nArg4; nLocal9 += nArg10)
        {
            int nLocal10;
            if ((nLocal10 = nLocal9 * nLocal9) + nLocal8 > nLocal6)
                continue;
            if ((unsigned int)sub_0000000140491100(UNITS_GetSeed(pArg1), nArg9) > 0)
                continue;
            tLocal4.n24 = nArg2 + nLocal9;
            tLocal4.n28 = nArg3 + nLocal7;
            if (pLocal2->n1A4 != 0)
            {
                int nLocal11 = pLocal2->n1A4;
                D2SeedStrc* pLocal12 = UNITS_GetSeed(pArg1);
                tLocal4.n50 = sub_0000000140491100(pLocal12, nLocal11);
            }
            ROOM* pLocal13 = UnitGetRoom(pArg1);
            pLocal13 = Call_COLLISION_GetRoomBySubTileCoordinates(pLocal13, tLocal4.n24, tLocal4.n28);
            if (pLocal13)
            {
                Call_MISSILE_CreateClientMissile(&tLocal4, nLocal5);
                ++nLocal5;
            }
        }
    }
}
