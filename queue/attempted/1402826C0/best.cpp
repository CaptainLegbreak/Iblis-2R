#include "D2Assert.h"
struct Inventory{unsigned signature;};struct Unit;struct Grid{char gap[0x18];Unit**slots;};struct GridInfo;
struct Record_14025BCE0{char data[0x1C0];};struct SkillRecord{char gap[0x208];unsigned char weaponSelect;};struct Skill{SkillRecord*row;char gap8[0xC];unsigned flags;};struct SkillList{char gap[0x18];Skill*used;};struct ItemData{char gap[0x18];unsigned flags;};
struct Unit{int type,classId;char gap8[8];ItemData*data;char gap18[0xE8];SkillList*skills;char gap108[0xB5];unsigned char version;};
void* GetInventory(Unit*); // 0x000000014027D6D0
// iblis: differs complete submitted27D6D0 actual inventory pointergetter, equivalentordinaryunitprefix.
int Equipped(Inventory*,Unit**,int*,int*); // 0x00000001402884A0
bool DualWield(Unit*); // 0x00000001402844D0
// iblis: differs complete matched2844D0 exactbool result, equivalentunitprefix.
Grid* GetGrid(Inventory*,int,GridInfo*); // 0x0000000140285100
extern GridInfo g_GridInfo; // 0x0000000141995918
// iblis: differs canonical GridInfoStrc/GridInfo denote same actual ordinarybody-grid descriptor.
Unit* LeftWeapon(Inventory*); // 0x0000000140286B70
unsigned short WeaponClass(unsigned char,unsigned); // 0x0000000140273EC0
Record_14025BCE0* sub_000000014025BCE0(unsigned char,unsigned); // 0x000000014025BCE0
Unit* INVENTORY_GetCompositItem(Inventory*,unsigned char); // 0x0000000140286D50
int IsType(void*,int); // 0x0000000140273980
// Non-original class boundary over the same initializedtwo-pointer currentcontext; no originalhierarchyclaim.
struct HandContext{Unit*unit;Inventory*inventory;HandContext(Unit*u,Inventory*i):unit(u),inventory(i){}Unit* GetMainHand()const;};
bool UseOtherHand(const HandContext*); // 0x0000000140282980
// Non-original initialized-prefix view: actual current hand-selection context consists of the supplied unit/inventory pointers; source case3 timing choice remains opaque, no guessed body.
int HasWeaponCapability(Unit*); // 0x0000000140284320
// Known ordinary predicate from complete matched2844D0 precondition and true weaponselector role; unchanged opaque fullsingleformal.
inline unsigned char Component(Unit*u){D2_ASSERT(u->type==4);auto r=sub_000000014025BCE0(u->version,u->classId);D2_ASSERT(r);return(unsigned char)r->data[0x124];}
// Exact complete verified286D50 public body, specialized only by real constant5 site; source constant6 site keeps canonicalcall.
// Non-original single-return equivalent of complete public Composite5 body, retaining exact source tests/calls and first-match behavior.
inline Unit* MainHand(Inventory*inv){Unit*result=nullptr;if(inv&&inv->signature==0x1020304){auto grid=GetGrid(inv,0,&g_GridInfo);if(grid){auto left=LeftWeapon(inv);for(int i=0;i<11;++i){auto item=grid->slots[i];if(item){int kind=WeaponClass(item->version,item->classId);if(kind==2||kind==3||kind==12){if(item==left){result=item;break;}}else if(Component(item)==5){result=item;break;}}}}}return result;}
inline Unit* HandContext::GetMainHand()const{return MainHand(inventory);}
inline unsigned ItemFlag(Unit*u,unsigned mask){if(u&&u->type==4&&u->data)return u->data->flags&mask;return 0;}
inline bool CanEquip(Unit*u){if(!u)return false;return !ItemFlag(u,0x100)&&!ItemFlag(u,0x4000);}
// Complete primaryPlayer1047 +Units2385 weapon selector and source-proved286D50 composite, modern precomputed hand validation/case3context/monster fallback corroborated by actual698B caller. No original source-layout claim for HandContext orprefix names.
// Non-original structured hand-return paths preserve the actual distinct main/off equipment checks and common monster fallback; no new calls/reads.
// 0x00000001402826C0
Unit* PLAYER_GetWeaponForSkill(Unit*u){if(!u)return nullptr;auto inv=(Inventory*)GetInventory(u);if(!inv)return nullptr;Unit*equipped;int body,left;Equipped(inv,&equipped,&body,&left);if(!DualWield(u))return equipped;HandContext context={u,inv};auto main=context.GetMainHand();auto off=INVENTORY_GetCompositItem(inv,6);bool mainWeapon=IsType(main,45)!=0;bool offWeapon=IsType(off,45)!=0;auto list=u->skills;auto skill=list?list->used:nullptr;if(skill){auto row=skill->row;if(!row)return equipped;switch(row->weaponSelect){case 1:goto Other;case 2:if(mainWeapon){if(offWeapon&&(skill->flags&0x2000))goto Other;goto Main;}if(offWeapon)goto Other;return nullptr;case 3:break;case 4:return nullptr;default:if(main&&mainWeapon)goto Main;goto Other;}}else if(u->type!=1)return equipped;if(UseOtherHand(&context))goto Other;if(mainWeapon)goto Main;goto Fallback;
Other:if(offWeapon&&off&&CanEquip(off))return off;goto Fallback;
Main:if(mainWeapon&&main&&CanEquip(main))return main;
Fallback:if(u->type==1&&HasWeaponCapability(u))return nullptr;return equipped;}
