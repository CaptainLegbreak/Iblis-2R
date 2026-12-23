#include "D2Assert.h"
struct StatList;struct StatRecord;struct Record_1400F94C0;struct Unit;
struct D2UnitStrc{char a[0x88];StatList*stats;char a90[0x12D];unsigned char version;};
struct StatChange{D2UnitStrc*unit;int stat,amount;};
Record_1400F94C0*StatCost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,StatRecord*); // 0x0000000140250F10
void AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x0000000140254130
int MaxLife(Unit*); // 0x0000000140256210
int STATLIST_GetMaxManaFromUnit(Unit*); // 0x0000000140256270
int STATLIST_GetMaxStaminaFromUnit(Unit*); // 0x00000001402562D0
struct Registry_14028B4C0;
Registry_14028B4C0* Events();   // 0x000000014028B4C0
void Notify(char* pTarget, const void* pEvent);   // 0x00000001400780C0
inline int UnitStat(D2UnitStrc*u,int stat){if(!u)return 0;auto list=u->stats;if(!list)return 0;auto r=StatCost(u->version,stat);if(!r)return 0;return GetTotal(list,stat<<16,reinterpret_cast<StatRecord*>(r));}
__forceinline void AddUnit(D2UnitStrc*u,int stat,int amount){if(!amount)return;D2_ASSERT(u);AddStat(u->version,u->stats,stat,amount,0);if(amount>0){StatChange change={u,stat,amount};Notify(((char*)Events())+0x5C8, (const void*)(reinterpret_cast<const bool*>(&change)));}}
// Complete actual matched2544F0 AddUnitStat boundary retained, including modern local event notification and post-call amount guard; no event backend body reconstructed.
// Full primary Common/Unknown_00627250.cpp125..169 ClampStaminaManaHP (006275B0), exact3C54C0 caller corroboration. Modern uses unit-add boundary instead of old pre-call list snapshot.
// 0x0000000140255EB0
void sub_0000000140255EB0(D2UnitStrc*u){if(!u||!u->stats)return;int value=UnitStat(u,10);int maximum=STATLIST_GetMaxStaminaFromUnit(reinterpret_cast<Unit*>(u));if(value>maximum){const int diff=maximum-value;if(diff)AddUnit(u,10,diff);}value=UnitStat(u,8);maximum=STATLIST_GetMaxManaFromUnit(reinterpret_cast<Unit*>(u));if(value>maximum){const int diff=maximum-value;if(diff)AddUnit(u,8,diff);}value=UnitStat(u,6);maximum=MaxLife(reinterpret_cast<Unit*>(u));if(value>maximum){const int diff=maximum-value;if(diff)AddUnit(u,6,diff);}}

// Genuine verified AddUnitStat body forced inline to model current LTCG visibility; ordinary inline remained an actual LOCALCALL, confirmed from own object argument setup. Original signed subtraction restored.
