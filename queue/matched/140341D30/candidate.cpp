#include "D2Assert.h"

struct D2DrlgActStrc;
struct D2QuestDataStrc;
struct D2UnitStrc;
struct D2TextHeaderStrc;
struct D2ClientStrc;

struct D2CoordStrc
{
    int nX;                                 // 0x000
    int nY;                                 // 0x004
};

struct D2DynamicPathStrc
{
    char p000[0x2];
    unsigned short wPosX;                   // 0x002
    char p004[0x2];
    unsigned short wPosY;                   // 0x006
};

struct D2StaticPathStrc
{
    char p000[0x10];
    D2CoordStrc tCoord;                     // 0x010
};

struct D2SeedStrc
{
    unsigned int nLowSeed;                  // 0x00
    unsigned int nHighSeed;                 // 0x04
};

struct D2BitBufferStrc
{
    unsigned char* pBuffer;                 // 0x00
};

struct D2QuestInfoStrc
{
    D2QuestDataStrc* pLastQuest;            // 0x000
    int bExecuting;                         // 0x008
    int bPickedSet;                         // 0x00C
    D2BitBufferStrc* pQuestFlags;           // 0x010
};

struct D2GameStrc
{
    char p000[0x104];
    unsigned char nSlot;                    // 0x104
    char p105[0x1];
    unsigned char nItemsTxtVersion;         // 0x106
    char p107[0x69];
    int dwGameFrame;                        // 0x170
    char p174[0xC];
    D2DrlgActStrc* pAct[5];                 // 0x180
    char p1A8[0x2030];
    D2QuestInfoStrc* pQuestControl;         // 0x21D8
    char p21E0[0x50];
    D2UnitStrc* pPlayerList[128];           // 0x2230
    D2UnitStrc* pMonsterList[128];          // 0x2630
    D2UnitStrc* pObjectList[128];           // 0x2A30
    D2UnitStrc* pItemList[128];             // 0x2E30
    D2UnitStrc* pMissileList[128];          // 0x3230
};

struct D2PlayerDataStrc
{
    char p000[0x40];
    D2BitBufferStrc* pQuestFlags[3];        // 0x040
    char p058[0x98];
    D2ClientStrc* pClient;                  // 0x0F0
};

struct D2UnitStrc
{
    int dwUnitType;                         // 0x000
    int dwClassId;                          // 0x004
    int id;                                 // 0x008
    int nAnimMode;                          // 0x00C
    D2PlayerDataStrc* pPlayerData;          // 0x010
    char p018[0x10];
    D2SeedStrc pSeed;                       // 0x028
    char p030[0x8];
    union
    {
        D2DynamicPathStrc* pDynamicPath;    // 0x038
        D2StaticPathStrc* pStaticPath;      // 0x038
    };
    char p040[0x98];
    D2GameStrc* pUnkD8;                     // 0x0D8
    char p0E0[0x78];
    D2UnitStrc* pListNext;                  // 0x158
    D2UnitStrc* pRoomNext;                  // 0x160
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x000
    char p008[0x8];
    D2UnitStrc* pTarget;                    // 0x010
    D2UnitStrc* pPlayer;                    // 0x018
    char p020[0x8];
    union
    {
        D2TextHeaderStrc* pTextControl;     // 0x028
        unsigned short nNPCNo;              // 0x028
    };
    unsigned short nMessageIndex;           // 0x030
};

struct D2QuestGUIDStrc
{
    int dwPlayerGUIDs[32];                  // 0x00
    unsigned short nGUIDCount;              // 0x80
};

struct D2QuestDataStrc
{
    int id;                                 // 0x000
    char p004[0x4];
    D2GameStrc* pGame;                      // 0x008
    char p010[0x1];
    bool bNotIntro;                         // 0x011
    char p012[0x1];
    unsigned char nState;                   // 0x013
    unsigned char fState;                   // 0x014
    char p015[0x3];
    int nTargetQuest;                       // 0x018
    unsigned char nStatusFlags;             // 0x01C
    char p01D[0x1CB];
    D2QuestGUIDStrc players;                // 0x1E8
    char p26C[0x4];
    void (*pfCallback[16])(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg);// 0x270
    int nQuest;                             // 0x2F0
    int nQuest2;                            // 0x2F4
    char p2F8[0x10];
    void (*pfSeqFilter)(D2QuestDataStrc* pQuestData);// 0x308
    D2QuestDataStrc* next;                  // 0x310
};

