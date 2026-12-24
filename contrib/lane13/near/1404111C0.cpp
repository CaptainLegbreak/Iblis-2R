// ACT2Q6_Callback08_MonsterKilled (a2q6.cpp). Shape from Iblis-Codex's 1.14d body (0x0059D050, credit Codex). In D2R
// QUESTS_DebugOutput, the QUESTRECORD bit helpers, SUNIT_GetPartyId, QUESTS_TriggerFX and SUNIT_GetServerUnit are
// inlined across files (LTCG); the quest's extra data is part of D2QuestDataStrc, and D2Game_10034_Return has its actual empty Codex QUESTS.CPP2075 body (no call).
#include "D2Assert.h"

typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;

struct D2ActiveRoomStrc;
struct D2PlayerDataStrc;

struct D2UnitStrc
{
    int dwUnitType;                         // 0x00
    uint32_t dwClassId;                     // 0x04
    uint32_t dwUnitId;                      // 0x08
    char unk0x0C[0xD8 - 0x0C];
    D2PlayerDataStrc* pPlayerData;          // 0xD8
    char unk0xE0[0x158 - 0xE0];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};

struct D2QuestControlStrc
{
    char unk0x00[0x2C];
    uint8_t nFXType;                        // 0x2C
};

struct D2GameStrc
{
    char unk0x00[0x106];
    uint8_t nItemsTxtVersion;               // 0x106
    char unk0x107[0x170 - 0x107];
    uint32_t dwGameFrame;                   // 0x170
    char unk0x174[0x21D8 - 0x174];
    D2QuestControlStrc* pQuestControl;      // 0x21D8
    char pad21E0[0x50];
    D2UnitStrc* pPlayerList[128];D2UnitStrc* pMonsterList[128];D2UnitStrc* pObjectList[128];D2UnitStrc* pItemList[128];D2UnitStrc* pMissileList[128];
};

struct D2ObjectsTxt
{
    char unk0x00[0x9C];
    uint32_t dwFrameCnt1;                   // 0x9C
};

struct D2Act2Quest6Strc
{
    char unk0x00;
    uint8_t b21;                            // 0x01
    char unk0x02[3];
    uint8_t bTyraelsDoorInitialized;        // 0x05
    char unk0x06[0x12];
    int nTyraelsDoorObjectMode;             // 0x18
    char unk0x1C[0x10];
    uint32_t nTyraelsDoorGUID;              // 0x2C
    char unk0x30[0x38];
    D2ActiveRoomStrc* pDurielRoom;          // 0x68
};

struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x20 - 0x12];
    D2Act2Quest6Strc ex;                    // 0x20
    char unk0x90[0x280 - 0x90];
    void* pCallback2;                       // 0x280
    char unk0x288[0x2B0 - 0x288];
    void* pCallback8;                       // 0x2B0
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x10 - 0x08];
    D2UnitStrc* pTarget;                    // 0x10
    D2UnitStrc* pPlayer;                    // 0x18
};

typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
typedef bool (*QUESTUPDATE)(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);
typedef void (*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

void sub_000000014033F500(D2GameStrc* pGame, const char* szMessage, int nLength, int nLevel);   // 0x000000014033F500
void QUESTS_StateDebug(D2QuestDataStrc* pQuestData, int nState);   // 0x0000000140367AF0
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks);   // 0x00000001403669E0
D2BitBufferStrc* sub_000000014030DF30(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x000000014030DF30
uint16_t sub_000000014037E960(D2PlayerDataStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014037E960
void sub_000000014037E200(D2GameStrc* pGame, uint16_t nPartyId, PartyCallbackFunction pfCallback, void* pData);   // 0x000000014037E200
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x0000000140378CE0
static __declspec(noinline) D2UnitStrc** sub_0000000140377260(int,D2GameStrc*,unsigned);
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




void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
D2ObjectsTxt* sub_000000014029C050(uint8_t nVersion, int nClassId);   // 0x000000014029C050
void sub_0000000140336310(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, uint32_t dwFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x0000000140336310
bool sub_0000000140410FC0(D2GameStrc* pGame, D2QuestDataStrc* pQuestData);   // 0x0000000140410FC0
void sub_0000000140411010(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x0000000140411010
int sub_000000014036B560(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x000000014036B560
int sub_00000001404110F0(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);   // 0x00000001404110F0
extern int g_0000000141D70684;   // 0x0000000141D70684

inline uint16_t SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pPlayerData && pUnit->dwUnitType == 0)
        return sub_000000014037E960(pUnit->pPlayerData, pUnit);
    return 0xFFFF;
}

inline void QUESTS_TriggerFX(D2GameStrc* pGame, uint8_t nFXType)
{
    pGame->pQuestControl->nFXType = nFXType;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, sub_000000014036B560);
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, uint32_t nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_0000000140377260(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}

inline int GetQ(D2BitBufferStrc* pQuestFlags, int nQuest, int nState) { const int nBit = nQuest * 16 + nState; return (pQuestFlags->pBuffer[nBit >> 3] & (1 << (nBit & 7))) != 0; }
static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
inline void SetQ(D2BitBufferStrc* pQuestFlags, int nQuest, int nState) { const int nBit = nQuest * 16 + nState; pQuestFlags->pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7]; }
inline void OpenDoor(D2QuestDataStrc* pQuestData)
{
    D2Act2Quest6Strc* pQuestDataEx = &pQuestData->ex;
    if (pQuestDataEx->bTyraelsDoorInitialized)
    {
        D2UnitStrc* pTyraelsDoor = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nTyraelsDoorGUID);
        if (pTyraelsDoor)
        {
            sub_000000014027F320(pTyraelsDoor, 1);
            D2ObjectsTxt* pObjectsTxtRecord = sub_000000014029C050(pQuestData->pGame->nItemsTxtVersion, pTyraelsDoor->dwClassId);
            sub_0000000140336310(pQuestData->pGame, pTyraelsDoor, 1, pQuestData->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt1 >> 8), nullptr, 0, 0, 0);
        }
    }
}
// 0x00000001404111C0
void ACT2Q6_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act2Quest6Strc* pQuestDataEx = &pQuestData->ex;
    if (g_0000000141D70684)
        sub_000000014033F500(pQuestData->pGame, "killed duriel for quest", 23, 4);
    if (pQuestData->bNotIntro)
    {
        QUESTS_StateDebug(pQuestData, 3);
        QUESTS_CreateTimer(pQuestData, sub_0000000140410FC0, 8);

        if (pQuestArg->pPlayer)
        {
            D2BitBufferStrc* pQuestFlags = sub_000000014030DF30(pQuestArg->pGame, pQuestArg->pPlayer);
            D2_ASSERT(pQuestFlags);
            if (!GetQ(pQuestFlags, 14, 0) && !GetQ(pQuestFlags, 14, 3) && !GetQ(pQuestFlags, 14, 4) && !GetQ(pQuestFlags, 14, 5))
            {
                SetQ(pQuestFlags, 14, 5);

                const uint16_t nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
                if (nPartyId != 0xFFFF)
                {
                    sub_000000014037E200(pQuestArg->pGame, nPartyId, sub_0000000140411010, nullptr);
                }
            }
        }
    }

    pQuestDataEx->b21 = 1;
    pQuestData->pCallback2 = nullptr;
    pQuestData->pCallback8 = nullptr;
    pQuestDataEx->pDurielRoom = UNITS_GetRoom(pQuestArg->pTarget);
    QUESTS_TriggerFX(pQuestData->pGame, 8);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, sub_00000001404110F0);

    OpenDoor(pQuestData);

    pQuestDataEx->nTyraelsDoorObjectMode = 2;
}
