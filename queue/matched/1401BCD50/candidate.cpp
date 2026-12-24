#include "D2Assert.h"
struct Unit{int type,cls;char gap8[0x1B5];unsigned char version;};
struct Record_1401B7560{char gap0[0x140];short missileA,missileB,missileC;};
struct Record_1400670E0{char gap0[0x68];short corpseSelectable;};
struct Linked_140067150{char gap0[4];unsigned char flags[4];char gap8[4];unsigned char overlayHeight;};
Record_1401B7560*sub_0000000140067390(unsigned char,int); // 0x140067390
// iblis: differs actual Skills row consumedclientMissiles140/142/144.
Record_1400670E0*sub_00000001400670E0(unsigned char,int); // 0x1400670E0
// iblis: differs actual MonStats consumedcorpseSelectable68.
Linked_140067150*sub_0000000140067150(unsigned char,int); // 0x140067150
// iblis: differs actual MonStats2 flags4/overlayC projection.
struct Unit_14006C8A0;struct Room_14006C8A0;
Room_14006C8A0*sub_000000014006C8A0(Unit_14006C8A0*); // 0x14006C8A0
struct D2UnitStrc;
int sub_000000014024D2D0(D2UnitStrc*,int); // 0x14024D2D0
bool sub_000000014023D130(Unit*,bool,bool,bool,bool); // 0x14023D130
// iblis: differs actual fullcallee entry consumes DL/R8B/R9B plus stackBYTE; allfour true flags arebool, older caller declarations widenfirsttwo toint. Allfive actualslots retained.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"existing source-proven game-wide spawn descriptor extent");
void*sub_0000000140110210(D2MissileStrc*,int); // 0x140110210
// Ordinary CreateClientMissile remains opaque. Actual currentcaller explicitly
// clears otherwise-unused EDX before the call, so observedsecondzero retained.
struct Tables{char gap0[0x1128];int missileCount;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141D259C0
// iblis: differs actual16Bdataset slots and missileCount1160.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missileCount;}
__forceinline int Flag(unsigned char v,int id,int bit){auto r=sub_0000000140067150(v,id);if(!r)return 0;return r->flags[bit>>3]&(1u<<(bit&7));}
// Complete primary Client/UNIT/PlrSkills1642 +Monster2623, validatedStart24.
// Current extra corpseflag68, five eligibility switches, two realversion-read
// phases and successfulno-op negative missile are labelled localmodern behavior.
// 0x1401BCD50
int sub_00000001401BCD50(Unit*u,int skillId,int skillLevel){auto version=Version(u);auto skill=sub_0000000140067390(version,skillId);if(!skill)return 0;auto flagVersion=Version(u);auto target=reinterpret_cast<Unit*>(sub_000000014006C8A0(reinterpret_cast<Unit_14006C8A0*>(u)));if(!target||target->type!=1)return 0;if(!Flag(flagVersion,target->cls,8))return 0;if(!sub_000000014024D2D0(reinterpret_cast<D2UnitStrc*>(target),0))return 0;auto monster=sub_00000001400670E0(target->version,static_cast<short>(target->cls));if(!monster->corpseSelectable)return 0;if(!sub_000000014023D130(target,true,true,true,true))return 0;auto record=sub_0000000140067150(version,target->cls);if(!record)return 0;int missile=skill->missileA;switch(record->overlayHeight){case 1:missile=skill->missileB;break;case 3:missile=skill->missileC;break;}if(missile<0)return 1;if(missile>=Count(version))return 0;D2MissileStrc p={};p.flags=0x2000;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(target);p.skill=skillId;p.level=skillLevel;p.missile=missile;if(sub_0000000140110210(&p,0))return 1;return 0;}
