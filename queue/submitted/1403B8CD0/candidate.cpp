// Adapted from Iblis-Codex ACT2Q6_Callback08_MonsterKilled (1.14d) and D2MOO's a2q6.cpp (MIT).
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
    D2PlayerDataStrc* pUnkD8;          // 0xD8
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
    uint8_t nState;                        // 0x2C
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

struct D2TxtRecord_0000000140254330
{
    char unk0x00[0x9C];
    uint32_t dwFrameCnt1;                   // 0x9C
};

struct D2Act2Quest6Strc
{
    char p00[0x1];
    uint8_t bDurielKilled;                  // 0x01
    char p02[0x3];
    uint8_t bTyraelsDoorInitialized;        // 0x05
    char p06[0x12];
    int nTyraelsDoorObjectMode;             // 0x18
    char p1C[0x10];
    uint32_t nTyraelsDoorGUID;              // 0x2C
    char p30[0x38];
    D2ActiveRoomStrc* pDurielRoom;          // 0x68
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    uint8_t bNotIntro;                      // 0x11
    char unk0x12[0x14 - 0x12];
    uint8_t fState;                         // 0x14
    char unk0x15[0x20 - 0x15];
    D2Act2Quest6Strc tQuestDataEx;          // 0x20
    char unk0x90[0x280 - 0x90];
    void* pfCallback;                       // 0x280
    char unk0x288[0x2B0 - 0x288];
    void* p2B0;                       // 0x2B0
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

struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
void QUESTS_CreateTimer(D2QuestDataStrc* pQuest, QUESTUPDATE pfnCallback, int nTicks);   // 0x000000014031B570
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
unsigned short PartyId(void* pD8, D2UnitStrc* pPlayer);   // 0x00000001403330E0
void PARTY_ForAllMembersDo(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pfCallback, void* pData);   // 0x0000000140332B40
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x0000000140237CA0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, void* pArg, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int,D2GameStrc*,unsigned);
// 0x000000014032BC10
static D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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




void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380
// iblis: differs the same object under the type this unit uses
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nClassId);   // 0x0000000140254330
void EVENT_ScheduleTimer(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEvent, uint32_t dwFrame, void* pArg5, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
struct Quest;
bool sub_00000001403B8AD0(D2GameStrc* pGame, Quest* pQuest);   // 0x00000001403B8AD0
void sub_00000001403B8B20(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001403B8B20
int sub_0000000140320170(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x0000000140320170
int sub_00000001403B8C00(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001403B8C00

static const int gnQuestStateMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };

inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    const int nBit = nQuest * 16 + nState;
    return (pQuestFlags->pBuffer[nBit >> 3] & gnQuestStateMasks[nBit & 7]) != 0;
}

inline void QUESTRECORD_SetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    D2_ASSERT(pQuestFlags);
    unsigned char* pBuffer = pQuestFlags->pBuffer;
    const int nBit = nQuest * 16 + nState;
    pBuffer[nBit >> 3] |= gnQuestStateMasks[nBit & 7];
}

__forceinline void QUESTS_SetState(D2QuestDataStrc* pQuestData, int nState)
{
    char szMessage[128];
    pQuestData->fState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), szMessage);
}

inline uint16_t SUNIT_GetPartyId(D2UnitStrc* pUnit)
{
    if (pUnit && pUnit->pUnkD8 && pUnit->dwUnitType == 0)
        return PartyId(pUnit->pUnkD8, pUnit);
    return 0xFFFF;
}

inline void QUESTS_TriggerFX(D2GameStrc* pGame, uint8_t nState)
{
    pGame->pQuestControl->nState = nState;
    SUNIT_IterateUnitsOfType(pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_0000000140320170));
}

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, uint32_t nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->dwUnitId == nUnitId)
            return pUnit;
    }
    return nullptr;
}

// 0x00000001403B8CD0
void ACT2Q6_Callback08_MonsterKilled(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    QUESTS_StateDebug(reinterpret_cast<QuestGame_14031BB80*>(pQuestData->pGame), "killed duriel for quest");
    if (pQuestData->bNotIntro)
    {
        QUESTS_SetState(pQuestData, 3);
        QUESTS_CreateTimer(pQuestData, reinterpret_cast<QUESTUPDATE>(sub_00000001403B8AD0), 8);

        if (pQuestArg->pPlayer)
        {
            D2BitBufferStrc* pQuestFlags = sub_00000001402C4E80(pQuestArg->pGame, pQuestArg->pPlayer);
            if (!QUESTRECORD_GetQuestState(pQuestFlags, 14, 0) && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 3)
                && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 4) && !QUESTRECORD_GetQuestState(pQuestFlags, 14, 5))
            {
                QUESTRECORD_SetQuestState(pQuestFlags, 14, 5);

                const uint16_t nPartyId = SUNIT_GetPartyId(pQuestArg->pPlayer);
                if (nPartyId != 0xFFFF)
                {
                    PARTY_ForAllMembersDo(pQuestArg->pGame, nPartyId, reinterpret_cast<PartyCallbackFunction>(sub_00000001403B8B20), nullptr);
                }
            }
        }
    }

    D2Act2Quest6Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    pQuestDataEx->bDurielKilled = 1;
    pQuestData->pfCallback = nullptr;
    pQuestData->p2B0 = nullptr;
    pQuestDataEx->pDurielRoom = UNITS_GetRoom(pQuestArg->pTarget);
    QUESTS_TriggerFX(pQuestData->pGame, 8);
    SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, nullptr, reinterpret_cast<SUNIT_IterateCallback>(sub_00000001403B8C00));

    if (pQuestDataEx->bTyraelsDoorInitialized)
    {
        D2UnitStrc* pTyraelsDoor = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nTyraelsDoorGUID);
        if (pTyraelsDoor)
        {
            UNITS_ChangeAnimMode(pTyraelsDoor, 1);
            D2TxtRecord_0000000140254330* pObjectsTxtRecord = sub_0000000140254330(pQuestData->pGame->nItemsTxtVersion, pTyraelsDoor->dwClassId);
            EVENT_ScheduleTimer(pQuestData->pGame, pTyraelsDoor, 1, pQuestData->pGame->dwGameFrame + (pObjectsTxtRecord->dwFrameCnt1 >> 8), nullptr, 0, 0, 0);
            pQuestDataEx->nTyraelsDoorObjectMode = 2;
        }
        else
        {
            pQuestDataEx->nTyraelsDoorObjectMode = 2;
        }
        return;
    }
    pQuestDataEx->nTyraelsDoorObjectMode = 2;
}
