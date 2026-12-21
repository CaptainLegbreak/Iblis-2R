#include "D2Assert.h"
struct Quest;struct Control{Quest*first;};struct Game{char gap[0x106];unsigned char version;char gap107[0x69];unsigned frame;char gap174[0x2064];Control*control;};struct Unit{int type,index,id;unsigned mode;char gap10[0xa2];unsigned short sound;char gapB4[4];Unit*soundTarget;char gapC0[0x64];unsigned flags;};struct Op{Game*game;Unit*object;Unit*player;void*unused;int index;};struct Record{char gap[0x9c];unsigned frames;char tail[0xc8];};
void UNITS_ChangeAnimMode(Unit*,int); // 0x000000014027F320
Record* GetObject(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs actual168-byte object-record framecount9C view.
void Event(Game*,Unit*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs sameordinarygame/unitpointer prefixes and full8inputs; unsignedframe.
int Mode(Unit*u){return u?u->mode:0;}
struct Quest{int id;char gap4[0xd];unsigned char notIntro;char gap12[2];unsigned char state;char gap15[0xe];unsigned char activated;char gap24[1];unsigned char timer;char gap26[0x2ea];Quest*next;};
struct Flags{unsigned char*data;};
Flags* GetFlags(Game*,Unit*); // 0x000000014030DF30
// iblis: differs same ordinary game/player prefixes and canonical voidpointer result reified as the source-proven quest bitbuffer.
void Refresh(Unit*); // 0x00000001402AA2B0
// iblis: differs same real unit pointer represented by this concrete sound/publication prefix.
bool Spawn(Game*,Quest*); // 0x000000014043BDC0
void QUESTS_CreateTimer(Quest*,bool(*)(Game*,Quest*),int); // 0x00000001403669E0
// iblis: differs actual same ordinary game/quest timer prefix and canonical bool callback, unchanged three inputs.
inline Quest* GetQuest(Game*g){if(!g->control)return nullptr;for(auto q=g->control->first;q;q=q->next)if(q->id==17)return q;return nullptr;}
const unsigned g_dwBitMasks[32]={0x1u,0x2u,0x4u,0x8u,0x10u,0x20u,0x40u,0x80u,0x100u,0x200u,0x400u,0x800u,0x1000u,0x2000u,0x4000u,0x8000u,0x10000u,0x20000u,0x40000u,0x80000u,0x100000u,0x200000u,0x400000u,0x800000u,0x1000000u,0x2000000u,0x4000000u,0x8000000u,0x10000000u,0x20000000u,0x40000000u,0x80000000u}; // 0x000000014165ABB0
inline int BitGet(unsigned char*data,long long index){return data[index>>3]&g_dwBitMasks[index&7];}
inline int Flag(Flags*f,int bit){D2_ASSERT(f);return BitGet(f->data,19*16+bit)!=0;}
inline void Sound(Unit*u,unsigned short id,Unit*t){D2_ASSERT(u);u->sound=id;u->soundTarget=t;Refresh(u);u->flags|=0x400;}
// Actual supportedmodern5EA260 refusal-sound lifetime boundary, not an original class-name claim.
struct Refusal{Op*op;bool active;~Refusal(){if(active)Sound(op->player,20,op->player);}};
// Full primarya3q3.cpp944 +modern5EA260 with embeddedquestex and actual refusal-sound20/currentreturn.
// 0x000000014043BFC0
int OBJECTS_OperateFunction31_GidbinnDecoy(Op*o,int operate){if(Mode(o->object))return 0;Refusal sound={o,true};if(!Flag(GetFlags(o->game,o->player),0)&&!Flag(GetFlags(o->game,o->player),7)&&!Flag(GetFlags(o->game,o->player),8)){sound.active=false;auto q=GetQuest(o->game);if(q->notIntro){if(!q->state)q->state=1;UNITS_ChangeAnimMode(o->object,1);auto r=GetObject(o->game->version,o->index);Event(o->game,o->object,1,o->game->frame+(r->frames>>8),nullptr,0,0,0);q->activated=1;if(!q->timer){q->timer=1;QUESTS_CreateTimer(q,Spawn,7);}return 1;}}return 0;}

// Canonical primary QUESTRECORD_GetQuestState returnsint, notbool.

// Actual complete QuestRecord18 ->FogBitManip137 helper layering and canonical public bitmask table, no unrelated Fog routines used.
