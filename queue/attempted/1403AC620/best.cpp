// Complete PLAYERSTATS_ResetToBaseStats, supplied Unknown_00570420.cpp:288.
// Exact caller3C54C0 and current full flow independently corroborate the role.
struct StatList; struct StatRecord;
struct Unit { unsigned type,classId; char gap08[0x80];StatList*stats;char gap90[0x12D];unsigned char tableIndex;};
struct D2GameStrc {char gap[0x106];unsigned char version;};
struct Record_140078690 {char gap[0x30];unsigned char strength,dexterity,energy,vitality;};
Record_140078690* sub_0000000140078690(unsigned char,int); // 0x0000000140078690
StatRecord* sub_00000001400F94C0(unsigned char,int); // 0x00000001400F94C0
int GetBase(StatList*,int,StatRecord*); // 0x0000000140250EA0
void sub_00000001402544F0(Unit*,int,int); // 0x00000001402544F0
void UNITROOM_RefreshUnit(Unit*); // 0x00000001402AA2B0
void sub_00000001403AC110(Unit*,int); // 0x00000001403AC110
void PLAYERSTATS_AddVitalityPoints(Unit*,int); // 0x00000001403AC260
__forceinline int STATLIST_GetUnitBaseStat(Unit*u,int stat,int){auto r=sub_00000001400F94C0(u->tableIndex,stat);if(!r)return 0;auto list=u->stats;if(!list)return 0;return GetBase(list,stat<<16,r);}
__forceinline void PLAYERSTATS_SpendStatPointsOnStrength(Unit*u,int n){if(n){sub_00000001402544F0(u,4,-n);sub_00000001402544F0(u,0,n);UNITROOM_RefreshUnit(u);}}
__forceinline void PLAYERSTATS_SpendStatPointsOnDexterity(Unit*u,int n){if(n){sub_00000001402544F0(u,4,-n);sub_00000001402544F0(u,2,n);UNITROOM_RefreshUnit(u);}}
// 0x00000001403AC620
void sub_00000001403AC620(D2GameStrc*game,Unit*u)
{
 if(!u||u->type!=0)return;
 auto record=sub_0000000140078690(game->version,u->classId);
 if(!record)return;
 PLAYERSTATS_SpendStatPointsOnStrength(u,record->strength-STATLIST_GetUnitBaseStat(u,0,0));
 sub_00000001403AC110(u,record->energy-STATLIST_GetUnitBaseStat(u,1,0));
 PLAYERSTATS_SpendStatPointsOnDexterity(u,record->dexterity-STATLIST_GetUnitBaseStat(u,2,0));
 PLAYERSTATS_AddVitalityPoints(u,record->vitality-STATLIST_GetUnitBaseStat(u,3,0));
}
