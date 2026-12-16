#include "D2Assert.h"

struct Unit;
struct PlayerData;

struct UnitFields_14027EFA0
{
    char aUnknown000[0x70];
    void* pUnknown70;              // 0x070
    char aUnknown078[0x1BD - 0x78];
    unsigned char nDataVersion;    // 0x1BD
};

void* GetPlayerData(Unit* pUnit);   // 0x000000014027D6D0
void* sub_00000001402ECD90(Unit* pUnit, int nArg2, int nArg3, int nArg1, void* pPlayerData, unsigned char nVersion);   // 0x00000001402ECD90

// Builds the unit's object at 0x70 from the three arguments, its player data and its data version.
// 0x000000014027EFA0
void sub_000000014027EFA0(Unit* pUnit, int nArg1, int nArg2, int nArg3)
{
    D2_ASSERT(pUnit);
    UnitFields_14027EFA0* pFields = (UnitFields_14027EFA0*)pUnit;
    unsigned char nVersion = pFields->nDataVersion;
    pFields->pUnknown70 = sub_00000001402ECD90(pUnit, nArg2, nArg3, nArg1, GetPlayerData(pUnit), nVersion);
}
