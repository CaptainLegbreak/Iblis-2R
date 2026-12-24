
## 2r-lanes0406-esk (esk), 2026-12-24 05:27:15Z

# CompellingOrb: complete source negative

Complete primary a3q5.cpp801..864 and full ordinary quest/item/sound/mode/flags/FX wrapper roles audited. Fresh target, no priorhistory/tries. Normalclaim terminal0 then separate ownJSON verified before candidate writes/compile.

Current API/source version deltas labelled explicitly: inventory questcode search3 then exact equipped identity/difficulty gate; quest18/0 blocks repeats; removes allfiveKhalim items; returns1 on accepted interaction; final actual object-mode assert. Embedded quest fields are partialcurrent view, not a fabricated originalclass. Source-known GetQuestData/flags/modectx/API wrappers retained, no sourceinvariant added to bypass a guard. All known ordinary APIs remain opaque, including ModeChange, DeleteItem, notifications/FX callback and party callback. No network/protected/loader implementation included.

NEW independently supplied contract: DeleteItem366FF0 FOURTH input is const D2OptionalBoolStrc&, two boolbytes; default constructor writes only bHasValue=false. Actual declarations/types/constructors independently present in verified435760 and43DF20; never adopt old opaqueD2QuestEvent buffer guesses. Allfive literal itemcodes retained. ModeChange48 source D2GameTypes86 +verified3E5120: unit8,target10,x18,y1C; native zeroQWORD atmode+18 clearsXY, nottarget. All8event slots, twoPartyId slots,4PartyIteration slots retained.4942C0 alreadyMATCHED522, no rework/childbodyinspection. FXIterate callback addressonly, no inline packet code.

ONE complete source body1389raw/1340normalized/native1554 broad phase. Seven removedsetup entries are canonical stockFOG assertion message LEAs only. No EQUAL, equivalence, or caller-clobber/parityclaim; no raw/stack/flags/assert steering or extra RA family. Full source/notes archived before normal release. A future exact helper-visibility mechanism must have independent parity proof, not presumedvolatile/clobbers.

Full preferred source follows.

