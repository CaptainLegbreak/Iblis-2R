// 0x000000014053EEF0  Source/D2Game/Unit/SUnitNpc.cpp
// Adapted from Iblis-Codex D2GAME_NPC_ResurrectMerc (1.14d, Source/D2Game/UNIT/SUNITNPC.CPP) and D2MOO (MIT); D2R
// checks the request before it acts: the NPC must be one that revives hirelings, the dead hireling and the price
// the client asked for must be the player's own, and the gold must cover it. Answers the client with packet 0x2A.
#include "D2Assert.h"

struct D2UnitStrc;
struct D2ClientStrc;

struct D2GameStrc
{
    char _unk0x000[0x106];
    unsigned char nDataSet;                          // +0x106
};

// The NPC row this function asks for: whether the NPC revives hirelings.
struct sub_00000001403971A0_Record
{
    char _unk0x00[0x4];
    unsigned char bRevivesHireling;                  // +0x04
};

struct D2PetDataStrc
{
    int nUnk0x00;                                    // +0x00
    int nSeed;                                       // +0x04
    int nHirelingId;                                 // +0x08
};

int UNITS_GetUnitClassId(D2UnitStrc* pUnit, const char*, int);   // 0x0000000140349860
const sub_00000001403971A0_Record* sub_00000001403971A0(unsigned char nDataSet, int nClassId);   // 0x00000001403971A0
D2UnitStrc* sub_00000001404FF1A0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPetType, int bAlive);   // 0x00000001404FF1A0
int UNITS_GetUnitId(D2UnitStrc* pUnit, const char*, int);   // 0x000000014034A330
void* sub_00000001404FF2D0_FindPetData(D2UnitStrc* pPlayer, int nPetId);   // 0x00000001404FF2D0
int sub_00000001403C1AD0(D2UnitStrc* pHireling, int bExpansion, int nHirelingId);   // 0x00000001403C1AD0
int STATLIST_UnitGetStatValue(D2UnitStrc* pUnit, int nStatId, unsigned short nLayer);   // 0x00000001402F5020
int sub_00000001405416D0(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nGold);   // 0x00000001405416D0
void sub_000000014034E190(D2UnitStrc*, unsigned int, int);   // 0x000000014034E190
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x000000014034E5F0
int STATLIST_GetMaxLifeFromUnit(D2UnitStrc* pUnit);   // 0x00000001402F4D20
void STATLIST_SetUnitStat(D2UnitStrc* pUnit, int nStatId, int nValue, unsigned short nLayer);   // 0x00000001402F7D10
void sub_000000014053BF30(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pHireling);   // 0x000000014053BF30
D2ClientStrc* SUNIT_GetClientFromPlayer(D2UnitStrc* pPlayer);   // 0x000000014048FDE0
void sub_0000000140478A50(D2ClientStrc* pClient, unsigned short nArg, int nArg3);   // 0x0000000140478A50
void sub_0000000140480750(D2ClientStrc* pClient, unsigned char nPacket, unsigned char nResult, int nGold, int nUnitGUID, unsigned char nArg6);   // 0x0000000140480750

// A reply that stays pending until the request has passed its checks. The original keeps the callback and its flag
// in one object (16 bytes of frame) and runs it by hand at the end, before the result is set.
template <typename TCallback>
struct D2PendingCall
{
    TCallback tCallback;
    bool bActive;

    __forceinline D2PendingCall(TCallback tFn) : tCallback(tFn), bActive(true) {}
    __forceinline void Dismiss() { bActive = false; }
};

template <typename TCallback>
__forceinline D2PendingCall<TCallback> D2_MakePendingCall(TCallback tFn)
{
    return D2PendingCall<TCallback>(tFn);
}

// 0x000000014053EEF0
int D2GAME_NPC_ResurrectMerc(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pNpc, int nSeed, unsigned int nCost)
{
    int nResult;
    auto tRefused = D2_MakePendingCall([&]()
    {
        sub_0000000140480750(SUNIT_GetClientFromPlayer(pPlayer), 0x2A, 9, STATLIST_UnitGetStatValue(pPlayer, 14, 0), -1, 0);
    });
    if (pNpc && pGame->nDataSet != 1)
    {
        const sub_00000001403971A0_Record* pRecord = sub_00000001403971A0(pGame->nDataSet, UNITS_GetUnitClassId(pNpc, "D2Game\\src\\Unit\\SUnitNpc.cpp", 1339));
        if (pRecord && pRecord->bRevivesHireling && !sub_00000001404FF1A0(pGame, pPlayer, 7, 0))
        {
            D2UnitStrc* pHireling = sub_00000001404FF1A0(pGame, pPlayer, 7, 1);
            if (pHireling)
            {
                const D2PetDataStrc* pPetData = static_cast<const D2PetDataStrc*>(sub_00000001404FF2D0_FindPetData(pPlayer, UNITS_GetUnitId(pHireling, "D2Game\\src\\Unit\\SUnitNpc.cpp", 1346)));
                if (pPetData && pPetData->nSeed == nSeed && nCost >= 1 && nCost <= 0x7FFFFFFF
                    && nCost == sub_00000001403C1AD0(pHireling, pGame->nDataSet != 1, pPetData->nHirelingId))
                {
                    tRefused.Dismiss();
                    const int nGold = STATLIST_UnitGetStatValue(pPlayer, 14, 0);
                    const int nBank = STATLIST_UnitGetStatValue(pPlayer, 15, 0);
                    if (nGold < 0 || nBank < 0 || 0x7FFFFFFF - nGold < nBank || nCost > static_cast<unsigned int>(nGold + nBank))
                    {
                        sub_0000000140480750(SUNIT_GetClientFromPlayer(pPlayer), 0x2A, 12, STATLIST_UnitGetStatValue(pPlayer, 14, 0), -1, 0);
                        nResult = 1;
                    }
                    else
                    {
#line 1363 "D2Game\\src\\Unit\\SUnitNpc.cpp"
                        D2_ASSERT(sub_00000001405416D0(pGame, pPlayer, nCost));
                        sub_000000014034E190(pHireling, 0x10000, 0);
                        UNITS_ChangeAnimMode(pHireling, 1);
                        STATLIST_SetUnitStat(pHireling, 6, STATLIST_GetMaxLifeFromUnit(pHireling), 0);
                        sub_000000014053BF30(pGame, pPlayer, pHireling);
                        sub_0000000140478A50(SUNIT_GetClientFromPlayer(pPlayer), 0xFFFF, 0);
                        const int nHirelingGUID = UNITS_GetUnitId(pHireling, "D2Game\\src\\Unit\\SUnitNpc.cpp", 1371);
                        sub_0000000140480750(SUNIT_GetClientFromPlayer(pPlayer), 0x2A, 5, STATLIST_UnitGetStatValue(pPlayer, 14, 0), nHirelingGUID, 0);
                        nResult = 0;
                    }
                }
            }
        }
    }

    if (tRefused.bActive)
    {
        tRefused.tCallback();
        nResult = 1;
    }

    return nResult;
}
