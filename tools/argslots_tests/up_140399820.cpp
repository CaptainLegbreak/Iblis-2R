// The source of a function that waits for tools/argslots.py, for tools/argslots_test.py.
// Fixed ordinary missile srvdo table14164D980 slot2; actual Codex005AE400.
#include "D2Assert.h"
struct D2GameStrc{char gap[0x106];unsigned char version;};
struct D2MissileDataStrc{char gap[0xe];short nLevel;};
struct D2UnitStrc{int type,classId,id;char gapC[4];D2MissileDataStrc* missileData;char gap18[0xd0];int ownerType,ownerId;char gapF0[0x38];unsigned flagsEx;};
struct Record_1400C5F30{char gap[0x3a];short subMissile;char gap3c[0x68];unsigned srvCalc;};
Record_1400C5F30* sub_00000001400C5F30(unsigned char,int); // 0x00000001400C5F30
// iblis: differs this same missile record prefix names actual observed subMissile3A/srvCalcA4 fields within canonical1CC-byte record.
D2UnitStrc* sub_000000014032BC80(D2GameStrc*,int,int); // 0x000000014032BC80
int MISSILE_EvaluateMissileFormula(unsigned char,D2UnitStrc*,D2UnitStrc*,unsigned,int,int); // 0x000000014028D750
// Exact source-identified formula role; D2R adds data-version before the actual five Codex arguments.
void sub_0000000140399640(D2GameStrc*,D2UnitStrc*,int,int,int); // 0x0000000140399640
int sub_0000000140399200(D2GameStrc*,D2UnitStrc*); // 0x0000000140399200
// iblis: differs actual full missile collision93847 source463100/currentbasic1 prove two-arg int ABI rather than old weak void declarations.
inline int ClassId(D2UnitStrc*u){if(!u)return -1;return u->classId;}
inline int MISSILE_GetLevel(D2UnitStrc*u){auto data=(u&&u->type==3)?u->missileData:nullptr;if(!data)return 0;return data->nLevel;}
inline D2UnitStrc* SUNIT_GetOwner(D2GameStrc*g,D2UnitStrc*u){if(!u)return nullptr;if(!(u->flagsEx&0x400))return nullptr;return sub_000000014032BC80(g,u->ownerType,u->ownerId);}
// 0x0000000140399820
int sub_0000000140399820(D2GameStrc*g,D2UnitStrc*u){
 auto rec=sub_00000001400C5F30(g->version,ClassId(u));
 if(rec&&rec->subMissile>=0){
  int level=MISSILE_GetLevel(u);int id=ClassId(u);unsigned calc=rec->srvCalc;auto owner=SUNIT_GetOwner(g,u);
  sub_0000000140399640(g,u,rec->subMissile,0,MISSILE_EvaluateMissileFormula(g->version,u,owner,calc,id,level));
 }
 return sub_0000000140399200(g,u);
}