```cpp
#include "D2Assert.h"
struct Game;struct Quest;struct Inventory;struct ItemData;struct StatList;
struct Unit{int type,classId,id,mode;ItemData*data;char p18[0x70];StatList*stats;char p90[0x22];short sound;char pB4[4];Unit*soundTarget;char pC0[0x18];void*partyContext;char pE0[0x44];unsigned flags;char p128[0x30];Unit*next;char p160[0x5D];unsigned char version;};
struct QuestControl{Quest*head;char p8[0x24];unsigned char event;};
struct Game{char p0[0x104];unsigned char difficulty,p105,version;char p107[0x69];unsigned frame;char p174[0x2064];QuestControl*quests;};
struct Quest{int id;char p4[4];Game*game;char p10[0x1C];unsigned char smashed;char p2D[0x1F];int orbGuid;char p50[8];int hits;char p5C[0x2AC];int(*sequence)(Quest*);Quest*next;};
struct Operation{Game*game;Unit*object;Unit*player;};
struct BitBuffer{unsigned char*data;};
struct ItemRow{char p0[0x13A];unsigned char quest,difficulty;};
struct ObjectRow{char p0[0x9C];unsigned frameCount1;};
struct StatRecord;
Inventory*sub_0000000140236970(Unit*); // 0x0000000140236970
Unit*sub_00000001402E4180(Inventory*,unsigned,unsigned char); // 0x00000001402E4180
// iblis: differs equivalent source-known inventory quest-item search, complete three-slot API.
Unit*sub_000000014023FBB0(Inventory*); // 0x000000014023FBB0
ItemRow*ItemRowFor(unsigned char,int); // 0x0000000140214DE0
// iblis: differs equivalent actual ItemsTxt partial projection of current quest/difficulty fields.
StatRecord*StatRow(unsigned char,int); // 0x00000001400DD5D0
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
// iblis: differs equivalent actual StatList/StatCost aliases, canonical API unchanged.
void Refresh(Unit*); // 0x0000000140262540
BitBuffer*sub_00000001402C4E80(Game*,Unit*); // 0x00000001402C4E80
// iblis: differs equivalent current quest-bit-buffer view from verified435760/43DF20.
struct D2OptionalBoolStrc{bool bValue,bHasValue;D2OptionalBoolStrc():bHasValue(false){}};
void DeleteItem(Game*,Unit*,unsigned,const D2OptionalBoolStrc&); // 0x000000014031BC90
// iblis: differs verified435760/43DF20 actual optional<bool> two-byte reference contract; constructor initializes only hasValue, not an invented event buffer.
Unit**Bucket(int,Game*,unsigned); // 0x000000014032BC10
// iblis: differs equivalent current Game/Unit types, all three source slots retained; helper opaque.
struct ModeChange{int mode,value;Unit*unit,*target;int x,y;unsigned char direction,event;unsigned short pad22;int velocity;unsigned char distance,done;unsigned short pad2A;};
static_assert(sizeof(ModeChange)==48,"actual natural ModeChange48");
void sub_000000014038CB80(Unit*,int,ModeChange*); // 0x000000014038CB80
// iblis: differs equivalent full natural48 ModeChange from primaryD2GameTypes86 +verified3E5120; x/y18/1C, target10.
int sub_000000014038C4A0(Game*,ModeChange*,int); // 0x000000014038C4A0
// iblis: differs equivalent actual Game/ModeChange, full known ordinary mode-change API remains opaque.
void sub_0000000140448FE0(Game*,Unit*); // 0x0000000140448FE0
void sub_0000000140238380(Unit*,int); // 0x0000000140238380
ObjectRow*ObjectRowFor(unsigned char,int); // 0x0000000140254330
// iblis: differs equivalent ObjectsTxt partial frame-count projection.
void sub_00000001402EC000(Game*,Unit*,int,int,void*,int,int,int); // 0x00000001402EC000
// iblis: differs equivalent actual Game/Unit views, all eight known Event source slots retained.
int QUESTS_FXIterate(Game*,Unit*,void*); // 0x0000000140320170
// Source-identified callback ADDRESS ONLY from full QUESTS_TriggerFX, no notification/network body included.
void SUNIT_IterateUnitsOfType(Game*,int,Unit*,int(*)(Game*,Unit*,void*)); // 0x000000014032D5F0
unsigned short sub_00000001403330E0(void*,Unit*); // 0x00000001403330E0
void ACT3Q5_UnitIterate_DeleteKhalimItems(Game*,Unit*,void*); // 0x00000001403F30A0
void sub_0000000140332B40(Game*,unsigned short,void(*)(Game*,Unit*,void*),void*); // 0x0000000140332B40
// iblis: differs equivalent Game/Unit aliases and source-known party iteration callback signature.
inline int UnitStat(Unit*u,int id){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto row=StatRow(u->version,id);if(!row)return 0;return Total(list,id<<16,row);}
inline void ErrorSound(Unit*u){D2_ASSERT(u);u->sound=20;u->soundTarget=u;Refresh(u);u->flags|=0x400;}
inline BitBuffer*Flags(Game*g,Unit*u){auto f=sub_00000001402C4E80(g,u);D2_ASSERT(f);return f;}
inline bool Test(BitBuffer*f,int q,int bit){return (f->data[(q*16+bit)>>3]&(1u<<((q*16+bit)&7)))!=0;}
inline void Set(BitBuffer*f,int q,int bit){f->data[(q*16+bit)>>3]|=1u<<((q*16+bit)&7);}
inline Quest*FindQuest(Game*g,int id){Quest*q=g->quests?g->quests->head:nullptr;while(q){if(q->id==id)return q;q=q->next;}return nullptr;}
inline void RemoveKhalimItems(Game*g,Unit*u){DeleteItem(g,u,0x20796571,D2OptionalBoolStrc());DeleteItem(g,u,0x20726871,D2OptionalBoolStrc());DeleteItem(g,u,0x20726271,D2OptionalBoolStrc());DeleteItem(g,u,0x20316671,D2OptionalBoolStrc());DeleteItem(g,u,0x20326671,D2OptionalBoolStrc());}
inline Unit*FindMonster(Game*g,int id){D2_ASSERT(g);auto bucket=Bucket(1,g,id);if(bucket){for(Unit*u=*bucket;u;u=u->next)if(u->id==id)return u;}return nullptr;}
// Full a3q5.cpp801..864 CompellingOrb +complete known quest flags/item cleanup/sound/FX/mode wrappers.
// Current local version deltas: find the quest flail then require equipped identity and difficulty;
// reject already-completed18/0, remove all five Khalim components, success returns1, actual post-mode assert.
// Quest fields are labelled partial current projections; no complete original-class identity claimed.
// All notification/quest callbacks, item deletion, mode/event/factory APIs remain opaque.
// 0x00000001403F3280
int OBJECTS_OperateFunction53_CompellingOrb(Operation*op,int operate){
 if(op->object&&op->object->mode!=0)return 0;
 Unit*item=sub_00000001402E4180(sub_0000000140236970(op->player),0x20326671,op->game->difficulty);
 if(!item){ErrorSound(op->player);return 0;}
 auto row=ItemRowFor(op->game->version,item->classId);
 if(row->quest&&row->difficulty&&UnitStat(item,356)!=op->game->difficulty){ErrorSound(op->player);return 0;}
 if(sub_000000014023FBB0(sub_0000000140236970(op->player))!=item){ErrorSound(op->player);return 0;}
 if(Test(Flags(op->game,op->player),18,0)){ErrorSound(op->player);return 0;}
 Quest*q=FindQuest(op->game,19);++q->hits;
 if(q->hits>=2){RemoveKhalimItems(op->game,op->player);Set(Flags(op->game,op->player),18,0);Set(Flags(op->game,op->player),18,13);
  if(Test(Flags(op->game,op->player),21,4)&&!Test(Flags(op->game,op->player),21,0))Set(Flags(op->game,op->player),21,0);
  if(Unit*orb=FindMonster(op->game,q->orbGuid)){ModeChange mode;sub_000000014038CB80(orb,0,&mode);mode.x=0;mode.y=0;sub_000000014038C4A0(op->game,&mode,1);sub_0000000140448FE0(op->game,orb);}
  sub_0000000140238380(op->object,1);auto objectRow=ObjectRowFor(op->game->version,op->object?op->object->classId:-1);
  sub_00000001402EC000(op->game,op->object,1,(objectRow->frameCount1>>8)+op->game->frame,nullptr,0,0,0);q->smashed=1;
  Game*questGame=q->game;questGame->quests->event=10;SUNIT_IterateUnitsOfType(questGame,0,nullptr,QUESTS_FXIterate);q->sequence(q);
  auto player=op->player;if(player&&player->partyContext&&player->type==0){auto party=sub_00000001403330E0(player->partyContext,player);if(party!=0xFFFF)sub_0000000140332B40(op->game,party,ACT3Q5_UnitIterate_DeleteKhalimItems,nullptr);}
  D2_ASSERT(op->object&&op->object->mode!=0);
 }
 return 1;
}

```
