#include "D2Assert.h"
// Complete ItemsMagic1479 legacy set selection; modern condition/season fields are observed local gameplay adaptation.
struct Unit;struct StatList;struct StatRow;
struct Seed{unsigned low,high;};
struct ItemData{int quality;Seed seed;char pC[12];unsigned flags;char p1C[0x18];int fileIndex;char p38[8];unsigned short format;};
struct Unit{int type,cls;char p8[8];ItemData*item;char p18[0x70];StatList*stats;char p90[0x12D];unsigned char version;};
struct Game{char p0[0x101];unsigned char expansion;char p102[4];unsigned char version;char p107;int ladder;};
struct Drop{Unit*unit;};
struct ItemRecord{char p0[0x80];unsigned code;};
struct SetItem{short id;char p2[0x26];unsigned code;unsigned char flags;char p2D[0x5D];unsigned short firstSeason;short lastSeason;char p8E[2];unsigned calc;};
struct SetRow{unsigned short id,stringId,version,reserved6;int unknown8,count;char p10[0x120];SetItem*items[6];};
static_assert(sizeof(SetRow)==0x160,"actual runtime set row");
struct Tables{char p0[0x13A8];SetRow*sets;unsigned long long count;};
struct Slot{Tables*table;void*other;};
extern Slot g_aDataTables[4]; // 0x0000000141E14C40
StatRow* FindStat(unsigned char,int); // 0x00000001400F94C0
int Base(StatList*,int,StatRow*); // 0x0000000140250EA0
int Total(StatList*,int,StatRow*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
ItemRecord* ItemTxt(unsigned char,int); // 0x000000014025BCE0
int Eval(unsigned char,Unit*,unsigned); // 0x00000001402C22A0
void Assign(int,Unit*,Unit*,const void*,int,int); // 0x00000001402D0040
// Complete classic six-slot API retained; current caller has no explicit sixth setup. No omitted used input or callee parity claim.
__forceinline Tables*GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
__forceinline ItemData*Data(Unit*u){if(u&&u->type==4)return u->item;return nullptr;}
__forceinline Seed*ItemSeed(Unit*u){auto d=Data(u);if(d)return &d->seed;return nullptr;}
__forceinline unsigned short Format(Unit*u){D2_ASSERT(u);D2_ASSERT(u->type==4);D2_ASSERT(u->item);return u->item->format;}
__forceinline void FileIndex(Unit*u,int id){D2_ASSERT(u);D2_ASSERT(u->type==4);D2_ASSERT(u->item);u->item->fileIndex=id;}
__forceinline void Flag(Unit*u,unsigned mask,int set){auto d=Data(u);if(d){if(set)d->flags|=mask;else d->flags&=~mask;}}
__forceinline int Stat(Unit*u,int id){auto list=u->stats;if(!list)return 0;auto row=FindStat(u->version,id);if(!row)return 0;return Total(list,id<<16,row);}
__forceinline int BaseStat(Unit*u,int id){auto row=FindStat(u->version,id);if(!row)return 0;auto list=u->stats;if(!list)return 0;return Base(list,id<<16,row);}
__forceinline unsigned Limited(Seed*s,int max){if(max<=0)return 0;unsigned long long n=0x6AC690C5ull*s->low+s->high;s->low=(unsigned)n;s->high=(unsigned)(n>>32);if((max-1)&max)return(unsigned)n%(unsigned)max;return(unsigned)n&(max-1);}
__forceinline void InitLow(Seed*s,unsigned n){s->low=n;s->high=666;}
// 0x00000001403CD280
int sub_00000001403CD280(Game*g,Unit*u,Drop*drop){
 auto item=ItemTxt(g->version,u?u->cls:-1);if(!item)return 0;
 auto table=GetTables(g->version);
 unsigned saved=ItemSeed(u)->low;unsigned short format=Format(u);
 int durability=Stat(u,72);int maximum=BaseStat(u,73);
 int n=2*durability;if(n>=255)n=255;SetStat(u,72,n,0);
 n=2*maximum;if(n>=255)n=255;SetStat(u,73,n,0);
 auto rows=table->sets;unsigned long long i=0;
 for(;i<table->count;++i)if(rows[i].version>=100)break;
 auto count=i;unsigned start=Limited(ItemSeed(u),(int)count);int file=-1;
 for(i=0;i<count;++i){auto set=&rows[(i+start)%count];if(set->version<100||format>=100){for(int j=0;j<set->count;++j){auto r=set->items[j];if(item->code==r->code){
 if(r->flags&4)continue;
 if(!g->expansion&&r->firstSeason&&r->lastSeason>=0&&(!g->ladder||(short)r->firstSeason>0))continue;
 if(!(r->flags&1))continue;
 if(r->calc!=-1u&&!Eval(g->version,drop->unit,r->calc))continue;
 file=r->id;break;
 }}}}
 if(file!=-1){FileIndex(u,file);Flag(u,16,0);Assign(4,nullptr,u,nullptr,0,0);return 1;}
 InitLow(ItemSeed(u),saved);return 0;
}
