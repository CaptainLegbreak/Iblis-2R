#include "D2Assert.h"
// Full PLAYERSTATS_AddVitalityPoints, supplied Unknown_00570420.cpp:251.
// Full ResetToBaseStats caller and current complete flow independently establish this role.
struct StatList;struct StatRecord;
struct Unit{unsigned type,classId;char gap08[0x80];StatList*stats;char gap90[0x12D];unsigned char tableIndex;};
struct Record_14006E750{char gap[0x42];unsigned char lifePerVitality,staminaPerVitality;};
struct D2StatChangeEventStrc{Unit*unit;int stat,amount;};
struct Registry_140244490;
Record_14006E750* sub_000000014006E750(unsigned char,int); // 0x000000014006E750
StatRecord* sub_00000001400DD5D0(unsigned char,int); // 0x00000001400DD5D0
int GetTotal(StatList*,int,StatRecord*); // 0x000000014020BB70
void STATLIST_AddStat(unsigned char,StatList*,int,int,unsigned short); // 0x000000014020E2F0
void STATLIST_SetUnitStat(Unit*,int,int,unsigned short); // 0x000000014020E5D0
Registry_140244490* Events(); // 0x0000000140244490
void Notify(char*,const void*); // 0x000000014006E4A0
// Exact source of2544F0, inlined into this target; no separate parity claim.
__forceinline void STATLIST_AddUnitStat(Unit*unit,int stat,int amount){if(!amount)return;D2_ASSERT(unit);STATLIST_AddStat(unit->tableIndex,unit->stats,stat,amount,0);if(amount>0){D2StatChangeEventStrc change={unit,stat,amount};Notify(((char*)Events())+0x5C8,(const void*)(reinterpret_cast<const bool*>(&change)));}}
__forceinline int STATLIST_UnitGetStatValue(Unit*unit,int stat,int){if(!unit)return 0;auto stats=unit->stats;if(!stats)return 0;auto record=sub_00000001400DD5D0(unit->tableIndex,stat);if(!record)return 0;return GetTotal(stats,stat<<16,record);}
// 0x0000000140360550
void PLAYERSTATS_AddVitalityPoints(Unit*unit,int points)
{
 if(!points)return;
 int cls;unsigned char version;
 if(!unit){version=0;cls=-1;}else{cls=unit->classId;version=unit->tableIndex;}
 auto record=sub_000000014006E750(version,cls);
 if(!record)return;
 STATLIST_AddUnitStat(unit,4,-points);
 STATLIST_AddUnitStat(unit,3,points);
 STATLIST_AddUnitStat(unit,7,record->lifePerVitality*points<<6);
 if(points>0)STATLIST_AddUnitStat(unit,6,record->lifePerVitality*points<<6);
 const int maxLife=STATLIST_UnitGetStatValue(unit,7,0);
 if(STATLIST_UnitGetStatValue(unit,6,0)>maxLife)STATLIST_SetUnitStat(unit,6,maxLife,0);
 STATLIST_AddUnitStat(unit,11,record->staminaPerVitality*points<<6);
 if(points>0)STATLIST_AddUnitStat(unit,10,record->staminaPerVitality*points<<6);
 const int maxStamina=STATLIST_UnitGetStatValue(unit,11,0);
 if(STATLIST_UnitGetStatValue(unit,10,0)>maxStamina)STATLIST_SetUnitStat(unit,10,maxStamina,0);
}
