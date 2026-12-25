#include "D2Assert.h"

struct D2StatListExStrc
{
    char pad000[0x1C];
    int dwFlags;                            // 0x01C
    char pad020[0xAF0 - 0x20];
    unsigned int aStateBits[8];             // 0xAF0
};
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    char pad008[0x88 - 0x08];
    D2StatListExStrc* stats;                // 0x088
    char pad090[0x1BD - 0x90];
    unsigned char nVersion;                 // 0x1BD
};
struct D2DataTablesStrc
{
    char pad0000[0x298];
    int nStatesTxtRecordCount;              // 0x298
};
struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};
extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0
struct Game_1402D7C70
{
    char a000[0x106];
    unsigned char n106;                     // 0x106
};
struct Position {int type;int location;unsigned short x;unsigned short y;int mode;};
struct Context_1402D7C70
{
    D2UnitStrc* pUnit;                      // 0x00
    void* p08;                              // 0x08
    Game_1402D7C70* pGame;                  // 0x10
    void* p18;                              // 0x18
    bool b20;                               // 0x20
};

__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}
inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    return pUnit ? pUnit->dwUnitType : 6;
}
__forceinline bool STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    switch (UNITS_GetUnitType(pUnit))
    {
    case 0:
    case 1:
    case 3:
        break;
    default:
        return false;
    }
    return DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount > nState && pUnit->stats && pUnit->stats->dwFlags < 0
        && (pUnit->stats->aStateBits[nState >> 5] & (1 << (nState & 31)));
}

// Whether the owner may use what lies at a position: by the kind of place, and by its states 186 and 7.
// 0x00000001402D7C70
bool sub_00000001402D7C70(Context_1402D7C70* pContext, Position* pPosition, bool bAll)
{
    if (UNITS_GetUnitType(pContext->pUnit) == 1)
        return pPosition->type == 1 && pContext->pGame->n106 != 1;
    if (STATES_CheckState(pContext->pUnit, 186))
    {
        if ((bAll || pContext->b20) && pContext->pGame->n106 != 1 && pPosition->location == 4)
            return true;
        return false;
    }
    if (pPosition->type == 4 || pPosition->type == 1)
        return true;
    if (STATES_CheckState(pContext->pUnit, 7))
        return false;
    if (pPosition->type == 2 || pPosition->location == 0 || pPosition->location == 3)
        return true;
    return pPosition->location == 4 && (bAll || pContext->b20);
}
