#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;struct Room;
struct ObjectRecord{char p[0x9C];unsigned frames[7];char p2[0x80];unsigned params[8];};
struct ObjectData{ObjectRecord* record;unsigned char interact,portal;};
struct D2UnitStrc{int type,cls,id,mode;ObjectData* data;};
unsigned char sub_000000014027D9A0(D2UnitStrc*); // 0x000000014027D9A0
// iblis: differs partial source-local unit view has the same physical pointer ABI and observed object fields.
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs partial source-local unit view preserves the canonical pointer/int ABI.
inline ObjectRecord* Record(D2UnitStrc* u){D2_ASSERT(u);if(u->type==2)return u->data->record;D2_ASSERT(false);return nullptr;}
// Source: ObjMode.cpp RegenerateWell; modern low-byte capacity/two-state regeneration model.
// 0x00000001403E58B0
void sub_00000001403E58B0(D2GameStrc*,D2UnitStrc* object){
 unsigned char left=sub_000000014027D9A0(object);
 auto record=Record(object);
 unsigned char maximum=(unsigned char)(2*record->params[1]);
 D2_ASSERT(left<maximum);
 unsigned char next=left+1;
 object->data->interact=next;
 if(next>(maximum>>1)){UNITS_ChangeAnimMode(object,0);return;}
 UNITS_ChangeAnimMode(object,1);
}
