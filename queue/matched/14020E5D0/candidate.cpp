#include "D2Assert.h"
struct StatList;
struct Unit { int nType; char pad04[0x84]; StatList* stats; char pad90[0x12d]; unsigned char tableIndex; };
int sub_000000014020E750(Unit*,int,unsigned short); // 0x000000014020E750
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E3E0
void sub_000000014020BA40(unsigned char,StatList*,int); // 0x000000014020BA40
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
struct Registry_140244490;
Registry_140244490* Events();   // 0x0000000140244490
struct StatIncrease {Unit* pUnit;int nStat;int nDifference;};
void Notify(char*,const StatIncrease*); // 0x000000014006E4A0
// iblis: differs Original passes a 16-byte unit-pointer/stat-id/delta event at rsp+30; existing bool-pointer declarations describe a different payload view.
// 0x000000014020E5D0
void STATLIST_SetUnitStat(Unit* p,int stat,int value,unsigned short layer){
 int old=sub_000000014020E750(p,stat,layer);
 D2_ASSERT(p);
 unsigned char version=p->tableIndex;
 if(STATLIST_SetStatValue(version,p->stats,stat,value,layer)&&p->nType==0){
  sub_000000014020BA40(version,p->stats,(stat<<16)+layer);
  if(value>old){StatIncrease event={p,stat,value-old};Notify(((char*)Events())+0x5c8,&event);}
 }
}
