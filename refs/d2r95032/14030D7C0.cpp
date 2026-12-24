#include "D2Assert.h"
// Actual matched unit-style helper; private full body exposes genuine preserved registers.
struct Style_140377340
{
    int nValue;              // 0x00
    unsigned char nFirst;    // 0x04
    unsigned char nSecond;   // 0x05
    unsigned char nThird;    // 0x06
};

struct Block_140377340
{
    char aHeader[0x14];      // 0x00
    Style_140377340 tStyle;  // 0x14
    char aRest[0x3C - 0x1C]; // 0x1C (0x3C bytes in all)
};

struct Data_140377340
{
    char pad0[0x30];
    unsigned char nFlags;    // 0x30
    char pad31[0x78 - 0x31];
    Block_140377340 tBlock;  // 0x78
};

struct Unit_140377340
{
    int nType;               // 0x00
    char pad4[0x10 - 4];
    Data_140377340* pData;   // 0x10
};

struct Defaults_140377340
{
    char pad0[0x101];
    unsigned char nThird;    // 0x101
    char pad102[0x104 - 0x102];
    unsigned char nFirst;    // 0x104
    char pad105;
    unsigned char nSecond;   // 0x106
    char pad107;
    int nValue;              // 0x108
};

static __declspec(noinline) Style_140377340 sub_0000000140377340(Defaults_140377340*,Unit_140377340*);
// The style for a unit: a type-1 unit whose data has flag 4 set uses its own, everything else the defaults.
// 0x0000000140377340
static Style_140377340 sub_0000000140377340(Defaults_140377340* pDefaults, Unit_140377340* pUnit)
{
    Style_140377340 tStyle;
    tStyle.nFirst = pDefaults->nFirst;
    tStyle.nThird = pDefaults->nThird;
    tStyle.nSecond = pDefaults->nSecond;
    tStyle.nValue = pDefaults->nValue;
    if (pUnit && pUnit->nType == 1 && pUnit->pData && (pUnit->pData->nFlags & 4))
    {
        Block_140377340 tBlock = pUnit->pData->tBlock;
        return tBlock.tStyle;
    }
    return tStyle;
}

// The caller unit prefix extends the same observed Unit fields with ownerD8.
struct OwnedUnit_14030D7C0:Unit_140377340{char pad18[0xD8-0x18];Defaults_140377340* owner;};
// Non-original typed value carrier models the observed nontrivial eight-byte return ABI; the actual style payload is proved by matched377340.
struct Handle_14030D7C0{Style_140377340 value;Handle_14030D7C0(Style_140377340 v):value(v){}};
struct Lookup_14030D7C0{Handle_14030D7C0 Get(OwnedUnit_14030D7C0*);};
// 0x000000014030D7C0
Handle_14030D7C0 Lookup_14030D7C0::Get(OwnedUnit_14030D7C0*u){D2_ASSERT(u);return Handle_14030D7C0(sub_0000000140377340(u->owner,u));}
