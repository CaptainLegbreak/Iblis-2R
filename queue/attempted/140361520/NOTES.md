
## 2r-mkh0 (esk), 2026-12-24 05:18:05Z

# PopulateRoom: preferred complete source
Complete Unknown_0054DAC0.cpp802..910, MonsterChoose206 boss selection, MonsterRegion434 lookup, primary GameStrc.h67 real region-array1024, CoordList/Dungeon helpers. All six direct APIs source-known/opaque. Actual three retailasserts retained. UniqueGroup all9 canonical inputs incl dropped legacy setups retained; ChampionMinions actual extracted5 slots includes explicit source promotion flags16, group actual6 order(id,min,max). Chooser fully writes output on all paths (verified3E05F0).
Two substantive launches: FIRST is REJECTED semantically: simplified Boss omitted final observable room-seed roll despite same return category. It also used inaccurate regions[1] extent; NEVER adopt first/best auto snapshot. Corrected preferred source below restores FULL original Boss including final RNG draw/threshold then caller1->2 conversion and actual primary region array1024. Corrected1272raw,1229 after normal dropped setups/native1215; alternate stock variants1243/1222 still DIFF. No EQUAL/equivalence claim, no more grammar variants. All ordinary source roles/roomdensity/coords/spawns only; no wire/protection/loader bodies. Claim terminal0/separateownJSON preceded every authored write/compile.

## Preferred complete corrected source (supersedes auto-best)
```cpp
#include "D2Assert.h"
struct Unit;struct Region;struct Room;
struct Seed{unsigned low,high;};
struct Rect{int left,top,right,bottom;};
struct CoordList{Rect boxes[2];int node;int pad24;int index;int pad2C;CoordList*next;};
struct Logic{char pad[0x58];CoordList*list;};struct Level{char pad[0x1F8];int id;};
struct RoomEx{char pad0[0x50];unsigned flags;char pad54[0x3C];Level*level;char pad98[0x10];Logic*logic;};
struct Room{char pad0[0x18];RoomEx*ex;char pad20[0x80];Seed seed;};
struct Region{char pad0[4];int count,populated,rooms;char pad10[0x2B4];int density;unsigned char bossMin,bossMax;char pad2CA[0xA];unsigned char uniques;};
struct Game{char pad0[0x106];unsigned char version;char pad107[0xA1];Seed seed;char pad1B0[0x20];Region*regions[1024];};
// Region pointer array1024 from complete primary Include/D2GameStrc.h67; modern base1D0 independently corroborated by this whole target.
struct MonRecord{char pad0[0x32];short base;char pad34[0x31];unsigned char minGroup,maxGroup,sparse;};
struct Tables{char pad[0xF98];int count;};struct TableSlot{Tables*data;void*unused;};
extern TableSlot g_aDataTables[4]; // 0x0000000141E14C40
MonRecord* MonsterRecord(unsigned char,int); // 0x000000014006CAE0
// iblis: differs source-known Game/Room/CoordList prefixes, full6 fields and byte min/max retained.
Unit* SpawnGroup(Game*,Room*,CoordList*,int,unsigned char,unsigned char); // 0x000000014035FEE0
// iblis: differs full modern source-known extracted champion-minion role adds explicit promotion flags consumed by primary PromoteToChampion.
void ChampionMinions(Game*,Unit*,CoordList*,int,unsigned short); // 0x0000000140360340
int CanPopulate(Game*,Room*); // 0x0000000140361370
// iblis: differs equivalent source-known gameplay prefixes, canonical all9 slots retained, source flags16 at ninth.
Unit* UniqueGroup(Game*,Room*,CoordList*,int,int,int,int,int,short); // 0x00000001403DB9C0
// iblis: differs equivalent full source-known chooser prefixes and actual always-written output pointer; all6 inputs retained.
int Choose(Game*,Region*,Room*,MonRecord**,unsigned char,int); // 0x00000001403E05F0
inline unsigned Random(Seed*s){unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);return(unsigned)n;}
inline CoordList* GetCoords(Room*r){auto logic=r->ex->logic;D2_ASSERT(logic);return logic->list;}
inline int PopulatedLevel(Room*r){auto ex=r->ex;D2_ASSERT(ex);if(ex->flags&0x800000)return 0;return ex->level->id;}
inline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].data;}
inline int Special(unsigned char v,int id){if(id<0)return 0;auto row=MonsterRecord(v,id);if(row)id=row->base;if(id<0)return 0;if(id>=GetTables(v)->count)return 0;if(id==19||id==91)return 1;return 0;}
inline int Boss(Region*r,Room*room){const unsigned char max=r->bossMax;const unsigned char count=r->uniques;if(count<r->bossMin){const int divisor=r->rooms;if(divisor){const int factor=r->count;if((int)(Random(&room->seed)%100)<100*factor/divisor)return 0;}}if(count<max&&(int)(Random(&room->seed)%100)<=5)return 0;if((int)(Random(&room->seed)%100)>35)return 2;return 1;}
// Complete Unknown_0054DAC0.cpp802..910 plus full MonsterChoose206/MonsterRegion434 and coordinate-list helpers. Modern extracted ChampionMinions explicit16 and canonical9 UniqueGroup retained; no unknown callee bodies.
// 0x0000000140361520
void D2GAME_PopulateRoom(Game*g,Room*room){
 if(!CanPopulate(g,room))return;
 CoordList*list=GetCoords(room);if(!list)return;
 Region*region=g->regions[PopulatedLevel(room)];region->density=region->density>10000?10000:region->density;int increase=0;
 while(list){if(list->index&&!list->node){Rect rect=list->boxes[1];if(rect.left||rect.right){rect.left*=5;rect.top*=5;rect.right*=5;rect.bottom*=5;
 for(int i=(rect.right-rect.left)/3*((rect.bottom-rect.top)/3);i>0;){
 if((int)(Random(&g->seed)%100000)<=region->density){MonRecord*row;int id=Choose(g,region,room,&row,20,0);if(!row)return;
 int type=Boss(region,room);if(type==1)type=2;int spawned=0;
 if(type==0){int championId=Choose(g,region,room,&row,0,1);Unit*champion=UniqueGroup(g,room,list,championId,1,0,0,1,16);if(champion){ChampionMinions(g,champion,list,championId,16);spawned=1;}}
 else{unsigned char min=1,max=1;if(!Special(g->version,id)){min=row->minGroup;max=row->maxGroup;}if(!row->sparse||(int)(Random(&g->seed)%100)<=row->sparse)spawned=SpawnGroup(g,room,list,id,min,max)!=nullptr;}
 if(spawned)increase=1;--i;
 }else --i;
 }
 }}list=list->next;}
 if(increase)++region->populated;
}

```
