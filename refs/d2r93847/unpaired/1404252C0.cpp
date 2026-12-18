// From Iblis-Codex's PLAYER_Create (1.14d 0x005348C0, Source/D2Game/PLAYER/Player.cpp). D2R sets the unit id and
// flags through accessors, has no memory pool and no arena unit; PLAYER_CreatePlayerIntros is inlined.
#include "D2Assert.h"

struct D2GameStrc;
struct D2UnitStrc;
struct D2PlayerIntroStrc;

struct D2PlayerDataStrc
{
    unsigned char unk0x00[0xA8];
    D2PlayerIntroStrc* pPlayerIntro[3];              // +0xA8
    unsigned int dwBoughtItemId;                     // +0xC0
};

typedef void (*STATLISTCALLBACK)(D2GameStrc*, D2UnitStrc*, D2UnitStrc*, int, int, int);

void sub_000000014034E390(D2UnitStrc* pUnit, int nUnitGUID);   // 0x000000014034E390
void sub_000000014034E5A0(D2UnitStrc* pUnit, int bSet);   // 0x000000014034E5A0
void sub_000000014034EE20(D2UnitStrc* pUnit, int bSet);   // 0x000000014034EE20
void sub_000000014034DB10(D2UnitStrc* pUnit, int bSet);   // 0x000000014034DB10
void INVENTORY_AllocInventory(D2UnitStrc* pUnit);   // 0x00000001403861C0
void SKILLS_AllocSkillList(D2UnitStrc* pUnit);   // 0x000000014034C210
void SKILLS_InitSkillList(D2UnitStrc* pUnit);   // 0x000000014033E1E0
void STATLIST_AllocStatListEx(D2UnitStrc* pUnit, unsigned char nFlags, STATLISTCALLBACK pfCallback, D2GameStrc* pGame);   // 0x00000001402F65D0
void D2GAME_ITEMMODE_ServerStatlistCallback(D2GameStrc* pGame, D2UnitStrc* pUnit, D2UnitStrc* pItem, int nStat, int nOldValue, int nNewValue);   // 0x000000014046FDD0
void UNITS_AllocPlayerData(D2UnitStrc* pUnit);   // 0x0000000140348CD0
D2PlayerDataStrc* UNITS_GetPlayerData(D2UnitStrc* pUnit);   // 0x000000014034B240
D2PlayerIntroStrc* PLRINTRO_Create(D2GameStrc* pGame);   // 0x0000000140545D30
void SUNIT_InitClientInPlayerData(D2UnitStrc* pUnit, int a2);   // 0x00000001404911A0
void D2GAME_DeleteTimersOnUnit(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x000000014048BE20
void PLAYERPETS_AllocPetList(D2GameStrc* pGame, D2UnitStrc* pUnit);   // 0x00000001404FF540
void SUNIT_SetAlignment(D2UnitStrc* pUnit, unsigned char nAlignment, int a3);   // 0x000000014048E600

static void PLAYER_CreatePlayerIntros(D2GameStrc* pGame, D2UnitStrc* pPlayer)
{
    D2PlayerDataStrc* pPlayerData = UNITS_GetPlayerData(pPlayer);
    if (pPlayerData)
    {
        for (int i = 0; i < 3; ++i)
        {
            pPlayerData->pPlayerIntro[i] = PLRINTRO_Create(pGame);
        }
        pPlayerData->dwBoughtItemId = 0;
    }
}

// 0x00000001404252C0
void PLAYER_Create(D2GameStrc* pGame, D2UnitStrc* pPlayer, int nPlayerGUID)
{
#line 81 "D2Game\\src\\Player\\Player.cpp"
    D2_ASSERT(pPlayer);

    sub_000000014034E390(pPlayer, nPlayerGUID);
    sub_000000014034E5A0(pPlayer, 1);
    sub_000000014034EE20(pPlayer, 1);
    sub_000000014034DB10(pPlayer, 1);

    INVENTORY_AllocInventory(pPlayer);

    SKILLS_AllocSkillList(pPlayer);
    SKILLS_InitSkillList(pPlayer);

    STATLIST_AllocStatListEx(pPlayer, 0, D2GAME_ITEMMODE_ServerStatlistCallback, pGame);
    UNITS_AllocPlayerData(pPlayer);
    PLAYER_CreatePlayerIntros(pGame, pPlayer);

    SUNIT_InitClientInPlayerData(pPlayer, 0);
    D2GAME_DeleteTimersOnUnit(pGame, pPlayer);
    PLAYERPETS_AllocPetList(pGame, pPlayer);
    SUNIT_SetAlignment(pPlayer, 2, 1);
}
