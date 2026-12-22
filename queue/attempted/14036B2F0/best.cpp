#include "D2Assert.h"

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2PlayerDataStrc
{
    char unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];         // 0x40
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    unsigned int dwUnitId;                  // 0x008
    char unk0x00C[0x10 - 0xC];
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char unk0x018[0x158 - 0x18];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char unk0x000[0x104];
    unsigned char nDifficulty;              // 0x104
    char unk0x105[0x2230 - 0x105];
    D2UnitStrc* pPlayerList[128];       // 0x2230
    D2UnitStrc* pMonsterList[128];      // 0x2630
    D2UnitStrc* pObjectList[128];       // 0x2A30
    D2UnitStrc* pItemList[128];         // 0x2E30
    D2UnitStrc* pMissileList[128];      // 0x3230
};

// Defined here with its verified body: LTCG saw which registers it leaves alone.
// 0x0000000140377260
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

const int g_dwBitMasks[32] = { 1, 2, 4, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768, 65536, 131072, 262144, 524288, 1048576, 2097152, 4194304, 8388608, 16777216, 33554432, 67108864, 134217728, 268435456, 536870912, 1073741824, (-2147483647-1) }; // 0x000000014165ABB0

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (!ppBucket)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitGUID)
            return pUnit;
    }
    return nullptr;
}

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState)
{
    int nBit = nState + 16 * nQuest;
    return pQuestRecord->pBuffer[nBit >> 3] & g_dwBitMasks[nBit & 7];
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestRecord, int nQuest, int nState)
{
    int nBit = nState + 16 * nQuest;
    pQuestRecord->pBuffer[nBit >> 3] |= g_dwBitMasks[nBit & 7];
}

struct PlayerList_14036B2F0
{
    unsigned int aGuids[0x20];              // 0x00
    unsigned short nCount;                  // 0x80
};

// For every listed player whose quest is neither done nor pending, marks it pending and sets its state 13.
// 0x000000014036B2F0
void sub_000000014036B2F0(D2GameStrc* pGame, PlayerList_14036B2F0* pList, int nQuest)
{
    for (unsigned int i = 0; i < pList->nCount; ++i)
    {
        D2UnitStrc* pUnit = SUNIT_GetServerUnit(pGame, 0, pList->aGuids[i]);
        if (!pUnit)
            continue;
        D2_ASSERT(pUnit->dwUnitType == 0);
        D2BitBufferStrc* pQuestRecord = pUnit->pPlayerData->pQuestData[pGame->nDifficulty];
        D2_ASSERT(pQuestRecord);
        if (!QUESTRECORD_GetQuestState(pQuestRecord, nQuest, 0) && !QUESTRECORD_GetQuestState(pQuestRecord, nQuest, 1))
        {
            QUESTRECORD_SetQuestState(pQuestRecord, nQuest, 13);
            QUESTRECORD_SetQuestState(pQuestRecord, nQuest, 1);
        }
    }
}
