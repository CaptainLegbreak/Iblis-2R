// Full primary Codex SkillItem.cpp964 EventFunc19_Slow; callback table ordinal19 plus whole rare clamp/curse/stat flow corroborate identity.
struct Damage;struct StatList;
struct Game{char unknown[0x106];unsigned char version;};
struct MonsterData{char unknown[0x1A];unsigned char flags;};
struct Unit{int type,classId;char unknown8[8];MonsterData*data;char unknown18[0x1BD-0x18];unsigned char version;};
struct Record_1400670E0{char unknown[0x3C];unsigned char flags[4];};
struct MonsterInfo{char unknown[0xC];int enabled;};
struct Curse{Unit*caster;Unit*target;int skill,level,duration,stat,value,state;void*callback;};
// Complete ordinary48B Curse header layout: Codex Include/D2ItemsWorld.h192 and exact event15/3C7D60.
int ItemStat(Unit*,int,unsigned short); // 0x14020E7C0
Record_1400670E0* MonRecord(unsigned char,int); // 0x1400670E0
MonsterInfo* MonInfo(unsigned char,int,int); // 0x14026DE80
StatList* ApplyStateEffect(Curse*); // 0x140363230
// iblis: differs actual primary Skills.cpp3466 returns StatList*, used from RAX here; older void callers discard it. Curse and Event_140392720 are physical48B views, actual named curse fields retained.
int STATLIST_SetStatValue(unsigned char,StatList*,int,int,unsigned short); // 0x14020E3E0
void UnitUpdateAnimRateAndVel(Unit*,const char*,int); // 0x140238EB0
extern const char g_file[]; // 0x14015F6C40
inline int UniqueFlag(Unit*u,unsigned mask){return u->data&&(u->data->flags&mask)!=0;}
inline int IsBoss(Unit*u){auto record=MonRecord(u->version,u->classId);if(!record)return 0;return record->flags[0]&0x40;}
// D2R data-driven hireling predicate, ordinary opaque table getter with ABI corroborated matched2994D0/submitted3EFA90.
inline int HirelingType(Unit*u){if(u&&u->type==1){auto record=MonInfo(u->version,u->version!=1,u->classId);if(record)return record->enabled;}return 0;}
inline int UnitType(Unit*u){return u?u->type:6;}
inline int UniqueFlagChecked(Unit*u,unsigned mask){if(u&&UnitType(u)==1)return UniqueFlag(u,mask);return 0;}
// 0x14037CA70
int SKILLITEM_EventFunc19_Slow(Game*game,int event,Unit*attacker,Unit*unit,Damage*damage,int skill,int level){
 if(!attacker||!unit)return 0;
 int slow=ItemStat(attacker,(unsigned)skill>>16,skill);
 if(!slow)return 0;
 int cap;
 const int type=UnitType(unit);
 if(type==0)cap=50;
 else if(type==1){
 if(UniqueFlagChecked(unit,12))cap=50;
 else if(IsBoss(unit))cap=50;
 else if(HirelingType(unit))cap=50;
 else if(UniqueFlagChecked(unit,2))cap=75;
 else cap=90;
 }else return 0;
 // non-original: factor the identical clamp from the source's arms into one common value boundary.
 if(slow<cap)cap=slow;
 Curse curse={};curse.caster=attacker;curse.target=unit;curse.skill=0;curse.level=1;curse.duration=750;curse.stat=67;curse.value=-cap;curse.state=24;
 auto stats=ApplyStateEffect(&curse);if(!stats)return 0;
 STATLIST_SetStatValue(game->version,stats,68,-cap,0);
 STATLIST_SetStatValue(game->version,stats,69,-cap,0);
 UnitUpdateAnimRateAndVel(unit,g_file,0);return 1;
}
