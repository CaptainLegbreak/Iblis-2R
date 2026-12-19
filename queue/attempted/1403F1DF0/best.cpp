// Fixed ordinary missile srvdo table14164D980 slot2; actual Codex005AE400.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2MissileDataStrc{char gap[0xe];short nLevel;};
struct D2UnitStrc{int type,classId,id;char gapC[4];D2MissileDataStrc* missileData;char gap18[0xd0];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx;};
struct Record_1400DD730{char gap[0x3a];short subMissile;char gap3c[0x68];unsigned srvCalc;};
Record_1400DD730* sub_00000001400DD730(unsigned char,int); // 0x00000001400DD730
// iblis: differs this same missile record prefix names actual observed subMissile3A/srvCalcA4 fields within canonical1CC-byte record.
D2UnitStrc* sub_00000001403772D0(D2GameStrc*,int,int); // 0x00000001403772D0
int sub_00000001402C1B20(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x00000001402C1B20
// Exact source-identified formula role; D2R adds data-version before the actual five Codex arguments.
void sub_00000001403F1C10(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x00000001403F1C10
int sub_00000001403F17D0(D2GameStrc*,D2UnitStrc*); // 0x00000001403F17D0
// iblis: differs actual full missile collision93847 source463100/currentbasic1 prove two-arg int ABI rather than old weak void declarations.
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->classId;}
inline int MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->nLevel;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_00000001403772D0(g,u->ownerType,u->ownerId);}
// 0x00000001403F1DF0
int sub_00000001403F1DF0(D2GameStrc*g,D2UnitStrc*u){
 auto rec=sub_00000001400DD730(g->version,ClassId(u));
 if(rec&&rec->subMissile>=0){
  int level=MISSILE_GetLevel(u);int id=ClassId(u);unsigned calc=rec->srvCalc;auto owner=SUNIT_GetOwner(g,u);
  sub_00000001403F1C10(g,u,rec->subMissile,0,sub_00000001402C1B20(g->version,u,owner,calc,id,level));
 }
 return sub_00000001403F17D0(g,u);
}

