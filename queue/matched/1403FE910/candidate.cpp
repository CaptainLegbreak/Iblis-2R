// The Debug build's source for this function (Iblis-2R-Debug 0x140E4EF40) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include <cstring>
#include "intrin.h"
struct D2AssertSite;
namespace dbg_140A3EC10 {
struct D2SeedStrc
{
    int n00;                                // 0x00
    int n04;                                // 0x04
    int n08;                                // 0x08
};

static __forceinline void sub_0000000140A3EC10(D2SeedStrc* pArg1, int nArg2)
{
    pArg1->n00 = nArg2;
    pArg1->n04 = 666;
    pArg1->n08 = 0;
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
#define BC_VERIFY(expr, msg) ((bool)(expr))
#define BC_ASSERT(...) ((void)0)
struct D2AssertSite;
struct MissileParams;
struct Object_14057F5D0;
struct UNIT;
struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char gameVersion;              // 0x106
    char _unk0x107[0x69];
    int dwGameFrame;                        // 0x170
};
struct D2MissileStrc
{
    int nFlags;                             // 0x00
    UNIT* p08;                              // 0x08
    UNIT* p10;                              // 0x10
    char _unk0x18[0x8];
    int n20;                                // 0x20
    int n24;                                // 0x24
    int n28;                                // 0x28
    int nDX;                                // 0x2C
    int nDY;                                // 0x30
    char _unk0x34[0x4];
    int n38;                                // 0x38
    int n3C;                                // 0x3C
    int n40;                                // 0x40
    char _unk0x44[0x2C];
    int n70;                                // 0x70
    int n74;                                // 0x74
    char _unk0x78[0x28];
};
struct D2SeedStrc
{
    unsigned int dwLow;                     // 0x00
    unsigned int dwHigh;                    // 0x04
    int n08;                                // 0x08
};
struct VerifySite
{
    const char* szFile;
    int nLine;
    const char* szMessage;
    const char* szTitle;
    const char* szExpression;
    unsigned char nKind;
};
bool sub_000000014048B790(D2AssertSite* pSite, const char* szFormat, ...);

static __forceinline void sub_0000000140A3EC10(D2SeedStrc* a0, int a1) { dbg_140A3EC10::sub_0000000140A3EC10((dbg_140A3EC10::D2SeedStrc*)a0, a1); }
static __forceinline void* sub_000000014057F5D0(Object_14057F5D0* a0) { return (void*)dbg_14057F5D0::sub_000000014057F5D0((dbg_14057F5D0::Object_14057F5D0*)a0); }
static __forceinline unsigned int SEED_RollRandomNumber(D2SeedStrc* a0) { return (unsigned int)dbg_1403A9280::SEED_RollRandomNumber((dbg_1403A9280::Object_1403A9280*)a0); }
struct D2UnitStrc;
struct D2GameStrc;
struct D2MissileStrc;
D2UnitStrc* Create(D2GameStrc*, D2MissileStrc*);   // 0x00000001403AEEA0
static __forceinline UNIT* Call_Create(D2GameStrc* a0, MissileParams* a1) { return (UNIT*)Create((D2GameStrc*)a0, (D2MissileStrc*)a1); }

// 0x00000001403FE910
void sub_00000001403FE910(D2GameStrc* ptGame, UNIT* hUnit, int nSeed, int nMissile, int nX, int nY, int nSkillId, int nSkillLevel, int nSkip)
{
    D2SeedStrc tSeed;
    D2SeedStrc* ptSeed = &tSeed;
    sub_0000000140A3EC10(ptSeed, nSeed);
    D2MissileStrc tMissile;
    sub_000000014057F5D0((Object_14057F5D0*)&tMissile);
    memset(&tMissile, 0, 152);
    tMissile.nFlags = 3;
    tMissile.n24 = nX;
    tMissile.n28 = nY;
    tMissile.p08 = hUnit;
    tMissile.n20 = nMissile;
    tMissile.n3C = nSkillId;
    tMissile.n40 = nSkillLevel;
    tMissile.n70 = 2;
    int anOffsetX[64] = {
        30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
        0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
        -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2,
        0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29 };
    int anOffsetY[64] = {
        0, 2, 5, 8, 11, 14, 16, 19, 21, 23, 24, 26, 27, 28, 29, 29,
        30, 29, 29, 28, 27, 26, 24, 23, 21, 19, 16, 14, 11, 8, 5, 2,
        0, -2, -5, -8, -11, -14, -16, -19, -21, -23, -24, -26, -27, -28, -29, -29,
        -30, -29, -29, -28, -27, -26, -24, -23, -21, -19, -16, -14, -11, -8, -5, -2 };
    int nCount = 64;
    if (BC_VERIFY(nSkip > 0, "Trying to create zero bolts."))
    {
        for (int i = 0; i < nCount; i += nSkip)
        {
            tMissile.nDX = anOffsetX[i];
            tMissile.nDY = anOffsetY[i];
            tMissile.n74 = SEED_RollRandomNumber(ptSeed);
            Call_Create(ptGame, (MissileParams*)&tMissile);
        }
    }
}
