#include "D2Assert.h"

typedef unsigned char uint8_t;

struct D2DataTablesStrc
{
    char unk0x00[0x2D0];
    int nCount_2D0;                         // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

struct UnitData_14013EB00
{
    char pad00[0x1C];
    int nState;                             // 0x1C
    char pad20[0xB44 - 0x20];
    unsigned int dwFlags;                   // 0xB44
};

struct Unit
{
    int dwUnitType;                         // 0x00
    char pad04[0x88 - 0x04];
    UnitData_14013EB00* pData;              // 0x88
    char pad90[0x1BD - 0x90];
    uint8_t nVersion;                       // 0x1BD
};

struct PlayerUnit_14013EB00
{
    char pad00[0x08];
    int dwUnitId;                           // 0x08
};

struct Owner_14013EB00
{
    int nMagic;                             // 0x00
    char pad04[0x48 - 0x04];
    int dwOwnerId;                          // 0x48
};

struct Unit_140236970;

extern D2DataTablesSlotStrc g_0000000141D259C0[4];   // 0x0000000141D259C0
extern int g_PlayerIndex;   // 0x0000000141DD2314

Unit* sub_000000014006B290(int nId);   // 0x000000014006B290
void* sub_0000000140236970(Unit_140236970* pUnit);   // 0x0000000140236970

inline uint8_t GetVersion_14013EB00(Unit* pUnit) { return pUnit->nVersion; }

// Returns the data tables for a version (1 to 3).
inline D2DataTablesStrc* GetDataTables_14013EB00(char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_0000000141D259C0[nVersion].pDataTables;
}

// Returns whether a unit other than the local player belongs to the local player: players and monsters always
// qualify, missiles only when their data marks them as owned, and the owner id must equal the player's id.
// 0x000000014013EB00
bool sub_000000014013EB00(Unit* pUnit)
{
    bool bResult = false;
    if (pUnit && pUnit != sub_000000014006B290(g_PlayerIndex))
    {
        Owner_14013EB00* pOwner = (Owner_14013EB00*)sub_0000000140236970((Unit_140236970*)pUnit);
        switch (pUnit->dwUnitType)
        {
        case 0:
        case 1:
            break;
        case 3:
        {
            if (GetDataTables_14013EB00(GetVersion_14013EB00(pUnit))->nCount_2D0 <= 0xBA)
                return bResult;
            UnitData_14013EB00* pData = pUnit->pData;
            if (!pData || pData->nState >= 0 || !(pData->dwFlags & 0x4000000))
                return bResult;
            break;
        }
        default:
            return bResult;
        }
        int nPlayerId = -1;
        int nOwnerId = nPlayerId;
        if (pOwner && pOwner->nMagic == 0x1020304)
            nOwnerId = pOwner->dwOwnerId;
        PlayerUnit_14013EB00* pPlayer = (PlayerUnit_14013EB00*)sub_000000014006B290(g_PlayerIndex);
        if (pPlayer)
            nPlayerId = pPlayer->dwUnitId;
        if (nOwnerId != nPlayerId)
            return bResult;
        bResult = true;
    }
    return bResult;
}
