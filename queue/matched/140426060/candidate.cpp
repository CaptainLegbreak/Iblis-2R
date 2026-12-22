#include "D2Assert.h"
// Complete supported93847unpaired5DA980 +primarya1q4.cpp1292; opaque quest-update sender is only called with existing flags, no packet/network body reconstructed.
struct Client;struct Unit;struct Game;struct Quest;
struct Player{char gap[0xF0];Client*client;};
struct Unit{unsigned type,classId;int id;unsigned mode;Player*data;char gap18[0x9A];unsigned short sound;char gapB4[4];Unit*soundTarget;char gapC0[0x18];void*party;char gapE0[0x44];unsigned flags;};
struct Control{Quest*first;};
struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};
struct Quest{int id,pad4;Game*game;unsigned char act,notIntro,active,last,state;char gap15[0x47];int playerGuid;char gap60[0x10];unsigned char completed;char gap71[3];int objectMode;char gap78[0x298];Quest*next;};
struct Op{Game*game;Unit*object;Unit*player;void*seed;unsigned index;};
struct Bits{unsigned char*data;};
struct RoomEx{char gap[0x50];unsigned flags;};struct Room{char gap[0x18];RoomEx*ex;};
struct D2TxtRecord_000000014029C050{char gap[0x98];unsigned frames[8];char gapB8[0xB0];};
D2TxtRecord_000000014029C050* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
Bits* Flags(Game*,Unit*); // 0x000000014030DF30
// iblis: differs equivalent actual game/player prefixes and quest bitbuffer result.
void ChangeMode(Unit*,int); // 0x000000014027F320
// iblis: differs same actual Unit prefix, complete two-slot contract.
void Refresh(Unit*); // 0x00000001402AA2B0
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs equivalent actual game/unit prefixes, all eight real modern event formals retained.
Room* UNITS_GetRoom(Unit*); // 0x000000014027EBF0
// iblis: differs same actual Unit and Room identities, opaque accessor unchanged.
void SendQuestFlags(Client*,int,unsigned char,int,Bits*); // 0x000000014035E2F0
// iblis: differs equivalent actual Client and quest buffer pointer identity; canonical complete five-slot opaque sender, no body/layout or transport work.
unsigned short PartyId(void*,Unit*); // 0x000000014037E960
// iblis: differs equivalent actual player prefix, complete owner/player two slots retained.
using Callback=int(*)(Game*,Unit*,void*);
void IterateParty(Game*,unsigned short,Callback,void*); // 0x000000014037E200
// iblis: differs equivalent typed game/unit pointers and canonical complete party callback contract.
int PrimaryGoalDone(Game*,Unit*,void*); // 0x0000000140425970
// iblis: differs the same object under the type this unit uses
// Actual primary ACT1Q4_UnitIterate_SetPrimaryGoalDone and exact code-address reference from same complete caller; opaque callback unchanged.
__forceinline unsigned Mode(Unit*u){return u?u->mode:0;}
__forceinline Quest* GetQuest(Game*g,int id){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==id)return q;return nullptr;}
template<int Q,int N>__forceinline bool Flag(Bits*b){D2_ASSERT(b);return(b->data[Q*2+N/8]&(1u<<(N&7)))!=0;}
__forceinline void SetFlag(Bits*b,int quest,int state){D2_ASSERT(b);b->data[quest*2+state/8]|=1u<<(state&7);}
__forceinline void Sound(Unit*u,unsigned short id,Unit*t){D2_ASSERT(u);u->sound=id;u->soundTarget=t;Refresh(u);u->flags|=0x400;}
__forceinline int Id(Unit*u){if(!u)return -1;return u->id;}
__forceinline Client* GetClient(Unit*u){if(u&&u->type==0)return u->data->client;return nullptr;}
__forceinline void UpdateFlags(Game*g,Unit*u){auto flags=Flags(g,u);SendQuestFlags(GetClient(u),0,6,0,flags);}
// 0x0000000140426060
int OBJECTS_OperateFunction10_CainGibbet(Op*op,int operate){if(Mode(op->object))return 0;auto quest=GetQuest(op->game,4);if(!quest->notIntro||quest->completed||quest->state>=6)return 0;auto flags=Flags(op->game,op->player);if(Flag<4,1>(flags)||Flag<4,0>(flags)){Sound(op->player,20,op->player);return 0;}auto record=sub_000000014029C050(op->game->version,op->index);ChangeMode(op->object,1);Event(op->game,op->object,1,(record->frames[1]>>8)+op->game->frame,nullptr,0,0,0);quest->objectMode=3;quest->playerGuid=Id(op->player);Event(op->game,op->object,7,op->game->frame+17,nullptr,0,0,0);if(auto room=UNITS_GetRoom(op->object))room->ex->flags|=0x400000;SetFlag(flags,4,13);SetFlag(flags,4,1);UpdateFlags(op->game,op->player);auto player=op->player;if(player&&player->party&&player->type==0){auto id=PartyId(player->party,player);if(id!=0xFFFF)IterateParty(op->game,id,PrimaryGoalDone,nullptr);}D2_ASSERT(op->object&&op->object->mode!=0);return 1;}
