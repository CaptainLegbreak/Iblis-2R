#include "D2Assert.h"

struct Path_14027E370
{
    int nPrecisionX;                        // 0x00
    char unk0x04[0xC];
    int nTileX;                             // 0x10
};

struct Unit_14027E370
{
    int nUnitType;                          // 0x00
    char unk0x04[0x34];
    Path_14027E370* pPath;                  // 0x38
};

// Returns the unit's precise x position: objects, items and missiles keep a tile position (shifted to
// 16.16), the others a dynamic path with a precise one.
// 0x000000014027E370
int sub_000000014027E370(Unit_14027E370* pUnit)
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
