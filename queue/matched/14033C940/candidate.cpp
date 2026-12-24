#include "D2Assert.h"
typedef unsigned char uint8_t;
struct D2GameStrc;
struct D2UnitStrc{int type,classId,id;};
struct PlayerList{int playerIds[32];unsigned short playerCount;};
struct D2BitBufferStrc
{
    uint8_t* pBuffer;                       // 0x00
};
struct D2QuestArgStrc
{
    D2GameStrc* pGame;                      // 0x00
    char unk0x08[0x18 - 0x08];
    D2UnitStrc* pPlayer;                    // 0x18
    char unk0x20[0x28 - 0x20];
    int nOldLevel;                           // 0x28
    char unk0x2C[0x30 - 0x2C];
    int nNewLevel;                            // 0x30
};
struct D2QuestDataStrc
{
    char unk0x00[0x08];
    D2GameStrc* pGame;                      // 0x08
    char unk0x10[0x11 - 0x10];
    bool bNotIntro;                         // 0x11
    bool bActive;                               // 0x12
    uint8_t nState;                         // 0x13
    uint8_t nInitNo;                        // 0x14
    char unk0x15[0x1C - 0x15];
    uint8_t nStatusFlags;                   // 0x1C
    char unk0x1D[0xC8-0x1D];
    int nKilledWussies;
    char unkCC[0x1E8-0xCC];
    PlayerList players;
    char unk26C[0x280-0x26C];
    void* pfCallback;
    char unk288[0x2F0-0x288];
    int nQuest;                             // 0x2F0
};
typedef int(*SUNIT_IterateCallback)(D2GameStrc* pGame, D2UnitStrc* pUnit, void* pData);
D2BitBufferStrc* sub_00000001402C4E80(D2GameStrc* pGame, D2UnitStrc* pPlayer);   // 0x00000001402C4E80
// iblis: differs the entry it returns is the player's quest flag buffer, read here through its buffer pointer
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
// iblis: differs takes the quest tree's D2QuestDataStrc, the record its definition calls Quest
// Actual full matched quest GUID-removal body; private noinline exposes genuine preserved registers.
static __declspec(noinline) void sub_000000014031FB10(D2QuestDataStrc*,D2QuestArgStrc*);
// 0x000000014031FB10
static void sub_000000014031FB10(D2QuestDataStrc* quest, D2QuestArgStrc* event)
{
    if (quest->players.playerCount <= 0) return;
    int id = !event->pPlayer ? -1 : event->pPlayer->id;
    PlayerList* list = &quest->players;
    int count = list->playerCount;
    unsigned int i = 0;
    if (!count) return;
    int* player = list->playerIds;
    for (; (int)i < count; ++i, ++player) {
        if (*player == id)
            goto found;
    }
    return;
found:
    if (i != list->playerCount - 1)
        list->playerIds[(int)i] = list->playerIds[list->playerCount - 1];
    --list->playerCount;
}

void SUNIT_IterateUnitsOfType(D2GameStrc* pGame, int nUnitType, D2UnitStrc* pUnit, SUNIT_IterateCallback pfCallback);   // 0x000000014032D5F0
// iblis: differs declared on the quest tree's game and unit types, with the three-argument unit callback it calls
__forceinline int BITMANIP_GetBitState(unsigned char* p, long long bit)
{
    static const int gnMasks[8] = { 1, 2, 4, 8, 16, 32, 64, 128 };
    return p[bit >> 3] & gnMasks[(int)bit & 7];
}
inline int QUESTRECORD_GetQuestState(D2BitBufferStrc* pQuestFlags, int nQuest, int nState)
{
    unsigned char* pBits = pQuestFlags->pBuffer;
    int nBase = 16 * nQuest;
    return BITMANIP_GetBitState(pBits, (long long)nBase + nState) != 0;
}


int sub_000000014033BD60(D2GameStrc*,D2UnitStrc*); // 0x14033BD60
int sub_000000014033BE50(D2GameStrc*, D2UnitStrc*); // 0x14033BE50
inline void UnitIterate(D2QuestDataStrc*q,unsigned char state){q->nStatusFlags=0;q->nState=state;SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,reinterpret_cast<SUNIT_IterateCallback>(sub_000000014033BD60));}
// Complete primary Codex a5q2.cpp ACT5Q2_Callback03_ChangedLevel, D2R embedded extension fields.
// 0x14033C940
void sub_000000014033C940(D2QuestDataStrc*q,D2QuestArgStrc*e){
 const int old=e->nOldLevel;
 const int level=e->nNewLevel;if(level==111||level==112){
 if(q->bNotIntro && q->nKilledWussies<5){
 bool started=false;
 if(q->nInitNo==1||q->nInitNo==2){QUESTS_StateDebug_Inline(q,3);started=true;}
 if(!q->nState){UnitIterate(q,1);q->pfCallback=nullptr;}
 else if(!started)return;
 SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_000000014033BE50));return;
 }}
 if(old==109){
 sub_000000014031FB10(q,e);
 if(q->nInitNo!=2)return;
 auto f=sub_00000001402C4E80(e->pGame,e->pPlayer);
 const int quest=q->nQuest;
 D2_ASSERT(f);
 if(QUESTRECORD_GetQuestState(f,quest,0)==1||QUESTRECORD_GetQuestState(f,quest,1)==1)return;
 QUESTS_StateDebug_Inline(q,3);
 SUNIT_IterateUnitsOfType(q->pGame,0,nullptr,reinterpret_cast<int(*)(D2GameStrc*, D2UnitStrc*, void*)>(sub_000000014033BE50));
 if(q->nState || !q->bNotIntro || q->nKilledWussies>=5)return;
 UnitIterate(q,1);q->pfCallback=nullptr;
 }
}
