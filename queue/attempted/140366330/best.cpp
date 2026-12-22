#include "D2Assert.h"

// Tells the quests that follow a unit that it was killed (quest event 8), and by which player: the killer itself, or
// the player who owns the monster that did it. Champions with some modifiers and the act bosses count for every quest.
struct Link;
struct AiControl_140366330
{
    char p000[0x60];
    void* pMinionOwner;                 // 0x60
    int nOwnerId;                       // 0x68
    int nOwnerType;                     // 0x6C
};
struct MonsterData_140366330
{
    char p000[0x1A];
    unsigned char nTypeFlags;           // 0x1A
    char p01B[0x2A - 0x1B];
    short nBossId;                      // 0x2A
    char p02C[0x38 - 0x2C];
    AiControl_140366330* pAiControl;    // 0x38
};
struct D2GameStrc;
struct D2UnitStrc;
struct Unit
{
    int type;                           // 0x00
    int classId;                        // 0x04
    char p08[8];
    MonsterData_140366330* pMonsterData;    // 0x10
    char p18[0xC0 - 0x18];
    Link* quests;                       // 0xC0
};
struct Client_140366330
{
    char p000[0x29C];
    int nUnitType;                      // 0x29C
    int nUnitId;                        // 0x2A0
    int n2A4;                           // 0x2A4
    Unit* pPlayer;                      // 0x2A8
    char p2B0[0x2E0 - 0x2B0];
    D2GameStrc* pGame;                  // 0x2E0
    char p2E8[0x510 - 0x2E8];
    unsigned char nFlags;               // 0x510
};
struct Game
{
    char p000[0x101];
    unsigned char nGameType;            // 0x101
    char p102[0x106 - 0x102];
    unsigned char version;              // 0x106
    char p107[0x138 - 0x107];
    Client_140366330* pClients;         // 0x138
};
struct Args
{
    Game* game;                         // 0x00
    int event;                          // 0x08
    int pad;
    Unit* target;                       // 0x10
    Unit* source;                       // 0x18
    unsigned long long p20, p28;
    void* p30;
};

D2UnitStrc* sub_00000001403772D0(D2GameStrc* game, int type, int id);   // 0x00000001403772D0
int sub_0000000140365B00(unsigned char nVersion, int nIndex);   // 0x0000000140365B00
void sub_0000000140366220(Args* args, bool forced);   // 0x0000000140366220

static inline Unit* GetPlayer_140366330(Client_140366330* pClient)
{
    if (pClient->nFlags & 1)
        return pClient->pPlayer;
    if (pClient->pPlayer == nullptr)
        return pClient->pPlayer;
    Unit* pPlayer = (Unit*)sub_00000001403772D0(pClient->pGame, pClient->nUnitType, pClient->nUnitId);
    if (!pPlayer)
        pClient->pPlayer = nullptr;
    return pPlayer;
}

static inline void GetMinionOwner_140366330(Unit* pUnit, int* pOwnerId, int* pOwnerType)
{
    if (!pUnit->pMonsterData || !pUnit->pMonsterData->pAiControl->pMinionOwner)
    {
        *pOwnerId = -1;
        return;
    }
    *pOwnerId = pUnit->pMonsterData->pAiControl->nOwnerId;
    *pOwnerType = pUnit->pMonsterData->pAiControl->nOwnerType;
}

// 0x0000000140366330
void sub_0000000140366330(Game* pGame, Unit* pTarget, Unit* pKiller)
{
    D2_ASSERT(pTarget);
    if (!pTarget->quests)
        return;
    if (pGame->nGameType == 3 && !pKiller && pGame->pClients)
        pKiller = GetPlayer_140366330(pGame->pClients);
    Args tArgs;
    tArgs.game = pGame;
    tArgs.event = 8;
    tArgs.target = pTarget;
    Unit* pSource = nullptr;
    if (pKiller && pKiller->type == 0)
        tArgs.source = pKiller;
    else
    {
        tArgs.source = pSource;
        if (pKiller && pKiller->type == 1)
        {
            int nOwnerId;
            int nOwnerType;
            GetMinionOwner_140366330(pKiller, &nOwnerId, &nOwnerType);
            if (nOwnerType == 0)
                tArgs.source = (Unit*)sub_00000001403772D0((D2GameStrc*)pGame, 0, nOwnerId);
        }
    }
    unsigned char bForced = 0;
    if (pTarget->type == 1 && pTarget->pMonsterData && (pTarget->pMonsterData->nTypeFlags & 2))
    {
        switch (sub_0000000140365B00(pGame->version, pTarget->pMonsterData->nBossId))
        {
        case 26:
        case 27:
        case 29:
        case 36:
        case 37:
        case 38:
        case 39:
        case 42:
        case 43:
        case 44:
        case 45:
        case 60:
            bForced = true;
            break;
        }
    }
    switch (pTarget->classId)
    {
    case 242:
    case 243:
    case 391:
    case 544:
        bForced = true;
        break;
    }
    sub_0000000140366220(&tArgs, bForced);
}
