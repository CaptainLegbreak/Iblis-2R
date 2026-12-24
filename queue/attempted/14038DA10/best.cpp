#include "D2Assert.h"
// Full A5Q5 ScrollMessage604..639 and ActivateAncientStatues314..341, Codex source.
// Modern Quest incorporates the formerly separate extension; offsets from complete current flow.
struct Game{char gap0[0x170];unsigned frame;};struct Unit;
struct RoomEx{char gap0[0x50];unsigned flags;};struct Room{char gap0[0x18];RoomEx*roomEx;};
struct DynamicPath{char gap0[0x20];Room*room;};
struct Unit{int type,classId,id,mode;char gap10[0x28];void*path;char gap40[0x118];Unit*next;};
struct Quest{int id;char gap4[4];Game*game;char gap10;unsigned char notIntro;char gap12;unsigned char lastState,state;char gap15[7];unsigned flags;char gap20;unsigned char activated;char gap22[0xA];int activePortals;unsigned char active,activatable;char gap32[2];int statueGuid[3];char gap40[0x10];int statueMode[3];char gap5c[4];int spawned,alive;char gap68[0x288];int filter;};
struct QuestArg{char gap0[0x18];Unit*player;char gap20[8];short npc;char gap2A[6];unsigned short message;};
struct BitBuffer{unsigned char*buffer;};
BitBuffer*GetQuestFlags(Game*,Unit*); // 0x14030DF30
// iblis: differs source-known QuestFlags getter; same two physical pointers/opaque return projection.
int UNITS_ChangeAnimMode(Unit*,int); // 0x14027F320
// iblis: differs complete primary Units.cpp2817 proves INT return, ignored by this caller; all two inputs retained.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x140336310
void QUESTS_StateDebug(Quest*,int); // 0x140367AF0
// iblis: differs Quest alias same actual header/game/state fields.
Unit**sub_0000000140377260(int,Game*,unsigned); // 0x140377260
// iblis: differs equivalent Unit/Game views, all canonical hash-bucket inputs retained; opaque.
using UnitCallback=int(*)(Game*,Unit*,void*);
Unit*SUNIT_IterateUnitsOfType(Game*,int,void*,UnitCallback); // 0x140378CE0
// iblis: differs equivalent Game/Unit callback aliases; full four-input API retained.
int ACT5Q5_UnitIterate_StatusCyclerEx(Game*,Unit*,void*); // 0x14038D2D0
int ACT5Q5_UnitIterate_UpdateQuestStateFlags(Game*,Unit*,void*); // 0x14038D8F0
// Source-known callbacks bound by complete primary and current LEAs; no callback body work.
extern const unsigned gdwBitMasks[32]; // 0x14165ABB0
__forceinline Unit*FindServerUnit(Game*g,int type,int guid){D2_ASSERT(g);auto bucket=sub_0000000140377260(type,g,guid);if(!bucket)return nullptr;auto u=*bucket;while(u&&u->id!=guid)u=u->next;return u;}
__forceinline Room*GetRoom(Unit*u){D2_ASSERT(u);switch(u->type){case 2:case 4:case 5:return *static_cast<Room**>(u->path);default:{auto p=static_cast<DynamicPath*>(u->path);return p?p->room:nullptr;}}}
__forceinline void TogglePortal(Room*r){if(r)r->roomEx->flags|=0x400000;}
__forceinline void SetQuestState(BitBuffer*b,int quest,int state){D2_ASSERT(b);int bit=static_cast<int>(static_cast<unsigned>(quest)*16u);long long index=static_cast<long long>(bit)+state;b->buffer[index>>3]|=static_cast<unsigned char>(gdwBitMasks[index&7]);}
__forceinline void IterateStatus(Quest*q,int state){q->flags&=0xFFFFFF00;q->lastState=static_cast<unsigned char>(state);SUNIT_IterateUnitsOfType(q->game,0,nullptr,ACT5Q5_UnitIterate_StatusCyclerEx);}
__forceinline int Activate(Quest*q){Unit*units[3];for(int i=0;i<3;++i){units[i]=FindServerUnit(q->game,2,q->statueGuid[i]);if(!units[i])return 0;TogglePortal(GetRoom(units[i]));}for(int i=0;i<3;++i){UNITS_ChangeAnimMode(units[i],3);Event(q->game,units[i],7,q->game->frame+20,nullptr,0,0,0);q->statueMode[i]=3;}q->spawned=0;q->alive=0;return 1;}
// 0x14038DA10
void ACT5Q5_Callback11_ScrollMessage(Quest*q,QuestArg*a){short message=static_cast<short>(a->message);unsigned short npc=a->npc;
 if(message==20153){if(npc==515){if(!q->notIntro||q->state!=1)return;QUESTS_StateDebug(q,2);if(q->lastState!=1)IterateStatus(q,1);SUNIT_IterateUnitsOfType(q->game,0,nullptr,ACT5Q5_UnitIterate_UpdateQuestStateFlags);q->activated=1;return;}}
 else if(message==20002){if(q->notIntro&&q->state<4&&q->lastState!=3)IterateStatus(q,3);if(q->activePortals>0)return;for(int i=0;i<3;++i)if(q->statueMode[i])return;if(Activate(q)){q->active=1;q->activatable=1;}return;}
 else if(message==20169){SetQuestState(GetQuestFlags(q->game,a?a->player:nullptr),39,4);return;}
 switch(npc){case 511:if(message==20167)SetQuestState(GetQuestFlags(q->game,a->player),q->filter,5);break;case 520:if(message==20165)SetQuestState(GetQuestFlags(q->game,a->player),q->filter,6);break;case 512:if(message==20166)SetQuestState(GetQuestFlags(q->game,a->player),q->filter,7);break;case 513:if(message==20168)SetQuestState(GetQuestFlags(q->game,a->player),q->filter,8);break;case 515:if(message==20164)SetQuestState(GetQuestFlags(q->game,a->player),q->filter,9);break;}
}

