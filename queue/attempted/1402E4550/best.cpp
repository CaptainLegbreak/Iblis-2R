// Complete primary Items.cpp3470 +known matched ItemMode durability sender/lookup hierarchy.
#include "D2Assert.h"
#pragma pack(push,4)
union Seed{struct{unsigned low,high;};unsigned long long all;};
#pragma pack(pop)
struct D2ClientStrc;struct StatRecord;struct StatList;
struct UnitData{char p00[0x18];unsigned flags;char p1C[0x24];unsigned short format;char p42[0xAE];D2ClientStrc*client;};
struct D2UnitStrc{int type,classId;unsigned id;int mode;UnitData*data;char p18[0x10];Seed seed;char p30[0x58];StatList*stats;char p90[0xC8];D2UnitStrc*next;char p160[0x5D];unsigned char version;};
struct D2GameStrc{char p00[0x106];unsigned char version;};
int IsA(D2UnitStrc*,int); // 0x000000014022CD00
int HasDurability(D2UnitStrc*); // 0x000000014022BB30
int Throwable(D2UnitStrc*); // 0x0000000140228C10
StatRecord*StatCost(unsigned char,int); // 0x00000001400DD5D0
int Total(StatList*,int,StatRecord*); // 0x000000014020BB70
void SetStat(D2UnitStrc*,int,int,unsigned short); // 0x000000014020E5D0
int MaxDurability(D2UnitStrc*); // 0x000000014020FB70
int MaxStack(D2UnitStrc*); // 0x000000014022B9A0
void BreakItem(D2GameStrc*,D2UnitStrc*,D2UnitStrc*); // 0x00000001402D45A0
void ScheduleDurability(D2GameStrc*,D2UnitStrc*); // 0x00000001402E58A0
void ScheduleQuantity(D2GameStrc*,D2UnitStrc*); // 0x00000001402E5980
void SendStat(D2ClientStrc*,D2UnitStrc*,unsigned,int,int,unsigned short); // 0x00000001403122E0
D2UnitStrc**GetBucket(int,D2GameStrc*,unsigned); // 0x000000014032BC10
void HandleDepletedWeapons(D2GameStrc*,D2UnitStrc*); // 0x00000001403383A0
// Sender/lookup/gameplay APIs remain opaque. Full source third SendPacket0x3E input is1; stock marks it dropped, never invent a nativeR8 value.
__forceinline int Stat(D2UnitStrc*u,int stat){if(!u)return 0;auto p=u->stats;if(!p)return 0;auto r=StatCost(u->version,stat);return r?Total(p,stat<<16,r):0;}
__forceinline int ItemFlag(D2UnitStrc*u,unsigned flag){if(u&&u->type==4&&u->data)return u->data->flags&flag;return 0;}
__forceinline unsigned short Format(D2UnitStrc*u){D2_ASSERT(u);D2_ASSERT(u->type==4);D2_ASSERT(u->data);return u->data->format;}
__forceinline D2ClientStrc*GetClient(D2UnitStrc*u){if(!u||u->type!=0)return nullptr;return u->data->client;}
__forceinline Seed*GetSeed(D2UnitStrc*u){D2_ASSERT(u);return &u->seed;}
__forceinline unsigned long long Random(Seed*s){unsigned long long n=s->high+0x6AC690C5ull*s->low;s->high=(unsigned)(n>>32);s->low=(unsigned)n;return n;}
__forceinline unsigned long long Roll(D2UnitStrc*u){return Random(GetSeed(u));}
// Current helper snapshots client BEFORE opaque SetStat, then notifies only a nonnull client. No networking implementation.
__forceinline void SetAndNotify(D2UnitStrc*player,D2UnitStrc*item,int stat,int value){auto client=GetClient(player);SetStat(item,stat,value,0);if(client)SendStat(client,item,1,stat,value,0);}
__forceinline D2UnitStrc*FindItem(D2GameStrc*g,unsigned id){D2_ASSERT(g);auto p=GetBucket(4,g,id);if(!p)return nullptr;for(auto u=*p;u;u=u->next)if(u->id==id)return u;return nullptr;}
// 0x00000001402E4550
void ITEMS_UpdateDurability(D2GameStrc*game,D2UnitStrc*player,D2UnitStrc*item){
 int weapon=IsA(item,50);int stack=IsA(item,45);
 unsigned itemId=~0u;
 if(item)itemId=item->id; // complete nullable GUID value boundary, same raw DWORD and -1 default
 if((!weapon&&!stack)||!HasDurability(item))return;
 int chance=4;if(weapon)chance=10;else if(Throwable(item)){if(game->version==1)return;chance=10;}
 if((unsigned)Roll(player)%100>=(unsigned)chance)return;
 int durability=Stat(item,72)-1;
 if(durability>0){if(durability>=MaxDurability(item))durability=MaxDurability(item);ScheduleDurability(game,item);SetAndNotify(player,item,72,durability);}
 else{
  if(!stack&&!ItemFlag(item,0x100)){BreakItem(game,player,item);return;}
  if(Format(item)>=1){
   int quantity=Stat(item,70);
   if(quantity>1){--quantity;SetAndNotify(player,item,70,quantity);durability=MaxDurability(item);SetAndNotify(player,item,72,durability);}
   else{SetAndNotify(player,item,72,0);SetAndNotify(player,item,70,0);HandleDepletedWeapons(game,player);}
   // Depletion may replace/remove the item: resolve the captured GUID again, never dereference the old pointer afterwards.
   auto current=FindItem(game,itemId);if(current&&MaxStack(current)>0){ScheduleQuantity(game,current);ScheduleDurability(game,current);}
  }else SetAndNotify(player,item,72,0);
 }
}
