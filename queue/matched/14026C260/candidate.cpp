#include "D2Assert.h"
#pragma pack(push,1)
struct D2DynamicPathStrc{unsigned long long current,target;char pad10[0x60];unsigned long long room;char pad78[8];int field80;char pad84[0x12];unsigned long long field96;char pad9E[2];int fieldA0;char padA4[8];int fieldAC,fieldB0;char padB4[0x1a0];int field254,field258;char pad25C[4];unsigned char valid;char pad261;unsigned long long snapshot262,snapshot26A;char pad272[6];unsigned long long snapshot278;int snapshot280;unsigned long long snapshot284;int snapshot28C,snapshot290,snapshot294,snapshot298,snapshot29C;};
#pragma pack(pop)
struct D2UnitStrc{int dwUnitType;char pad4[0x34];D2DynamicPathStrc*pDynamicPath;};
void sub_000000014026C370(D2UnitStrc*); // 0x000000014026C370
// 0x000000014026C260
void sub_000000014026C260(D2UnitStrc*unit){D2_ASSERT(unit);D2_ASSERT(unit->dwUnitType!=5);if((unit->dwUnitType&~3)==0&&unit->dwUnitType!=2){auto p=unit->pDynamicPath;if(p&&p->valid){sub_000000014026C370(unit);p->current=p->snapshot262;p->target=p->snapshot26A;p->room=p->snapshot278;p->field80=p->snapshot280;p->field96=p->snapshot284;p->fieldA0=p->snapshot28C;p->fieldAC=p->snapshot290;p->fieldB0=p->snapshot294;p->field254=p->snapshot298;p->field258=p->snapshot29C;}}}
