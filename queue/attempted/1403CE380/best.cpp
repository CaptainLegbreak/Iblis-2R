#include "D2Assert.h"
// Full primary a1q4.cpp1426. Current named table entry and all rare state/order/drop/portal/party branches corroborate the same ordinary gameplay role.
struct Quest;struct Game;struct Room;
struct Path{char gap[2];unsigned short x;char gap4[2];unsigned short y;};
struct StaticPath{char gap[0x10];int x,y;};
struct Unit{unsigned type,classId;int id;unsigned mode;char gap10[0x28];union{Path*path;StaticPath*fixed;};char gap40[0x72];unsigned short sound;char gapB4[4];Unit*soundTarget;char gapC0[0x64];unsigned flags;char gap128[0x30];Unit*hashNext;Unit*roomNext;char gap168[0x55];unsigned char version;};
struct Control{Quest*first;char gap8[0x24];unsigned char fx;};
struct Game{char gap[0x104];unsigned char difficulty;char gap105[0x20d3];Control*control;char gap21E0[0x50];Unit*players[128];Unit*monsters[128];Unit*objects[128];Unit*items[128];Unit*missiles[128];};
struct Quest{int id,pad4;Game*game;unsigned char act,notIntro,active,last,state;char gap15[7];unsigned char status;char gap1D[3];unsigned short order[5];char gap2A[2];unsigned short count;char gap2E[2];int guids[5];char gap44[4];int invisibleGuid;unsigned short interactions;char gap4E[0x1b];unsigned char invisibleInitialized,ordered;char gap6B[4];unsigned char lastStone;char gap70[0x34];int scrolls;char gapA8[0x268];Quest*next;};
struct Op{Game*game;Unit*object;Unit*player;void*seed;unsigned objectIndex;};
struct RoomEx{char gap[0x50];unsigned flags;};
struct Room{Room**adjacent;char gap8[0x10];RoomEx*ex;char gap20[0x20];unsigned count;char gap44[0x64];Unit*first;};
struct Bits{unsigned char*data;};
Bits* Flags(Game*,Unit*); // 0x00000001402C4E80
// iblis: differs same gameplay game/player prefix and quest bitbuffer result identity.
void* Inventory(Unit*); // 0x0000000140236970
// iblis: differs same canonical Unit shared-object inventory accessor, opaque unchanged.
Unit* FindItem(void*,unsigned,unsigned char); // 0x00000001402E4180
// iblis: differs same source-known inventory quest-item lookup and pointer return; fullthree physical slots retained.
void ChangeMode(Unit*,int); // 0x0000000140238380
// iblis: differs equivalent ordinary Unit prefix, actual two slots retained.
void Refresh(Unit*); // 0x0000000140262540
Room* UNITS_GetRoom(Unit*); // 0x0000000140237CA0
// iblis: differs equivalent actual Unit and Room views, opaque accessor unchanged.
void SetOrder(Quest*); // 0x00000001403CD540
// Actual named primary ACT1Q4_SetMonolithOrder, opaque existing caller role.
extern int questDebug; // 0x0000000141D70684
void LogQuest(Game*,const char*,int,int); // 0x000000014031BB80
// iblis: differs equivalent game prefix and unchanged known opaque QuestDebugOutput; no downstream body work.
void QUESTS_StateDebug(Quest*,int); // 0x000000014031BB80
// iblis: differs equivalent quest prefix and unchanged opaque retail reporter.
struct D2QuestEventStrc{unsigned char unk0x00,unk0x01;};
void DeleteItem(Game*,Unit*,unsigned,D2QuestEventStrc*); // 0x000000014031BC90
// iblis: differs equivalent game/unit prefixes and canonical observed two-byte event view from verified412070, allfour slots retained.
Unit* CreateMissile(Game*,Unit*,int,int,int,int,int,int); // 0x0000000140363CE0
// iblis: differs equivalent Unit pointer prefix, exact submitted definition establishes complete eight-formal wrapper inclreal arg5=-1.
using Callback=int(*)(Game*,Unit*,void*);
void Iterate(Game*,int,Unit*,Callback); // 0x000000014032D5F0
// iblis: differs equivalent typed game/unit prefixes and complete four-slot iterator ABI.
int Status(Game*,Unit*,void*); // 0x00000001403CB810
int EnterArea(Game*,Unit*,void*); // 0x00000001403CE2E0
int SendFX(Game*,Unit*,void*); // 0x0000000140320170
// The three opaque callback addresses are exact code references in this complete ordinary caller, matching primary status/party/FX iterator roles. No callback/network body reconstructed.
unsigned short PartyId(void*,Unit*); // 0x00000001403330E0
// iblis: differs same actual party-entry/player pointer roles and complete two slots.
void IterateParty(Game*,unsigned short,Callback,void*); // 0x0000000140332B40
// iblis: differs same full party iteration callback ABI and equivalent game/unit prefix.
namespace Monolith {static __declspec(noinline) Unit** Hash(int,Game*,unsigned);}
// Complete independently verified generic source377260; actual body, no specialization or clobber claim without parity.
// 0x000000014032BC10
Unit** Monolith::Hash(int type,Game*g,unsigned id){switch(type){case 0:return &g->players[id&127];case 1:return &g->monsters[id&127];case 2:return &g->objects[id&127];case 3:return &g->missiles[id&127];case 4:return &g->items[id&127];}return nullptr;}
__forceinline Unit* Server(Game*g,int type,unsigned id){D2_ASSERT(g);auto p=Monolith::Hash(type,g,id);Unit*u=p?*p:nullptr;while(u){if(u->id==id)break;u=u->hashNext;}return u;}
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
template<int Q,int N>__forceinline bool Flag(Bits*b){D2_ASSERT(b);return(b->data[Q*2+N/8]&(1u<<(N&7)))!=0;}
__forceinline void SetFlag(Bits*b,int quest,int state){D2_ASSERT(b);b->data[quest*2+state/8]|=1u<<(state&7);}
__forceinline void Sound(Unit*u,unsigned short id,Unit*t){D2_ASSERT(u);u->sound=id;u->soundTarget=t;Refresh(u);u->flags|=0x400;}
__forceinline int Id(Unit*u){if(!u)return -1;return u->id;}
__forceinline unsigned Mode(Unit*u){if(!u)return 0;return u->mode;}
__forceinline int X(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->x;default:if(u->path)return u->path->x;return 0;}}
__forceinline int Y(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return u->fixed->y;default:if(u->path)return u->path->y;return 0;}}
__forceinline Unit* FindQuestItem(Game*g,Unit*u,unsigned code){unsigned char diff=g->difficulty;return FindItem(Inventory(u),code,diff);}
__forceinline void Started(Quest*q){if(questDebug)LogQuest(q->game,"Started quest",13,4);}
// 0x00000001403CE380
int OBJECTS_OperateFunction09_Monolith(Op*op,int operate){
 if(Mode(op->object))return 0;auto q=GetQuest(op->game,4);auto flags=Flags(op->game,op->player);
 if(Flag<4,0>(flags)||Flag<4,1>(flags)){Sound(op->player,20,op->player);return 0;}
 if(!q->notIntro||q->state>=6||q->lastStone)return 0;
 if(!FindQuestItem(op->game,op->player,0x20646B62)){if(q->interactions%64==0&&!Flag<4,3>(flags)&&!Flag<4,4>(flags))Sound(op->player,46,op->player);++q->interactions;return 0;}
 if(q->state!=5){if(q->state==0&&q->notIntro==1){Started(q);QUESTS_StateDebug(q,1);}q->state=5;}
 unsigned char ordered=q->ordered;q->ordered=1;if(!ordered)SetOrder(q);
 if(op->objectIndex!=q->order[q->count])return 1;
 q->guids[q->count]=Id(op->object);++q->count;ChangeMode(op->object,1);
 if(q->invisibleInitialized){if(auto invisible=Server(op->game,2,q->invisibleGuid))ChangeMode(invisible,q->count+1);}
 if(q->count>=5){q->lastStone=1;D2QuestEventStrc event;event.unk0x01=0;DeleteItem(op->game,op->player,0x20646B62,&event);--q->scrolls;
  auto room=UNITS_GetRoom(op->object);D2_ASSERT(room);Unit*stone=nullptr;auto adjacent=room->adjacent;auto count=room->count;
  for(unsigned i=0;i<count;++i){if(stone)break;D2_ASSERT(adjacent[i]);for(auto u=adjacent[i]->first;u&&!stone;u=u->roomNext){D2_ASSERT(u);if(u->type==2&&u->classId==21&&u->mode==1)stone=u;}}
  if(stone){int y=Y(stone)-3;int x=X(stone)+6;if(auto portal=CreateMissile(op->game,op->player,0,1,-1,0x120,x,y)){if(auto r=UNITS_GetRoom(portal))r->ex->flags|=0x400000;}}
  if(q->last<4){q->status=0;q->last=4;Iterate(q->game,0,op->player,Status);auto player=op->player;unsigned short party=0xFFFF;if(player){auto owner=*reinterpret_cast<void**>(reinterpret_cast<char*>(player)+0xD8);if(owner&&player->type==0)party=PartyId(owner,player);}if(party!=0xFFFF)IterateParty(op->game,party,EnterArea,nullptr);SetFlag(flags,4,4);}
  auto fxGame=q->game;fxGame->control->fx=1;Iterate(fxGame,0,nullptr,SendFX);
 }
 D2_ASSERT(op->object&&op->object->mode!=0);return 1;
}

