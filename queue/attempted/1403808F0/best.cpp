// From Iblis-Codex PLRMODE_UpdateMovement (1.14d 0x00580C20, Source/D2Game/PLAYER/PlrModes.cpp), as D2R has it:
// the tick is 64-bit, and a finished path only falls back to the neutral mode (no interaction step).
#include "D2Assert.h"

extern "C" __declspec(dllimport) unsigned long long __stdcall GetTickCount64();

struct D2StatListExStrc
{
    char unk0x00[0x1C];
    int flags;                              // 0x1C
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
    char unk0x0[0x2D0];
    int nStatesTxtRecordCount;              // 0x2D0
};

struct D2DataTablesSlotStrc
{
    D2DataTablesStrc* pDataTables;          // 0x00
    void* pUnused;                          // 0x08
};

extern D2DataTablesSlotStrc g_aDataTables[4];   // 0x0000000141E14C40

void sub_0000000140378760(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140378760
int sub_0000000140378850(D2GameStrc* game, D2UnitStrc* unit);   // 0x0000000140378850
void sub_000000014037FE90(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x000000014037FE90
void sub_000000014037FF60(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode);   // 0x000000014037FF60
int sub_0000000140380740(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140380740
void sub_0000000140444E20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x0000000140444E20

// The helpers below have no call here: the link inlined them (bodies after Iblis-Codex).
__forceinline D2DataTablesStrc* DATATBLS_GetDataTables(unsigned char nVersion)
{
    D2_ASSERT(nVersion >= 1 && nVersion <= 3);
    return g_aDataTables[nVersion].pDataTables;
}

inline int STATES_CheckState(D2UnitStrc* pUnit, int nState)
{
    if (pUnit && (pUnit->dwUnitType == 0 || pUnit->dwUnitType == 1 || pUnit->dwUnitType == 3)
        && nState < DATATBLS_GetDataTables(pUnit->nVersion)->nStatesTxtRecordCount)
    {
        D2StatListExStrc* pStatListEx = pUnit->stats;
        if (pStatListEx && pStatListEx->flags < 0)
            return pStatListEx->dwStateFlags[nState >> 5] & (1 << (nState & 31));
    }
    return 0;
}

inline D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit)
{
    D2_ASSERT(pUnit);
    D2_ASSERT(pUnit->dwUnitType == 0);
    return pUnit->pPlayerData;
}

inline int UNITS_GetXPosition(D2UnitStrc* pUnit)
{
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

// 0x00000001403808F0
int PLRMODE_UpdateMovement(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nEventCustomId, int nEventCustomParam)
{
    sub_0000000140378760(pGame, pPlayer);

    if (STATES_CheckState(pPlayer, 13))
        sub_0000000140444E20(pGame, pPlayer);

    if (pPlayer && pPlayer->mode == 3 && !sub_0000000140380740(pGame, pPlayer))
        sub_000000014037FF60(pGame, pPlayer, 2);

    int nPathResult = sub_0000000140378850(pGame, pPlayer);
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
        sub_000000014037FE90(pGame, pPlayer, 1, 0, 0);

    return nPathResult;
}
