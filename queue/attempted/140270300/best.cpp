#include "D2Assert.h"
// Complete Items1630..1700, StatsEx1269 and ItemMods600 source boundaries.
struct Stat { unsigned short layer,stat;int value; };
struct StatArray { Stat* data;unsigned long long count,capacity; };
struct StatList {char prefix[0x1C];int flags;char gap20[0xE8-0x20];StatArray full;};
struct Unit {char prefix[0x88];StatList*stats;char gap90[0x1BD-0x90];unsigned char version;};
struct Record_1401B7560 {char prefix[0x2DC];int costMult,costAdd;char tail[8];};
Record_1401B7560* sub_000000014006CD90(unsigned char,int); // 0x000000014006CD90
int sub_0000000140254690(Unit*,int,unsigned short); // 0x0000000140254690
struct StatCost {char prefix[0xC];int multiply,add;unsigned char valueShift;char gap15[0x2C-0x15];unsigned char encode;char tail[0x144-0x2D];};
struct D2DataTablesStrc {char prefix[0x1290];StatCost*statCosts;unsigned long long statCount;char gap12A0[0x14F0-0x12A0];int skillShift,skillMask;};
struct D2DataTablesSlotStrc {D2DataTablesStrc*table;void*other;};
extern D2DataTablesSlotStrc g_aDataTables[]; // 0x0000000141E14C40
static __forceinline unsigned char Version(Unit*u){if(u)return u->version;return 0;}
static __forceinline D2DataTablesStrc* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].table;}
static __forceinline StatCost* GetStatCost(unsigned char v,int id){auto t=GetTables(v);if(id>=0&&(unsigned long long)id<t->statCount)return &t->statCosts[id];return nullptr;}
static __forceinline int FullStats(Unit*u,Stat*out,int size){if(!u)return 0;auto list=u->stats;if(!list)return 0;if(!(list->flags&0x80000000))return 0;unsigned long long count=list->full.count;if(count>=(unsigned long long)size)count=size;Stat*p=list->full.data;Stat*end=&p[count];for(;p<end;++p){*out=*p;++out;}return(int)count;}
struct TimeMod{int period,min,max;};
static __forceinline int TimeAdjustment(int amount,int period,int base,int*outPeriod,int*outMin,int*outMax){int p=amount&3;int lo=((amount>>2)&0x3FF)-0x100;int hi=((amount>>12)&0x3FF)-0x100;if(outPeriod)*outPeriod=p;if(outMin)*outMin=lo;if(outMax)*outMax=hi;int diff=base-p*90;if(diff<0)diff=-diff;int rounded=((diff+7)/15)*15;int clamped=rounded>0?rounded:0;if(clamped>=359)clamped=359;if(clamped>180)clamped=360-clamped;return hi-((hi-lo)*clamped)/180;}
#define ADD_COST(M,A,V,BD) if(*sell*(V)>0xFFFF&&(M)){nSell+=*sell*(V)/1024*(M)+(A);nBuy+=*buy*(V)/(BD)*(M)+(A);loop.repair+=*repair*(V)/1024*(M)+(A);}else{nSell+=(M)* *sell*(V)/1024+(A);nBuy+=*buy*(M)*(V)/(BD)+(A);loop.repair+=*repair*(M)*(V)/1024+(A);}
// 0x0000000140270300
void sub_0000000140270300(Unit*item,int*sell,int*buy,int*repair,unsigned divisor){
 StatCost*record=nullptr;Stat stats[511];TimeMod time;int statId=0,value=0,nStats=0,nBuy=0,nSell=0;struct{int i,repair;}loop;loop.repair=0;
 nStats=FullStats(item,stats,511);auto tables=GetTables(Version(item));
 for(loop.i=0;loop.i<nStats;++loop.i){statId=stats[loop.i].stat;value=sub_0000000140254690(item,statId,stats[loop.i].layer);if(value){record=GetStatCost(item->version,statId);if(record){if(record->valueShift)value>>=record->valueShift;switch(record->encode){
 case 1:{auto skill=sub_000000014006CD90(item->version,stats[loop.i].layer);if(skill){ADD_COST(skill->costMult,skill->costAdd,value,4096);}break;}
 case 2:case 3:{const int layer=stats[loop.i].layer;int id=layer>>tables->skillShift;int level=layer&tables->skillMask;auto skill=sub_000000014006CD90(item->version,id);ADD_COST(skill->costMult,skill->costAdd,level,4096);break;}
 case 4:{TimeAdjustment(value,0,0,&time.period,&time.min,&time.max);int average=(time.max+time.min)/2;ADD_COST(record->multiply,record->add,average,1024);break;}
 default:ADD_COST(record->multiply,record->add,value,1024);break;
 }}}}
 *sell+=nSell/divisor;*buy+=nBuy/divisor;*repair+=loop.repair/divisor;
}
