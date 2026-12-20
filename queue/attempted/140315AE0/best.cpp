#include "D2Assert.h"
struct StatList; struct Record_1400F94C0; struct Inventory;
struct Game { char prefix[0x106]; unsigned char version; };
struct Unit { int type,cls,id,mode; char p10[0x78]; StatList* stats; char p90[0x94]; unsigned flags,flagsEx; char p12C[0x91]; unsigned char version; };
struct Record_1402B5AA0 { char p0[8]; int cls; char pC[0x14]; unsigned exp; char p24[0x128]; unsigned short nameFirst,nameLast; };
struct PetInfo { unsigned seed; int name,id; };
#pragma pack(push,1)
struct MercSave { unsigned short marker; unsigned flags,seed; unsigned short name,id; unsigned experience; };
#pragma pack(pop)
static_assert(sizeof(MercSave)==18,"legacy merc record");
struct Tables { char prefix[0x1500]; int* experience; };
struct D2DataTablesSlotStrc { Tables* tables; void* unused; };
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141E14C40
Record_1400F94C0* StatCost(unsigned char,int); // 0x00000001400F94C0
int GetTotal(StatList*,int,Record_1400F94C0*); // 0x0000000140250F10
void SetStat(Unit*,int,int,unsigned short); // 0x0000000140254410
int MaxLife(Unit*); // 0x0000000140256210
Inventory* GetInventory(Unit*); // 0x000000014027D6D0
Record_1402B5AA0* Hireling(unsigned char,int,int,int); // 0x00000001402B5AA0
unsigned ConvertLegacy(Game*,unsigned short,unsigned); // 0x00000001403158A0
Unit* CreateMerc(Game*,Unit*,unsigned short,unsigned,unsigned short,int,int); // 0x00000001403BE890
void UpdatePet(Unit*,int,int,PetInfo*); // 0x0000000140363BB0
void SendStat(Unit*,int,int); // 0x00000001403BAAC0
void UpdateMerc(Game*,Unit*,Unit*,int); // 0x000000014039EE50
void CombatMode(Game*,Unit*,int); // 0x0000000140378920
void DeleteEvents(Game*,Unit*); // 0x00000001403AB0F0
int ReadItems(Game*,Unit*,unsigned char*,unsigned,unsigned,int,int*); // 0x0000000140314860
void UpdateInventory(Game*,Unit*,int,int); // 0x000000014031BC80
void SendMercStats(Game*,Unit*,int); // 0x000000014039E800
void LogLine(const char*); // 0x00000001407D0360
void SaveError(const char*,int,const char*,int,const char*,...); // 0x0000000140BD1C10
__forceinline int UnitStat(Unit* unit,int stat) { if(!unit)return 0; auto list=unit->stats; if(!list)return 0;auto rec=StatCost(unit->version,stat);if(!rec)return 0;return GetTotal(list,stat<<16,rec); }
__forceinline Tables* GetTables(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables;}
inline Record_1402B5AA0* GetHireling(Game* game,unsigned short id,int level){return Hireling(game->version,game->version!=1,id,level);}
// Full PlrSave.cpp2231 antecedent. Current dataset, 18-byte save record and modern inventory version dispatch are local observed adaptations.
// Opaque notification APIs retain all source inputs; no notification/protocol implementation is reconstructed.
// 0x0000000140315AE0
int PLRSAVE_ReadLegacyMerc(Game* game,Unit* player,unsigned char* section,unsigned version,unsigned size,int* read)
{
 *read=0;
 if(version==71){if(*(unsigned short*)section!=0x4D4A)return 14;unsigned seed=*(unsigned*)(section+2);if(seed){unsigned short name=*(unsigned short*)(section+6);if(name)CreateMerc(game,player,name,seed,0xFFFF,0,0);}*read=8;return 0;}
 if(size<1){LogLine("Premature end of save data.");return 14;}
 if(!*section){*read=1;return 0;}
 unsigned char* start=section;
 if(size<sizeof(MercSave)){LogLine("Premature end of save data.");return 14;}
 auto saved=(MercSave*)section;section+=sizeof(MercSave);
 int dead=saved->flags&0x10000;
 auto row=GetHireling(game,saved->id,1);
 if(!row){LogLine("Unable to load merc.");return 14;}
 if(version<=89)saved->experience=ConvertLegacy(game,saved->id,saved->experience);
 saved->name+=row->nameFirst;
 if(saved->name>row->nameLast)saved->name=row->nameFirst;
 Unit* merc=CreateMerc(game,player,saved->name,saved->seed,saved->id,row->cls,dead);
 if(!merc){*read=(int)(section-start);return 0;}
 PetInfo pet;pet.seed=saved->seed;pet.name=saved->name;pet.id=saved->id;
 UpdatePet(player,7,merc?merc->id:-1,&pet);
 UnitStat(player,12);
 int maxLevel=*GetTables(game->version)->experience;
 int level=1;unsigned experience=saved->experience;
 if((unsigned)UnitStat(merc,13)<experience)SetStat(merc,13,experience,0);
 SendStat(merc,13,experience);
 for(;;){auto stats=GetHireling(game,saved->id,level);D2_ASSERT(stats);int next=level+1;if(next>maxLevel)break;if(experience<(unsigned)((next+1)*stats->exp*next*next))break;level=next;}
 UpdateMerc(game,player,merc,level);
 D2_ASSERT(GetInventory(merc));
 if(dead){merc->flags|=0x10000;CombatMode(game,merc,12);DeleteEvents(game,merc);}
 unsigned remaining=(unsigned)(start+size-section);
 int bytes=0,result=1;
 if(version>=72&&version<=105)result=ReadItems(game,merc,section,version,remaining,0,&bytes);
 else SaveError("SaveError",4,"<>",0,"Unsupported save version in inventory stream: %d (current=%d)",version,105);
 if(result)return result;
 UpdateInventory(game,merc,0,0);
 SetStat(merc,6,MaxLife(merc),0);
 SendMercStats(game,player,1);
 *read=(int)(section+bytes-start);
 return 0;
}
