#include "D2Assert.h"
// Tyrael's and Hadriel's scroll messages for The Hellforge/Terror's End (Act 4). From Iblis-Codex's
// ACT4Q2_Callback11_ScrollMessage (a4q2.cpp); D2R keeps the quest's extra data inside the quest data (+0x20).
struct D2UnitStrc;
struct D2BitBufferStrc {unsigned char* pBuffer;};

struct D2GameStrc
{
    char _unk0x00[0x104];
    unsigned char nDifficulty;                       // +0x104
    char _unk0x105[0x1];
    unsigned char nItemsTxtVersion;                          // +0x106
};

struct D2Act4Quest2Strc
{
    unsigned char bTalkedToTyrael;                   // +0x00
    char _unk0x01[0x54];
    unsigned char bPortalToAct5Spawned;              // +0x55
};

struct D2QuestDataStrc
{
    int nQuestNo;                                    // +0x00
    int pad0x04;
    D2GameStrc* pGame;                               // +0x08
    char pad0x10[0x10];
    D2Act4Quest2Strc tQuestDataEx;                   // +0x20
};

struct D2QuestArgStrc
{
    D2GameStrc* pGame;                               // +0x00
    char pad0x08[0x8];
    D2UnitStrc* pTarget;                             // +0x10
    D2UnitStrc* pPlayer;                             // +0x18
    char pad0x20[0x8];
    unsigned short nNPCNo;                           // +0x28
    char pad0x2A[0x6];
    unsigned short nMessageIndex;                    // +0x30
};

struct D2PlayerDataStrc
{
    char _unk0x00[0x40];
    D2BitBufferStrc* pQuestData[3];                  // +0x40
};

typedef int(*QUESTUNITITERATE)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);

struct Quest;
struct Game;
struct Unit;
struct Quest_140433B30;
struct QuestData_140433B30;
struct Event_140433B30;
struct Owner_14030DF30;
struct Unit_14030DF30;
void QUESTS_StateDebug(D2QuestDataStrc* quest, int state);   // 0x0000000140367AF0
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x0000000140378CE0
int sub_0000000140432A00(Game* pGame, Unit* pUnit);   // 0x0000000140432A00
void sub_000000014036B620(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x000000014036B620
void* sub_000000014030DF30(Owner_14030DF30*, Unit_14030DF30*); // 0x000000014030DF30
void sub_0000000140432AB0(Quest_140433B30*, QuestData_140433B30*, Event_140433B30*); // 0x0000000140432AB0
inline D2BitBufferStrc* QUESTS_GetQuestFlags(D2GameStrc* g,D2UnitStrc* p){return static_cast<D2BitBufferStrc*>(sub_000000014030DF30(reinterpret_cast<Owner_14030DF30*>(g), reinterpret_cast<Unit_14030DF30*>(p)));}
// Non-original compile-time quest/state view of the same ordinary bit helpers.
template<int Q,int N> inline void ClearState(D2BitBufferStrc* b){D2_ASSERT(b);b->pBuffer[(N+16*Q)>>3]&=(unsigned char)~(1u<<(N&7));}
template<int Q,int N> inline void SetState(D2BitBufferStrc* b){D2_ASSERT(b);b->pBuffer[(N+16*Q)>>3]|=(unsigned char)(1u<<(N&7));}

// 0x0000000140432C80
void ACT4Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo == 367)
    {
        if (nMessageIndex == 681)
        {
            pQuestDataEx->bTalkedToTyrael = 1;
            QUESTS_StateDebug((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, 0, reinterpret_cast<QUESTUNITITERATE>(sub_0000000140432A00));
            sub_000000014036B620(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
        }
        else if (nMessageIndex == 684)
        {
            ClearState<26,7>(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer));
        }
        else if (nMessageIndex == 20000)
        {
            if (pQuestData->pGame->nItemsTxtVersion == 1)
            {
                return;
            }
            SetState<26,9>(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer));
            if (!pQuestDataEx->bPortalToAct5Spawned)
            {
                sub_0000000140432AB0(reinterpret_cast<Quest_140433B30*>(pQuestData), reinterpret_cast<QuestData_140433B30*>(pQuestDataEx), reinterpret_cast<Event_140433B30*>(pQuestArg));
            }
        }
    }
    else if (pQuestArg->nNPCNo == 246)
    {
        if (nMessageIndex == 685)
        {
            ClearState<26,6>(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer));
        }
        else if (nMessageIndex == 20001)
        {
            SetState<26,8>(QUESTS_GetQuestFlags(pQuestData->pGame, pQuestArg->pPlayer));
        }
    }
}
