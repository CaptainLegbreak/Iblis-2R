#include "D2Assert.h"
struct SkillRecord{short id;};struct Skill{SkillRecord*record;};struct SkillList{Skill*first,*left,*right,*used;};
struct Unit{int type,cls;char gap8[0xF8];SkillList*skills;char gap108[0xB5];unsigned char version;};
struct Record14025BCE0{char gap0[0x12E];short type;char gap130[0x12];unsigned char stackable;};
struct Record14026DAD0{char gap0[0xC];short ammo;char gapE[2];unsigned char throwable;};
struct Inventory{unsigned signature;};struct Info{unsigned char width,height;};struct Grid{char gap0[0x18];Unit**items;};
extern const Info bodyGridInfo; // 0x1418A6950
// iblis: differs actual read-only two-byte dimensions used for body grid0.
void*sub_000000014023B720(void*); // 0x14023B720
void*sub_0000000140236970(Unit*); // 0x140236970
// iblis: differs same actual Unit identity; ordinary inventory getter remains opaque.
Grid*sub_000000014023E110(Inventory*,unsigned long long,const Info*); // 0x14023E110
// iblis: differs same actual32B Grid consumed items18, all3 actual inputs retained.
Record14025BCE0*sub_0000000140214DE0(unsigned char,int); // 0x140214DE0
// iblis: differs actual Items record type12E/stackable142 projection.
Record14026DAD0*sub_0000000140226B90(unsigned char,int); // 0x140226B90
// iblis: differs actual ItemTypes record ammoC/throwable10 projection.
int sub_000000014020E7C0(Unit*,int,unsigned short); // 0x14020E7C0
int sub_000000014022EAB0(Unit*); // 0x14022EAB0
// Labelled current nullable record projection; native default is signed -1.
__forceinline int ItemType(Unit*u){int type=-1;auto r=sub_0000000140214DE0(u->version,u->cls);if(r)type=r->type;return type;}
__forceinline int Ammo(Unit*u){int value=0;if(u&&u->type==4){auto r=sub_0000000140226B90(u->version,ItemType(u));if(r)value=r->ammo;}return value;}
__forceinline unsigned Stackable(Unit*u){if(u&&u->type==4){auto r=sub_0000000140214DE0(u->version,u->cls);D2_ASSERT(r);return r->stackable;}return 0;}
__forceinline int Throwable(Unit*u){int value=0;if(u&&u->type==4){auto r=sub_0000000140226B90(u->version,ItemType(u));if(r)value=r->throwable;}return value;}
__forceinline int UsedId(Unit*u){auto list=u->skills;if(!list)return 0;auto skill=list->used;if(!skill)return 0;return skill->record->id;}
__forceinline Unit*BodyItem(Inventory*i,int slot){if(!i||i->signature!=0x1020304)return nullptr;auto grid=sub_000000014023E110(i,0,&bodyGridInfo);if(!grid)return nullptr;return grid->items[slot];}
// Complete primary Client/SKILLS/Skills.cpp388 SKILLS_CanThrow, independently
// identified by actual matched CheckThrowStart1B8F50 and its Weapon2826C0 call.
// Current local inventory/skill/record layouts labelled above; all APIs opaque.
// 0x140180D60
int sub_0000000140180D60(Unit*u){if(!u)return 0;if(u->type!=0)return 1;auto weapon=static_cast<Unit*>(sub_000000014023B720(u));int noAmmo=1;if(!weapon)return 1;if(Ammo(weapon)){noAmmo=0;if(!UsedId(u)&&sub_000000014020E7C0(weapon,157,0))return 1;}auto inventory=static_cast<Inventory*>(sub_0000000140236970(u));if(!inventory)return 0;auto item=BodyItem(inventory,4);if(item&&(!noAmmo||item==weapon)&&(Stackable(item)||Throwable(item)||sub_000000014020E7C0(item,125,0)))return sub_000000014022EAB0(item);item=BodyItem(inventory,5);if(item&&(!noAmmo||item==weapon)&&(Stackable(item)||Throwable(item)||sub_000000014020E7C0(item,125,0)))return sub_000000014022EAB0(item);return 0;}



