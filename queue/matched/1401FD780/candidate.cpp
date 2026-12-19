#include "D2Assert.h"
struct Unit{int type,cls;char gap8[0x1B5];unsigned char version;};
struct Record_1401B7560{char gap0[0x140];short missileA,missileB,missileC;};
struct Record_14006CAE0{char gap0[0x68];short corpseSelectable;};
struct Linked_14006CB50{char gap0[4];unsigned char flags[4];char gap8[4];unsigned char overlayHeight;};
Record_1401B7560*sub_000000014006CD90(unsigned char,int); // 0x14006CD90
// iblis: differs actual Skills row consumedclientMissiles140/142/144.
Record_14006CAE0*sub_000000014006CAE0(unsigned char,int); // 0x14006CAE0
// iblis: differs actual MonStats consumedcorpseSelectable68.
Linked_14006CB50*sub_000000014006CB50(unsigned char,int); // 0x14006CB50
// iblis: differs actual MonStats2 flags4/overlayC projection.
struct Unit_140076480;struct Room_140076480;
Room_140076480*sub_0000000140076480(Unit_140076480*); // 0x140076480
struct D2UnitStrc;
int sub_0000000140294290(D2UnitStrc*,int); // 0x140294290
bool sub_0000000140284120(Unit*,bool,bool,bool,bool); // 0x140284120
// iblis: differs actual fullcallee entry consumes DL/R8B/R9B plus stackBYTE; allfour true flags arebool, older caller declarations widenfirsttwo toint. Allfive actualslots retained.
struct D2MissileStrc{unsigned flags;D2UnitStrc*owner;D2UnitStrc*origin;D2UnitStrc*target;int missile,x,y,targetX,targetY,gfx,velocity,skill,level,loops;char payload48[0x20];int castId;char payload6C[4];int initializer,initArg;char payload78[0x20];};
static_assert(sizeof(D2MissileStrc)==0x98,"existing source-proven game-wide spawn descriptor extent");
void*sub_00000001401316E0(D2MissileStrc*,int); // 0x1401316E0
// Ordinary CreateClientMissile remains opaque. Actual currentcaller explicitly
// clears otherwise-unused EDX before the call, so observedsecondzero retained.
struct Tables{char gap0[0x1160];int missileCount;};struct Slot{Tables*t;void*other;};extern Slot g_aDataTables[4]; // 0x141E14C40
// iblis: differs actual16Bdataset slots and missileCount1160.
__forceinline unsigned char Version(Unit*u){if(!u)return 0;return u->version;}
__forceinline int Count(unsigned char v){D2_ASSERT(v>=1&&v<=3);return g_aDataTables[v].t->missileCount;}
__forceinline int Flag(unsigned char v,int id,int bit){auto r=sub_000000014006CB50(v,id);if(!r)return 0;return r->flags[bit>>3]&(1u<<(bit&7));}
// Complete primary Client/UNIT/PlrSkills1642 +Monster2623, validatedStart24.
// Current extra corpseflag68, five eligibility switches, two realversion-read
// phases and successfulno-op negative missile are labelled localmodern behavior.
// 0x1401FD780
int sub_00000001401FD780(Unit*u,int skillId,int skillLevel){auto version=Version(u);auto skill=sub_000000014006CD90(version,skillId);if(!skill)return 0;auto flagVersion=Version(u);auto target=reinterpret_cast<Unit*>(sub_0000000140076480(reinterpret_cast<Unit_140076480*>(u)));if(!target||target->type!=1)return 0;if(!Flag(flagVersion,target->cls,8))return 0;if(!sub_0000000140294290(reinterpret_cast<D2UnitStrc*>(target),0))return 0;auto monster=sub_000000014006CAE0(target->version,static_cast<short>(target->cls));if(!monster->corpseSelectable)return 0;if(!sub_0000000140284120(target,true,true,true,true))return 0;auto record=sub_000000014006CB50(version,target->cls);if(!record)return 0;int missile=skill->missileA;switch(record->overlayHeight){case 1:missile=skill->missileB;break;case 3:missile=skill->missileC;break;}if(missile<0)return 1;if(missile>=Count(version))return 0;D2MissileStrc p={};p.flags=0x2000;p.owner=reinterpret_cast<D2UnitStrc*>(u);p.origin=reinterpret_cast<D2UnitStrc*>(target);p.skill=skillId;p.level=skillLevel;p.missile=missile;if(sub_00000001401316E0(&p,0))return 1;return 0;}



