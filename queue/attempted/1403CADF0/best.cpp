#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400DD5D0;
struct D2UnitStrc{unsigned type,classId;int id;unsigned mode;char gap10[0x78];StatList*stats;char gap90[0x22];unsigned short sound;char gapB4[4];D2UnitStrc*soundTarget;char gapC0[0x58];unsigned drop;char gap11C[8];unsigned flags;char gap128[0x95];unsigned char version;};
struct Game;struct Quest;
struct Control{Quest*first;};struct Game{char gap[0x21D8];Control*control;};
struct Quest{int id,pad4;Game*game;unsigned char act,notIntro,active,last,state;char gap15[7];unsigned char status;char gap1D[4];unsigned char initialized;char gap22[2];int guid;char gap28[0x90];int mode,count;char gapC0[0x250];Quest*next;};
struct Op{Game*game;D2UnitStrc*object;D2UnitStrc*player;};
struct Bits{unsigned char*data;};
Bits* Flags(Game*,D2UnitStrc*); // 0x00000001402C4E80
// iblis: differs equivalent source-known game/player prefix and quest-bitbuffer identity.
void ChangeMode(D2UnitStrc*,int); // 0x0000000140238380
// iblis: differs equivalent actual Unit prefix, both realformals retained.
void Refresh(D2UnitStrc*); // 0x0000000140262540
Record_1400DD5D0* StatCost(unsigned char,int); // 0x00000001400DD5D0
int BaseStat(StatList*,int,StatRecord*); // 0x000000014020BB00
struct D2ItemDropStrc;
D2UnitStrc* Drop(Game*,D2UnitStrc*,int,int*,D2ItemDropStrc*,int,int); // 0x00000001402E3B40
// iblis: differs complete known drop-item caller role, returned typed item pointer and qualityint; all seven actual slots retained.
struct QuestGame_14031BB80;
void QUESTS_StateDebug(QuestGame_14031BB80* pGame, const char* szMessage);   // 0x000000014031BB80
// iblis: differs the state logger paired with this address is inlined here; this is the function it calls
void FormatText_140093210(char* szBuffer, const char* szFormat, ...);   // 0x0000000140093210
// iblis: differs a formatter whose arguments vary
struct QuestState_14031BB80
{
    int nQuestId;                           // 0x00
    QuestGame_14031BB80* pGame;             // 0x08
    char unk0x10[0x4];
    unsigned char nState;                   // 0x14
};
// Inlined here: it had its own body in build 95032.
__forceinline void QUESTS_SetState_Inline(Quest* pQuest, int nState)
{
    QuestState_14031BB80* pQuestData = reinterpret_cast<QuestState_14031BB80*>(pQuest);
    char szMessage[128];
    pQuestData->nState = static_cast<unsigned char>(nState);
    FormatText_140093210(szMessage, "changing state to %d\n", nState);
    QUESTS_StateDebug(pQuestData->pGame, szMessage);
}
using Callback=int(*)(Game*,D2UnitStrc*,void*);
void Iterate(Game*,int,D2UnitStrc*,Callback); // 0x000000014032D5F0
// iblis: differs same real gameplay iteration contract with typed prefixes and complete four slots.
int UpdateQuestFlags(Game*,D2UnitStrc*,void*); // 0x00000001403CA140
// Primary ACT1Q3_UnitIterate_UpdateQuestStateFlags role at exact code-address reference in this complete gameplay caller; opaque callback unchanged.
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
__forceinline unsigned Mode(D2UnitStrc*u){if(!u)return 0;return u->mode;}
__forceinline int QuestFlag(Bits*f,int quest,int state){D2_ASSERT(f);int bit=quest*16+state;return(f->data[bit/8]>>(bit&7))&1;}
__forceinline int GetBase(D2UnitStrc*u,int stat,unsigned short layer){if(!u)return 0;auto cost=StatCost(u->version,stat);if(!cost)return 0;if(!u->stats)return 0;return BaseStat(u->stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(cost));}
// non-original: return the actual failed operation result from the complete error-sound boundary.
__forceinline int Sound(D2UnitStrc*u,unsigned short sound,D2UnitStrc*t){D2_ASSERT(u);u->sound=sound;u->soundTarget=t;Refresh(u);u->flags|=0x400;return 0;}
__forceinline int Id(D2UnitStrc*u){if(!u)return -1;return u->id;}
// Full primary a1q3.cpp548; current mode guard/return contract and embedded quest extension follow the same positively source-identified caller.
// QUESTS_UnitIterate false arm (primary QUESTS.cpp1032) only assigns last state and never calls its callback.
// 0x00000001403CADF0
int OBJECTS_OperateFunction21_HoradrimMalus(Op*op,int operate){if(Mode(op->object))return 0;auto quest=GetQuest(op->game,3);if(!quest->notIntro){return Sound(op->player,20,op->player);}auto flags=Flags(op->game,op->player);if(QuestFlag(flags,3,0)==1||QuestFlag(flags,3,1)==1){return Sound(op->player,20,op->player);}if(GetBase(op->player,12,0)<8){return Sound(op->player,20,op->player);}D2_ASSERT(op->object);op->object->drop=0x206D6468;int itemLevel;if(!Drop(op->game,op->object,2,&itemLevel,nullptr,-1,0))return 0;ChangeMode(op->object,2);quest->initialized=1;quest->mode=2;quest->guid=Id(op->object);++quest->count;if(quest->state!=4){QUESTS_SetState_Inline(quest,4);Iterate(quest->game,0,nullptr,UpdateQuestFlags);}if(quest->last!=1){quest->status=0;quest->last=1;}D2_ASSERT(op->object&&op->object->mode!=0);return 1;}


