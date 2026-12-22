// The helpers defined inline have no call here: the link inlined them.

#include "D2Assert.h"

struct D2UnitStrc;
struct D2ActiveRoomStrc;

struct D2AiControlStrc
{
    char unk0x00[0x78];
    void* pMapAi;                           // 0x78
};
struct D2MonsterDataStrc
{
    char unk0x00[0x38];
    D2AiControlStrc* pAiControl;            // 0x38
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    char unk0x0C[0x4];
    D2MonsterDataStrc* pMonsterData;        // 0x010
    char unk0x18[0x140];
    D2UnitStrc* pListNext;                  // 0x158
};

struct D2GameStrc
{
    char unk0x00[0x2230];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2MapAIStrc
{
    void* unk0x00;
    void* pPosition;                        // 0x08
};

struct D2QuestDataStrc
{
    char unk0x00[0xAC];
    int nTimerInvocations;                  // 0x0AC
    bool bDrehyaIcedMonsterSpawned;         // 0x0B0
    char unk0xB1[0x7];
    int nDrehyaIcedMonsterGUID;             // 0x0B8
    char unk0xBC[0x54];
    int nDrehyaOutsideTownX;                // 0x110
    int nDrehyaOutsideTownY;                // 0x114
    char unk0x118[0x4];
    unsigned int nFrozenAnyaObjectGUID;     // 0x11C
    bool bTimerActive;                      // 0x120
    char unk0x121[0x7];
    D2MapAIStrc* pDrehyaMapAI;              // 0x128
    char unk0x130[0x8];
    bool bDrehyaMapAIChanged;               // 0x138
};

struct Owner_14023CB20;
struct State_1403893F0;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc* pUnit);   // 0x000000014027EBF0
void sub_000000014027F320(D2UnitStrc* pUnit, int nMode);   // 0x000000014027F320
D2UnitStrc* sub_000000014036BC40(D2GameStrc* pGame, int nX, int nY, D2ActiveRoomStrc* pRoom, int nUnused, short nClassId);   // 0x000000014036BC40
void sub_000000014023CB20(Owner_14023CB20* pRoom, int nUnitType, int nUnitGUID);   // 0x000000014023CB20
void sub_00000001402AA400(D2UnitStrc* pUnit);   // 0x00000001402AA400
bool sub_00000001403893F0(State_1403893F0* pState);   // 0x00000001403893F0
D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID);

// Defined here because the original keeps the id in r8d across the call: the link knew the callee leaves it alone.
// 0x0000000140377260
__declspec(noinline) D2UnitStrc** sub_0000000140377260(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, unsigned int nUnitGUID)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppBucket = sub_0000000140377260(nUnitType, pGame, nUnitGUID);
    if (ppBucket)
    {
        for (D2UnitStrc* pUnit = *ppBucket; pUnit; pUnit = pUnit->pListNext)
        {
            if (pUnit->id == nUnitGUID)
                return pUnit;
        }
    }
    return nullptr;
}

inline D2AiControlStrc* AIGENERAL_GetAiControlFromUnit(D2UnitStrc* pUnit)
{
    if (pUnit->dwUnitType == 1 && pUnit->pMonsterData)
        return pUnit->pMonsterData->pAiControl;
    return nullptr;
}

inline void AIUTIL_MoveMapAi(D2MapAIStrc** ppSource, void** ppDestination)
{
    *ppDestination = *ppSource;
    *ppSource = nullptr;
}

// Timer of the frozen Anya: the first run starts her thaw, the second replaces the object by the monster and hands it
// the quest's map AI.
// 0x000000014038BC50
bool ACT5Q3_SpawnDrehyaIcedMonsterOutsideTown(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    if (pQuestData->bDrehyaIcedMonsterSpawned)
        return false;
    D2UnitStrc* pFrozenDrehya = SUNIT_GetServerUnit(pGame, 2, pQuestData->nFrozenAnyaObjectGUID);
    if (!pQuestData->nTimerInvocations)
    {
        if (pFrozenDrehya)
            sub_000000014027F320(pFrozenDrehya, 2);
        pQuestData->nTimerInvocations = 1;
    }
    else if (pQuestData->nTimerInvocations == 1)
    {
        pQuestData->nTimerInvocations = 2;
        if (pFrozenDrehya)
        {
            D2ActiveRoomStrc* pRoom = UNITS_GetRoom(pFrozenDrehya);
            D2UnitStrc* pDrehya = sub_000000014036BC40(pGame, pQuestData->nDrehyaOutsideTownX, pQuestData->nDrehyaOutsideTownY, pRoom, 1, 527);
            if (pDrehya)
            {
                const int nUnitGUID = pFrozenDrehya->id;
                const int nUnitType = pFrozenDrehya->dwUnitType;
                sub_000000014023CB20(reinterpret_cast<Owner_14023CB20*>(UNITS_GetRoom(pFrozenDrehya)), nUnitType, nUnitGUID);
                sub_00000001402AA400(pFrozenDrehya);
                D2AiControlStrc* pAiControl = AIGENERAL_GetAiControlFromUnit(pDrehya);
                if (pQuestData->pDrehyaMapAI && pQuestData->pDrehyaMapAI->pPosition && !pQuestData->bDrehyaMapAIChanged)
                {
                    AIUTIL_MoveMapAi(&pQuestData->pDrehyaMapAI, &pAiControl->pMapAi);
                    pQuestData->bDrehyaMapAIChanged = true;
                }
                pQuestData->nDrehyaIcedMonsterGUID = pDrehya->id;
                pQuestData->bDrehyaIcedMonsterSpawned = true;
                sub_00000001403893F0(reinterpret_cast<State_1403893F0*>(pQuestData));
                pQuestData->bTimerActive = false;
                return true;
            }
        }
    }
    return false;
}
