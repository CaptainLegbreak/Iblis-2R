// From Iblis-Codex PLRMODE_UpdateMovement (1.14d 0x00580C20, Source/D2Game/PLAYER/PlrModes.cpp), as D2R has it:
// the tick is 64-bit, and a finished path only falls back to the neutral mode (no interaction step).
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int dwFlags;                              // 0x1C
    char unk0x20[0xB10];
    unsigned int dwStateFlags[8];           // 0xB30
};

struct D2DynamicPathStrc
{
    unsigned short wPosXFraction;           // 0x00
    unsigned short wPosX;                   // 0x02
    unsigned short wPosYFraction;           // 0x04
    unsigned short wPosY;                   // 0x06
};

struct D2PositionHistoryStrc
{
    int nX;                                 // 0x00
    int nY;                                 // 0x04
};

struct D2PlayerDataStrc
{
    char unk0x000[0x110];
    unsigned char nPositionHistoryIndex;    // 0x110
    char unk0x111[0x7];
    long long dwPositionHistoryTick;        // 0x118
    D2PositionHistoryStrc pPositionHistory[20]; // 0x120
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    int dwClassId;                          // 0x04
    unsigned int dwUnitId;                  // 0x08
    int mode;                               // 0x0C
    D2PlayerDataStrc* pPlayerData;          // 0x10
    char unk0x18[0x20];
    D2DynamicPathStrc* pDynamicPath;        // 0x38
    char unk0x40[0x48];
    D2StatListExStrc* stats;                // 0x88
    char unk0x90[0x12D];
    unsigned char nVersion;                 // 0x1BD
};

struct D2GameStrc;

struct D2DataTablesStrc
{
    char unk0x0[0x298];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141D259C0

void sub_000000014032D070(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014032D070
int sub_000000014032D160(D2GameStrc* game, D2UnitStrc* unit);   // 0x000000014032D160
void sub_0000000140334610(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x0000000140334610
// iblis: differs the definition reads three arguments; this caller still sets r9 and the fifth argument on the stack
void sub_00000001403346E0(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x00000001403346E0
int sub_0000000140334EC0(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140334EC0
void sub_00000001403F9810(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403F9810

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}


inline int UNITS_GetUnitType(D2UnitStrc* pUnit)
{
    if (pUnit) return pUnit->dwUnitType; return 6;
}

inline int STATLIST_CheckState(D2StatListExStrc* pStatList, int nState)
{
    if (!pStatList)
        return 0;
    if (!(pStatList->dwFlags & 0x80000000))
        return 0;
    return (reinterpret_cast<unsigned int*>(reinterpret_cast<unsigned char*>(pStatList) + 0xAF0)[nState >> 5] & (1 << (nState & 31))) != 0;
}

inline bool HasStates(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return false;
    switch (pUnit->dwUnitType)
    {
    case 0:
    case 1:
    case 3:
        return true;
    default:
        return false;
    }
}
inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (!HasStates(pUnit))
        return 0;
    if (nState < 0 || nState >= DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
        return 0;
    return STATLIST_CheckState(pUnit->stats, nState);

}


inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
    if (!pUnit)
        return 0;
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosX : 0;
}

inline int UNITS_GetYPosition(D2UnitStrc* pUnit)
{
    return pUnit->pDynamicPath ? pUnit->pDynamicPath->wPosY : 0;
}

inline int PATH_ComputeSquaredDistance(int nX1, int nY1, int nX2, int nY2)
{
    const int nDiffX = nX2 - nX1;
    const int nDiffY = nY2 - nY1;
    return nDiffX * nDiffX + nDiffY * nDiffY;
}

inline bool IsMode(D2UnitStrc* pUnit, int nMode) { if (!pUnit) return false; return pUnit->mode == nMode; }
// 0x0000000140335070
int PLRMODE_UpdateMovement(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nEventCustomId, int nEventCustomParam)
{
    sub_000000014032D070(pGame, pPlayer);

    if (STATES_CheckState(pPlayer, 13))
        sub_00000001403F9810(pGame, pPlayer);

    if (IsMode(pPlayer, 3) && !sub_0000000140334EC0(pGame, pPlayer))
        sub_00000001403346E0(pGame, pPlayer, 2);

    int nPathResult = sub_000000014032D160(pGame, pPlayer);
    const long long nTickCount = GetTickCount64();
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (nTickCount > pPlayerData->dwPositionHistoryTick + 25)
    {
        const unsigned char nHistoryIndex = pPlayerData->nPositionHistoryIndex;
        unsigned char nPreviousIndex;
        if (!nHistoryIndex)
            nPreviousIndex = 19;
        else
            nPreviousIndex = nHistoryIndex - 1;

        const int nPlayerX = UNITS_GetXPosition(pPlayer);
        const int nPlayerY = UNITS_GetYPosition(pPlayer);
        const int nPrevX = pPlayerData->pPositionHistory[nPreviousIndex].nX;
        const int nPrevY = pPlayerData->pPositionHistory[nPreviousIndex].nY;
        if (PATH_ComputeSquaredDistance(nPlayerX, nPlayerY, nPrevX, nPrevY) > 45)
        {
            pPlayerData->pPositionHistory[nHistoryIndex].nX = nPlayerX;
            pPlayerData->pPositionHistory[nHistoryIndex].nY = nPlayerY;
            pPlayerData->dwPositionHistoryTick = nTickCount;

            ++pPlayerData->nPositionHistoryIndex;
            if (pPlayerData->nPositionHistoryIndex >= 20)
                pPlayerData->nPositionHistoryIndex = 0;
        }
    }

    if (nPathResult == 2 && pPlayer->mode != 19)
        sub_0000000140334610(pGame, pPlayer, 1, 0, 0);

    return nPathResult;
}
