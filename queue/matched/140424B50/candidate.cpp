// non-original: copy the actual equipped-weapon output to its value snapshot before subsequent opaque item calls, matching observed native lifetime; no additional accesses.
// Full verified modern93847 unpaired430610/430810 sources and source-anchored actual SkillSrvDo3/5. Ordinary item/mastery/missile/stat roles only.
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2UnitStrc{int type,classId;char gap8[0x11c];unsigned flags,flagsEx,context;char gap130[0x8d];unsigned char version;};
struct Inventory;
Inventory* GetPlayerData(D2UnitStrc*); // 0x0000000140236970
// iblis: differs same actual typed ordinary inventorygetter physicalpointer ABI as fullsubmitteddefinition.
int sub_0000000140241570(Inventory*,D2UnitStrc**,int*,int*); // 0x0000000140241570
D2UnitStrc* sub_00000001402494A0(Inventory*,int); // 0x00000001402494A0
// Full modern Throw source + observed currentcaller establish equip outputs and opposite-hand-from-bodyloc role; helper now takes given slot directly, no guessed body.
int sub_0000000140228C10(D2UnitStrc*); // 0x0000000140228C10
// iblis: differs same ordinary item prefix and actual int IsThrowable result as fullmatcheddefinition.
int STATLIST_UnitGetItemStatOrSkillStatValue(D2UnitStrc*,int,unsigned short); // 0x000000014020E7C0
// iblis: differs same actual UnitGetItemStatOrSkillValue three-slot ushortlayer ABI as fullsubmitteddefinition.
struct D2SkillStrc;
int sub_000000014024D380(D2UnitStrc* pUnit, D2UnitStrc* pItem, D2SkillStrc* pSkill, int nType, int* pHasThrowBonus);   // 0x000000014024D380
// Complete verified93847 Throw documents two added ThrowingMastery bonuses; actual currentcallflow retains allfive args incl nulloutput, ordinary opaque unchanged.
struct Record_140214DE0{char gap[0x102];unsigned short missile;char gap104[0xbc];};
Record_140214DE0* sub_0000000140214DE0(unsigned char,unsigned); // 0x0000000140214DE0
int IsA(void*,int); // 0x000000014022CD00
D2UnitStrc* sub_0000000140363A40(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140363A40
D2UnitStrc* sub_0000000140363DE0(D2GameStrc*,int,D2UnitStrc*,int,int,int,int,int,int,int,int); // 0x0000000140363DE0
// Actual full Skills.cpp2330 CreateMissileFromOrigin role with context sixth, same eleven physical arguments; no omitted quantity flag.
void sub_000000014020E6B0(D2UnitStrc*,int,int); // 0x000000014020E6B0
// Actual matched AddStat wrapper three args implicitlydefault layer0; no fabricated fourthformal.
inline int MissileType(D2UnitStrc*item){if(!item||item->type!=4)return -1;return sub_0000000140214DE0(item->version,item->classId)->missile;}
inline unsigned Context(D2UnitStrc*u){if(!u)return (unsigned)-1;return u->context;}
inline void Flag(D2UnitStrc*u){if(u)u->flags|=0x40;}


#include "D2Assert.h"
struct Skill{char gap[0x190];unsigned calc[4];};
void* GetSkill(unsigned char,int); // 0x0000000140067390
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void* Weapon(void*); // 0x000000014023B720
// Complete primary SkillBar668 and supported567A20 establish ordinary equippedweapon getter role/fullsingleformal.
int Evaluate(unsigned char,D2UnitStrc*,unsigned,int,int); // 0x000000014028D240
// iblis: differs same actual gameplay unitprefix and unsigned formula-bit view; fullfiveformals.
struct Tables{char gap[0x1128];int missileCount;};struct D2DataTablesSlotStrc{Tables*tables;void*unused;};
extern D2DataTablesSlotStrc g_aDataTables[4]; // 0x0000000141D259C0
inline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].tables->missileCount;}
// 0x0000000140424B50
int SKILLS_SrvDo074_DoubleThrow(D2GameStrc*g,D2UnitStrc*u,int skill,int level){auto row=(const Skill*)GetSkill(g->version,skill);if(!row)return 0;auto weapon=(D2UnitStrc*)Weapon(u);if(!weapon)return 0;int missile=MissileType(weapon);if(missile<=0||missile>=Count(g->version))return 0;D2UnitStrc*created;if(IsA(weapon,38))created=sub_0000000140363DE0(g,missile,u,skill,level,Context(u),0,0,0,0,1);else created=sub_0000000140363A40(g,missile,u,skill,level,Context(u),0,0,0,0,1);if(created){int damage=Evaluate(g->version,u,row->calc[0],skill,level);int hit=sub_000000014024D380(u, weapon, 0, 0, nullptr);sub_000000014020E6B0(created,25,damage);sub_000000014020E6B0(created,19,hit);}return 1;}
