#include "D2Assert.h"

struct Path_140237420
{
    int nPrecisionX;                        // 0x00
    char unk0x04[0xC];
    int nTileX;                             // 0x10
};

struct Unit_140237420
{
    int nUnitType;                          // 0x00
    char unk0x04[0x34];
    Path_140237420* pPath;                  // 0x38
};

// Returns the unit's precise x position: objects, items and missiles keep a tile position (shifted to
// 16.16), the others a dynamic path with a precise one.
// 0x0000000140237420
int sub_0000000140237420(Unit_140237420* pUnit)
{
    D2_ASSERT(pUnit);
    switch (pUnit->nUnitType)
    {
    case 2:
    case 4:
    case 5:
        return pUnit->pPath->nTileX << 16;
    }
    D2_ASSERT(pUnit->pPath);
    return pUnit->pPath->nPrecisionX;
}
