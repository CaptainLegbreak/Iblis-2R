#include "D2Assert.h"

struct D2UnitStrc;
struct D2GameStrc
{
    char p00[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x212B];
    D2UnitStrc* pPlayerList[128];          // 0x2230
    D2UnitStrc* pMonsterList[128];         // 0x2630
    D2UnitStrc* pObjectList[128];          // 0x2A30
    D2UnitStrc* pItemList[128];            // 0x2E30
    D2UnitStrc* pMissileList[128];         // 0x3230
};
struct D2BitBufferStrc { unsigned char* pBuffer; };
struct D2PlayerDataStrc
{
    char p00[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x40
};
struct PlayerList
{
    unsigned int playerIds[32];              // 0x00
    unsigned short playerCount;             // 0x80
};
static const int g_dwBitMasks[8] = {1, 2, 4, 8, 16, 32, 64, 128};   // 0x000000014165ABB0
struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int id;                        // 0x008
    char p0C[0x4];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// The verified bucket lookup, kept here so the compiler sees which registers it leaves alone, as the original's
// whole-program build did.
// 0x0000000140377260
static D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
{
    switch (nUnitType)
    {
    case 0:
        return &pGame->pPlayerList[nUnitGUID & 0x7F];
    case 1:
        return &pGame->pMonsterList[nUnitGUID & 0x7F];
    case 2:
        return &pGame->pObjectList[nUnitGUID & 0x7F];
    case 3:
        return &pGame->pMissileList[nUnitGUID & 0x7F];
    case 4:
        return &pGame->pItemList[nUnitGUID & 0x7F];
    }
    return nullptr;
}

inline D2UnitStrc* FindUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
        if (pUnit->id == nUnitId)
            return pUnit;
    return nullptr;
}

inline D2BitBufferStrc* GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2_ASSERT(pPlayer->dwUnitType == 0);
    return pPlayer->pPlayerData->pQuestFlags[pGame->nSlot];
}

inline int GetFlag(D2BitBufferStrc* pBits, int nQuest, int nFlag)
{
    D2_ASSERT(pBits);
    const int nBit = nQuest * 16 + nFlag;
    return pBits->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7];
}

inline void SetFlag(D2BitBufferStrc* pBits, int nQuest, int nFlag)
{
    D2_ASSERT(pBits);
    const int nBit = nQuest * 16 + nFlag;
    unsigned char* pData = pBits->pBuffer;
    const int nMask = g_dwBitMasks[nBit & 7];
    pData[nBit >> 3] |= nMask;
}

// Gives every listed player quest flags 13 and 1 of a quest, unless the player already has its flag 0 or 1.
// 0x000000014036B2F0
void sub_000000014036B2F0(D2GameStrc* pGame, PlayerList* pList, int nQuest)
{
    for (int i = 0; i < pList->playerCount; ++i)
    {
        D2UnitStrc* pPlayer = FindUnit(pGame, 0, pList->playerIds[i]);
        if (!pPlayer)
            continue;
        D2BitBufferStrc* pFlags = GetQuestFlags(pGame, pPlayer);
        if (!GetFlag(pFlags, nQuest, 0) && !GetFlag(pFlags, nQuest, 1))
        {
            SetFlag(pFlags, nQuest, 13);
            SetFlag(pFlags, nQuest, 1);
        }
    }
}
