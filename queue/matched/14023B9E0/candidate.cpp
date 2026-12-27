// The Debug build's source for this function (Iblis-2R-Debug 0x140A06570) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.
#include "D2Assert.h"
namespace dbg_1409F3980 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x000[0x128];
    unsigned int dwFlags;                            // +0x128
};

static __forceinline int sub_00000001409F3980(UNIT* hUnit, unsigned int dwMask)
{

    if (!hUnit)
    {
        return 0;
    }

    return (hUnit->dwFlags & dwMask) != 0;
}
#undef BC_ASSERT
}
namespace dbg_1409F5510 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x4C];
    int nSeqCurrentFramePrecise;            // 0x4C
};

static __forceinline int UnitGetSeqCurrentFrame(UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->nSeqCurrentFramePrecise >> 8;
}
#undef BC_ASSERT
}
namespace dbg_1409F55C0 {
#define BC_ASSERT(...) ((void)0)
struct UNIT
{
    char _unk0x00[0x5C];
    int nSeqCurrentFramePrecise;   // +0x5C
};

static __forceinline int UNITS_GetCurrentSequenceFrame(const UNIT* hUnit)
{
    D2_ASSERT(hUnit);
    return hUnit->nSeqCurrentFramePrecise >> 8;
}
#undef BC_ASSERT
}
struct Object_1409DCB60;
struct UNIT;
struct Object_140A06570;
struct Object_140A06570_1;
struct Object_140A06570
{
    Object_140A06570_1* p00;            // 0x00
};
struct Object_140A06570_1
{
    char _unk0x00[0x40];
    void* p40;                          // 0x40
};

struct Object_14024EE60;
int sub_000000014024EE60(Object_14024EE60*, int);   // 0x000000014024EE60
static __forceinline int Call_sub_000000014024EE60(Object_1409DCB60* a0, int a1) { return (int)sub_000000014024EE60((Object_14024EE60*)a0, a1); }
static __forceinline int sub_00000001409F3980(UNIT* a0, unsigned int a1) { return dbg_1409F3980::sub_00000001409F3980((dbg_1409F3980::UNIT*)a0, (unsigned int)a1); }
static __forceinline int UnitGetSeqCurrentFrame(UNIT* a0) { return dbg_1409F5510::UnitGetSeqCurrentFrame((dbg_1409F5510::UNIT*)a0); }
static __forceinline int UNITS_GetCurrentSequenceFrame(UNIT const* a0) { return dbg_1409F55C0::UNITS_GetCurrentSequenceFrame((const dbg_1409F55C0::UNIT*)a0); }

// 0x000000014023B9E0
bool sub_000000014023B9E0(Object_140A06570* pArg1)
{
    unsigned char nLocal1 = sub_00000001409F3980((UNIT*)pArg1->p00, 0x4000000) ? true : false;
    int nLocal2 = !nLocal1 && !pArg1->p00->p40 ? UNITS_GetCurrentSequenceFrame((UNIT const*)pArg1->p00) : UnitGetSeqCurrentFrame((UNIT*)pArg1->p00);
    bool nLocal3 = 0;
    if (nLocal1)
    {
        nLocal3 = nLocal2 % 2 != 0;
    }
    else
    {
        int nLocal4 = Call_sub_000000014024EE60((Object_1409DCB60*)pArg1->p00, nLocal2);
        nLocal3 = nLocal2 >= nLocal4;
    }
    return (bool)nLocal3;
}
