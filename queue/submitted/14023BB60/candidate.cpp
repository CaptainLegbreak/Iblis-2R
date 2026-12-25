#include "D2Assert.h"
// Complete primary Units.cpp2656, Composit.cpp270 and Items.cpp1344, modern source-known bank and inventory accessors.
// D2R physical mode/output scalar reuse follows the positively identified complete caller; old output-indeterminate cases are not imported.
// D2R playerclass7 range bonus is observed in this same positively identified gameplay caller.
struct Unit {unsigned type;int classId,id,mode;char gap10[0x30];void*seq;char gap48[0x10];int seqMode;char gap5c[0xcc];unsigned flagsEx;char gap12c[0x91];unsigned char version;};
struct Monster {char gap[0xe];unsigned char melee;};
struct Item {char gap[0x115];unsigned char range;};
Monster* MonsterRecord(unsigned char,int); // 0x0000000140067150
// iblis: differs same ordinary monster record identity with actual melee-range byteE view, physical arguments unchanged.
Item* ItemRecord(unsigned char,unsigned); // 0x0000000140214DE0
// iblis: differs same actual1C0-byte item record with range-adder byte115; complete ABI retained.
void* Inventory(Unit*); // 0x0000000140236970
// iblis: differs same complete ordinary Unit prefix reaching canonical inventory shared-object fields90/98/A0, no body/clobber claim.
int INVENTORY_GetEquippedWeapon(void*,Unit**,int*,int*); // 0x0000000140241570
// iblis: differs the same object, seen through the types this unit names
// Full ordinary INVENTORY_GetEquippedWeapon role from complete primary caller; all actual four output slots retained.
void D2COMMON_11013_ConvertMode(Unit*,int*,int*,int*); // 0x000000014024CFD0
// iblis: differs the same object, seen through the types this unit names
// Source-identified D2COMMON_11013_ConvertMode by independent93847 addressmap33A1F0 and full Composit.cpp argument flow; opaque unchanged.
void COMPOSIT_GetWeaponClassCode(Unit*,unsigned int,unsigned int,int,void*,int*,unsigned char); // 0x000000014028EE00
// Source-identified complete COMPOSIT_GetWeaponClassCode role and modern trailing dataset; opaque actual7slots unchanged.
__forceinline int AnimMode(Unit*u){if(!u)return 0;if(u->type<=1&&u->seq)return u->seqMode;return u->mode;}
__forceinline unsigned char ItemRange(Unit*u){if(u&&u->type==4)return ItemRecord(u->version,u->classId)->range;return 0;}
// non-original source predicate boundary for actual class7 extra melee range, no added operations.
__forceinline int ClassId(Unit*u){D2_ASSERT(u);if(u)return u->classId;return -1;}
__forceinline int RangeBonus(Unit*u){ return ClassId(u)!=7?0:2; }
// 0x000000014023BB60
int UNITS_GetMeleeRange(Unit*u){
D2_ASSERT(u);int range;switch(u->type){case 1:{auto r=MonsterRecord(u->version,u->classId);if(!r)return 0;range=r->melee;if(range==255){ auto inv=Inventory(u);int type=u->type;int id=u->classId;int mode=AnimMode(u);int m=mode;if(u->flagsEx&8){D2COMMON_11013_ConvertMode(u,&type,&id,&mode);m=mode;}COMPOSIT_GetWeaponClassCode(u,type,id,m,inv,&mode,u->version);if(mode!=6)return 0;return 2; }break;}case 0:{Unit*weapon;int type,flags;int bonus=RangeBonus(u);if(!INVENTORY_GetEquippedWeapon(Inventory(u),&weapon,&type,&flags))return 0;range=ItemRange(weapon)+bonus;break;}default:return 0;}return range;}