template <typename T>
inline T* GetDataEx(D2QuestDataStrc* pQuestData)
{
    return reinterpret_cast<T*>(reinterpret_cast<char*>(pQuestData) + 0x20);
}

void Event(D2GameStrc* pGame, D2UnitStrc* pUnit, int nType, unsigned int nFrame, void* pCallback, int nArg6, int nArg7, int nArg8);   // 0x00000001402EC000
void UNITS_ChangeAnimMode(D2UnitStrc* pUnit, int nMode);   // 0x0000000140238380

// Its body in view (non-original): the link knew that it leaves r8 and r9 alone.
static __declspec(noinline) D2UnitStrc** sub_000000014032BC10(int nUnitType, D2GameStrc* pGame, unsigned int nUnitGUID)   // 0x000000014032BC10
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

inline D2UnitStrc* SUNIT_GetServerUnit(D2GameStrc* pGame, int nUnitType, int nUnitId)
{
    D2_ASSERT(pGame);
    D2UnitStrc** ppList = sub_000000014032BC10(nUnitType, pGame, nUnitId);
    if (!ppList)
        return nullptr;
    for (D2UnitStrc* pUnit = *ppList; pUnit; pUnit = pUnit->pListNext)
    {
        if (pUnit->id == nUnitId)
            return pUnit;
    }
    return nullptr;
}

struct D2Act5Quest5Strc
{
    char p000[0x4];
    bool bTimerActive;                      // 0x004
    char p005[0x7];
    int nActivePortalCount;                 // 0x00C
    char p010[0x1];
    bool bStatuesReset;                     // 0x011
    char p012[0x2];
    int nAncientStatueGUID[3];              // 0x014
    int nAncientMonsterGUID[3];             // 0x020
    bool bAncientMonsterSpawned[4];         // 0x02C
    int nAncientStatueObjectMode[3];        // 0x030
    bool bAncientStatueRespawned[3];        // 0x03C
};
struct D2TxtRecord_0000000140254330
{
    char p000[0x98];
    unsigned int dwFrameCnt[8];             // 0x098
};
D2TxtRecord_0000000140254330* sub_0000000140254330(unsigned char nVersion, unsigned int nId);   // 0x0000000140254330

// Timer: puts each marked Ancient statue into its operating mode, until all three were found.
// 0x0000000140341D30
bool ACT5Q5_Timer_ResetAncientStatues(D2GameStrc* pGame, D2QuestDataStrc* pQuestData)
{
    D2Act5Quest5Strc* pQuestDataEx = GetDataEx<D2Act5Quest5Strc>(pQuestData);
    bool bRetry = false;
    if (pQuestDataEx->nActivePortalCount != 0 || !pQuestDataEx->bStatuesReset)
    {
        pQuestDataEx->bTimerActive = false;
        return true;
    }
    for (long long i = 0; i < 3; ++i)
    {
        if (pQuestDataEx->bAncientStatueRespawned[i])
        {
            D2UnitStrc* pStatue = SUNIT_GetServerUnit(pQuestData->pGame, 2, pQuestDataEx->nAncientStatueGUID[i]);
            if (pStatue)
            {
                UNITS_ChangeAnimMode(pStatue, 1);
                Event(pGame, pStatue, 1, pGame->dwGameFrame + (sub_0000000140254330(pGame->nItemsTxtVersion, pStatue->dwClassId)->dwFrameCnt[1] >> 8), nullptr, 0, 0, 0);
                pQuestDataEx->bAncientStatueRespawned[i] = false;
                pQuestDataEx->nAncientStatueObjectMode[i] = 2;
            }
            else
            {
                bRetry = true;
            }
        }
    }
    if (bRetry)
        return false;
    pQuestDataEx->bTimerActive = false;
    return true;
}
