#include "D2Assert.h"
struct Unit{int type;int cls;int id;};
struct Flags{unsigned char* data;};struct Control{char p[0xC];int valid;Flags* flags;};
struct Game{char p[0x104];unsigned char difficulty;char p2[0x20D3];Control* control;};
struct Quest;struct Arg;
typedef int(*Iter)(Game*,Unit*,void*);
struct Quest{int id,pad;Game* game;unsigned char act,notIntro,active,last,state;char p15[7];unsigned char status;char p1D[3];unsigned char reward;char p21[0xB];unsigned char tome;char p2D[3];int player;char p34[0x1B4];int ids[32];unsigned short count;char p26A[0x16];void(*callback)(Quest*,Arg*);char p288[0x80];void(*sequence)(Quest*);};
struct Arg{Game* game;void* pad8;Unit* target;Unit* player;void* pad20;unsigned short npc;char p2A[6];unsigned short message;};
struct Owner_1402C4E80;struct Unit_1402C4E80;
void* sub_00000001402C4E80(Owner_1402C4E80*,Unit_1402C4E80*); // 0x00000001402C4E80
void* GetPlayerData(Unit*); // 0x0000000140236970
Unit* FindQuestItem(void*,unsigned,unsigned char); // 0x00000001402E4180
struct Optional{bool value;bool present;Optional():present(false){}};
void ItemAction(Game*,Unit*,unsigned,const Optional&); // 0x000000014031BC90
void QUESTS_StateDebug(Quest*,int); // 0x000000014031BB80
void IteratePlayers(Quest*,int,int,Iter,bool); // 0x000000014031C510
void Talk(Game*,Unit*,Unit*); // 0x0000000140320230
Unit* SUNIT_IterateUnitsOfType(Game*,int,void*,Iter); // 0x000000014032D5F0
int Status(Game*,Unit*,void*); // 0x00000001403EB8F0
int Update(Game*,Unit*,void*); // 0x00000001403EB970
int Reward(Game*,Unit*,void*); // 0x00000001403EBB60
int Complete(Game*,Unit*,void*); // 0x00000001403EBC80
int Notify(Game*,Unit*,void*); // 0x00000001403EBD60
void OnTome(Quest*,Arg*); // 0x00000001403EBED0
inline int Id(Unit* u){return u?u->id:-1;}
inline void Add(Quest* q,int id){unsigned count=q->count;if(count>=32)return;for(int i=0;i<(int)count;++i)if(q->ids[i]==id)return;q->ids[count]=id;++q->count;}
// Based on permitted local93847/Codex A3Q1 callback, changed retail quest fields and direct source helpers. Minimal physical fields are non-original inferred views.
// 0x00000001403EBF80
void ACT3Q1_Callback11_ScrollMessage(Quest* q,Arg* arg){auto npc=arg->npc;auto message=arg->message;auto flags=(Flags*)sub_00000001402C4E80((Owner_1402C4E80*)arg->game,(Unit_1402C4E80*)arg->player);D2_ASSERT(flags);if((flags->data[0x22]&1)||npc!=254)return;if(message==549){QUESTS_StateDebug(q,2);q->status=0;q->last=1;SUNIT_IterateUnitsOfType(q->game,0,nullptr,Status);SUNIT_IterateUnitsOfType(q->game,0,nullptr,Update);Talk(arg->game,arg->player,arg->target);}else if(message==564){Talk(arg->game,arg->player,arg->target);if(flags->data[0x22]&1)return;auto difficulty=arg->game->difficulty;auto inventory=GetPlayerData(arg->player);auto item=FindQuestItem(inventory,0x20626262,difficulty);int playerId=-1;if(item){ItemAction(arg->game,arg->player,0x20626262,Optional());q->tome=1;int id;if(!arg->player)id=playerId;else id=arg->player->id;q->player=id;q->callback=OnTome;}if(q->reward==1){SUNIT_IterateUnitsOfType(arg->game,0,arg->target,Reward);q->reward=0;SUNIT_IterateUnitsOfType(arg->game,0,arg->target,Complete);SUNIT_IterateUnitsOfType(arg->game,0,arg->target,Notify);}q->status=0;IteratePlayers(q,13,0,Status,false);if(arg->player)playerId=arg->player->id;Add(q,playerId);if(!(flags->data[0x23]&0x20)||!q->notIntro)return;auto control=arg->game->control;D2_ASSERT(control->valid);auto global=control->flags;D2_ASSERT(global);global->data[0x23]|=0x20;if(q->state==5)return;QUESTS_StateDebug(q,5);q->sequence(q);}}
