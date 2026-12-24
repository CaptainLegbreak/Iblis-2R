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
struct Quest_1403E7D20;
struct QuestData_1403E7D20;
struct Event_1403E7D20;
struct Owner_1402C4E80;
struct Unit_1402C4E80;
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;                              // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned char nState;                   // 0x14
};
// inlined here (its source is refs/d2r95032/140367AF0.cpp; the length and the level are gone in this build)
__forceinline void QUESTS_StateDebug_Inline(D2QuestDataStrc* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
D2UnitStrc* SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nType, void* pArg, QUESTUNITITERATE pfIterate);   // 0x000000014032D5F0
int sub_00000001403E6AC0(Game* pGame, Unit* pUnit);   // 0x00000001403E6AC0
void sub_0000000140320230(D2GameStrc* pGame, D2UnitStrc* pPlayer, D2UnitStrc* pTarget);   // 0x0000000140320230
void* sub_00000001402C4E80(Owner_1402C4E80*, Unit_1402C4E80*); // 0x00000001402C4E80
void sub_00000001403E6B70(Quest_1403E7D20*, QuestData_1403E7D20*, Event_1403E7D20*); // 0x00000001403E6B70
// iblis: differs the same parameters, under the types this unit uses
inline D2BitBufferStrc* QUESTS_GetQuestFlags(D2GameStrc* g,D2UnitStrc* p){return static_cast<D2BitBufferStrc*>(sub_00000001402C4E80(reinterpret_cast<Owner_1402C4E80*>(g), reinterpret_cast<Unit_1402C4E80*>(p)));}
// Non-original compile-time quest/state view of the same ordinary bit helpers.
template<int Q,int N> inline void ClearState(D2BitBufferStrc* b){D2_ASSERT(b);b->pBuffer[(N+16*Q)>>3]&=(unsigned char)~(1u<<(N&7));}
template<int Q,int N> inline void SetState(D2BitBufferStrc* b){D2_ASSERT(b);b->pBuffer[(N+16*Q)>>3]|=(unsigned char)(1u<<(N&7));}

// 0x00000001403E6D40
void ACT4Q2_Callback11_ScrollMessage(D2QuestDataStrc* pQuestData, D2QuestArgStrc* pQuestArg)
{
    D2Act4Quest2Strc* pQuestDataEx = &pQuestData->tQuestDataEx;
    const unsigned short nMessageIndex = pQuestArg->nMessageIndex;
    if (pQuestArg->nNPCNo == 367)
    {
        if (nMessageIndex == 681)
        {
            pQuestDataEx->bTalkedToTyrael = 1;
            QUESTS_StateDebug_Inline((D2QuestDataStrc*)(reinterpret_cast<Quest*>(pQuestData)), 2);
            SUNIT_IterateUnitsOfType(pQuestData->pGame, 0, 0, reinterpret_cast<QUESTUNITITERATE>(sub_00000001403E6AC0));
            sub_0000000140320230(pQuestArg->pGame, pQuestArg->pPlayer, pQuestArg->pTarget);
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
                sub_00000001403E6B70(reinterpret_cast<Quest_1403E7D20*>(pQuestData), reinterpret_cast<QuestData_1403E7D20*>(pQuestDataEx), reinterpret_cast<Event_1403E7D20*>(pQuestArg));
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
