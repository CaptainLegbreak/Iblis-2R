// Full primary Codex SkillItem.cpp event callback28 (primary SkillItem.cpp849 and verified93847unpaired583A70), independently corroborated table ordinal and current stat/clamp/overlay flow.
struct Game;struct Damage;struct StatList;struct StatRecord;struct Record_1400F94C0;
struct Unit{int type,classId;char unknown8[0x88-8];StatList*stats;char unknown90[0x1BD-0x90];unsigned char version;};
Record_1400F94C0* StatCost(unsigned char,int); // 0x1400F94C0
int FullStat(StatList*,int,StatRecord*); // 0x140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x140254410
// iblis: differs actual submitted254410 definition establishes fourth ushort layer; six older int caller declarations are weak.
void UNITS_SetOverlay(void*,int); // 0x140281300
// Current two-argument ordinary overlay ABI also established matched400830, old unused third formal removed.
inline int GetTotal(unsigned char version,StatList*stats,int stat,unsigned short layer){if(!stats)return 0;auto record=StatCost(version,stat);if(!record)return 0;return FullStat(stats,(stat<<16)+layer,reinterpret_cast<StatRecord*>(record));}
inline int UnitStat(Unit*unit,int stat,unsigned short layer){if(!unit)return 0;return GetTotal(unit->version,unit->stats,stat,layer);}
int ItemStat(Unit*,int,unsigned short); // 0x140254600
int MaxLife(Unit*); // 0x140256210
// non-original: retain the legacy int-zero layer call view while preserving canonical ushort SetStat declaration; both represent identical zero argument.
// 0x1403C84D0
int SKILLITEM_EventFunc28_HealAfterKill(Game*game,int event,Unit*attacker,Unit*unit,Damage*damage,int skill,int level){
 if(!attacker||!unit)return 0;
 const int value=ItemStat(attacker,(unsigned)skill>>16,skill);
 if(!value)return 0;
 const int shifted=value<<8;
 const int maximum=MaxLife(attacker);
 int mana=UnitStat(attacker,6,0);
 if(mana>=maximum)return 0;
 mana+=shifted;
 mana=mana>0?mana:0;
 reinterpret_cast<void(*)(Unit*,int,int,int)>(SetStat)(attacker,6,mana<maximum?mana:maximum,0);
 UNITS_SetOverlay(attacker,151);return 1;
}
