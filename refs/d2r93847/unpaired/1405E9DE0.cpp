// 0x00000001405E9DE0  Source/D2Game/Quests/a3q5.cpp
// Adapted from Iblis-Codex OBJECTS_OperateFunction53_CompellingOrb (1.14d, Source/D2Game/Quests/a3q5.cpp) and D2MOO
// (MIT): striking the Compelling Orb with Khalim's Will (of the game's difficulty, in hand) twice smashes it, takes
// Khalim's parts and opens the way to Durance of Hate; anything else plays the refusal sound.
// D2R declares it with pOp only (no nOperate), which frees rdx's home slot for the optional-bool temporaries.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2BitBufferStrc;
struct D2InventoryStrc;
struct D2SeedStrc;
struct D2QuestDataStrc;

struct D2GameStrc
{
    char _unk0x000[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nDataSet;                          // +0x106
    char _unk0x107[0x69];
    int dwGameFrame;                                 // +0x170
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

struct D2ObjOperateFnStrc
{
    D2GameStrc* pGame;                               // +0x00
    D2UnitStrc* hObject;                             // +0x08
    D2UnitStrc* hPlayer;                             // +0x10
    D2SeedStrc* pSeed;                               // +0x18
    int nObjectIdx;                                  // +0x20
};

struct D2ItemsTxt
{
    char _unk0x000[0x13A];
    unsigned char nQuest;                            // +0x13A
    unsigned char nQuestDiffCheck;                   // +0x13B
};

struct D2ObjectsTxt
{
    char _unk0x00[0x98];
    unsigned int dwFrameCnt[8];                             // +0x98
};

struct D2Act3Quest5Strc
{
    int nLastKilledMonsterGUID;                      // +0x00
    unsigned char bOrmusActivated;                   // +0x04
    unsigned char bMonstersSpawned;                  // +0x05
    char _unk0x06[0x6];
    unsigned char bOrbSmashed;                       // +0x0C
    char _unk0x0D[0x1F];
    int nCompellingOrbGUID;                          // +0x2C
    int nSpawnCount;                                 // +0x30
    int nMonstersLeftToKill;                         // +0x34
    int nHits;                                       // +0x38
};

typedef void(*QUESTSEQFILTER)(D2QuestDataStrc* pQuestData);

struct D2QuestDataStrc
{
    int nQuestId;                                    // +0x00
    char _unk0x04[0x4];
    D2GameStrc* pGame;                               // +0x08
    unsigned char nActNo;                            // +0x10
    unsigned char bNotIntro;                         // +0x11
    char _unk0x12[0xE];
    D2Act3Quest5Strc tAct3Quest5;                    // +0x20
    char _unk0x5C[0x2AC];
    QUESTSEQFILTER pfSeqFilter;                      // +0x308
};

struct D2OptionalBoolStrc
{
    D2OptionalBoolStrc() : bHasValue(false) {}
    bool bValue;
    bool bHasValue;
};

typedef void(*PartyCallbackFunction)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);

unsigned int UNITS_GetUnitMode(const D2UnitStrc* pUnit);   // 0x000000014034AB60
D2UnitStrc* ITEMS_FindQuestItem(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int dwItemCode);   // 0x0000000140441980
int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x0000000140349860
D2ItemsTxt* DATATBLS_GetItemsTxtRecord(unsigned char nDataFlag, int nItemId);   // 0x0000000140314110
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
D2InventoryStrc* UNITS_GetInventory(D2UnitStrc* pUnit, const char* szFile, int nLine);   // 0x000000014034A360
D2UnitStrc* INVENTORY_GetLeftHandWeapon(D2InventoryStrc* pInventory);   // 0x0000000140387690
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
int QUESTRECORD_GetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C50
void QUESTRECORD_SetQuestState(D2BitBufferStrc* hQuestRecord, int nQuest, int nState);   // 0x0000000140325C00
D2QuestDataStrc* QUESTS_GetQuestData(D2GameStrc* pGame, int nId);   // 0x0000000140518220
void sub_0000000140518720(D2GameStrc* pGame, D2UnitStrc* pUnit, unsigned int nTag, const D2OptionalBoolStrc& tFlag);   // 0x0000000140518720
D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* ptGame, int nUnitType, int nUnitGUID);   // 0x000000014048FE80
void sub_00000001404A7930(D2GameStrc* pGame, D2UnitStrc* pUnit, int nMode, int nX, int nY);   // 0x00000001404A7930
void QUESTSFX_SpawnCompellingOrbMissile(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001405A8120
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
const D2ObjectsTxt* DATATBLS_GetObjectsTxtRecord(unsigned char nDataFlag, int nObjectId);   // 0x000000014038FD00
void EVENT_SetEvent(D2GameStrc* pGame, D2UnitStrc* pUnit, int nEventType, int nExpireFrame, int nCustomId, int nCustomParam, int nUnk);   // 0x000000014048B720
void QUESTS_TriggerFX(D2GameStrc* pGame, unsigned char nFX);   // 0x0000000140517DB0
unsigned short SUNIT_GetPartyId(D2UnitStrc* pPlayer);   // 0x000000014048E480
void PARTY_IteratePartyMembers(D2GameStrc* pGame, unsigned short nPartyId, PartyCallbackFunction pCallback, void* pArgs);   // 0x0000000140506ED0
void sub_00000001405EC590(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pArgs);   // 0x00000001405EC590
void SUNIT_AttachSound(D2UnitStrc* pUnit, unsigned short nSoundId, D2UnitStrc* pTarget);   // 0x0000000140491960

inline D2BitBufferStrc* PLAYER_GetQuestFlags(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    return UNITS_GetPlayerData(pPlayer)->pQuestData[pGame->nDifficulty];
}

template <typename TCallback>
struct D2ScopeExit
{
    TCallback tCallback;
    bool bActive;

    __forceinline D2ScopeExit(TCallback tFn) : tCallback(tFn), bActive(true) {}
    __forceinline ~D2ScopeExit()
    {
        if (bActive)
        {
            tCallback();
        }
    }
    __forceinline void Dismiss() { bActive = false; }
};

template <typename TCallback>
__forceinline D2ScopeExit<TCallback> D2_MakeScopeExit(TCallback tFn)
{
    return D2ScopeExit<TCallback>(tFn);
}

// 0x00000001405E9DE0
int OBJECTS_OperateFunction53_CompellingOrb(D2ObjOperateFnStrc* pOp)
{
    if (UNITS_GetUnitMode(pOp->hObject) != 0)
    {
        return 0;
    }

    auto tRefusal = D2_MakeScopeExit([&]() { SUNIT_AttachSound(pOp->hPlayer, 20, pOp->hPlayer); });

    D2UnitStrc* pItem = ITEMS_FindQuestItem(pOp->pGame, pOp->hPlayer, ' 2fq');
    if (!pItem)
    {
        return 0;
    }

#line 753 "D2Game\\src\\Quests\\a3q5.cpp"
    const int nItemId = UNITS_GetUnitClassId(pItem, __FILE__, __LINE__);
    const unsigned char nDataSet = pOp->pGame->nDataSet;
    const D2ItemsTxt* pItemsTxtRecord = DATATBLS_GetItemsTxtRecord(nDataSet, nItemId);
    if (pItemsTxtRecord->nQuest && pItemsTxtRecord->nQuestDiffCheck && STATLIST_UnitGetStatValue(pItem, 356, 0) != pOp->pGame->nDifficulty)
    {
        return 0;
    }

#line 755 "D2Game\\src\\Quests\\a3q5.cpp"
    if (INVENTORY_GetLeftHandWeapon(UNITS_GetInventory(pOp->hPlayer, __FILE__, __LINE__)) != pItem)
    {
        return 0;
    }

    if (QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 18, 0))
    {
        return 0;
    }

    tRefusal.Dismiss();

    D2QuestDataStrc* pQuestData = QUESTS_GetQuestData(pOp->pGame, 19);
    D2Act3Quest5Strc* pQuestDataEx = &pQuestData->tAct3Quest5;
    ++pQuestDataEx->nHits;
    if (pQuestDataEx->nHits < 2)
    {
        return 1;
    }

    sub_0000000140518720(pOp->pGame, pOp->hPlayer, ' yeq', D2OptionalBoolStrc());
    sub_0000000140518720(pOp->pGame, pOp->hPlayer, ' rhq', D2OptionalBoolStrc());
    sub_0000000140518720(pOp->pGame, pOp->hPlayer, ' rbq', D2OptionalBoolStrc());
    sub_0000000140518720(pOp->pGame, pOp->hPlayer, ' 1fq', D2OptionalBoolStrc());
    sub_0000000140518720(pOp->pGame, pOp->hPlayer, ' 2fq', D2OptionalBoolStrc());

    QUESTRECORD_SetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 18, 0);
    QUESTRECORD_SetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 18, 13);
    if (QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 21, 4)
        && !QUESTRECORD_GetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 21, 0))
    {
        QUESTRECORD_SetQuestState(PLAYER_GetQuestFlags(pOp->pGame, pOp->hPlayer), 21, 0);
    }

    D2UnitStrc* pCompellingOrb = SUNIT_GetServerUnit(pOp->pGame, 1, pQuestDataEx->nCompellingOrbGUID);
    if (pCompellingOrb)
    {
        sub_00000001404A7930(pOp->pGame, pCompellingOrb, 0, 0, 0);
        QUESTSFX_SpawnCompellingOrbMissile(pOp->pGame, pCompellingOrb);
    }

    UNITS_ChangeAnimMode(pOp->hObject, 1);
#line 783 "D2Game\\src\\Quests\\a3q5.cpp"
    const int nObjectId = UNITS_GetUnitClassId(pOp->hObject, __FILE__, __LINE__);
    const unsigned char nObjectDataSet = pOp->pGame->nDataSet;
    const D2ObjectsTxt* pObjectsTxtRecord = DATATBLS_GetObjectsTxtRecord(nObjectDataSet, nObjectId);
    EVENT_SetEvent(pOp->pGame, pOp->hObject, 1, (pObjectsTxtRecord->dwFrameCnt[1] >> 8) + pOp->pGame->dwGameFrame, 0, 0, 0);
    pQuestDataEx->bOrbSmashed = 1;
    QUESTS_TriggerFX(pQuestData->pGame, 10);
    pQuestData->pfSeqFilter(pQuestData);

    const unsigned short nPartyId = SUNIT_GetPartyId(pOp->hPlayer);
    if (nPartyId != 0xFFFF)
    {
        PARTY_IteratePartyMembers(pOp->pGame, nPartyId, sub_00000001405EC590, nullptr);
    }

#line 792 "D2Game\\src\\Quests\\a3q5.cpp"
    D2_ASSERT(UNITS_GetUnitMode(pOp->hObject) != 0);
    return 1;
}
