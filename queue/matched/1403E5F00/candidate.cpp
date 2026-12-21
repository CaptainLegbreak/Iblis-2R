#include "D2Assert.h"
struct D2GameStrc;struct D2UnitStrc;struct Room;
struct ObjectRecord{char p[0x9C];unsigned frames[7];char p2[0x80];unsigned params[8];};
struct ObjectData{ObjectRecord* record;unsigned char interact,portal;};
struct D2UnitStrc{int type,cls,id,mode;ObjectData* data;};
unsigned char sub_000000014027D9A0(D2UnitStrc*); // 0x000000014027D9A0
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
void UNITS_ChangeAnimMode(D2UnitStrc*,int); // 0x000000014027F320
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
struct D2GameStrc{char p[0x106];unsigned char version;char p2[0x69];unsigned frame;char p3[0x205C];void* control;};
struct Op{D2GameStrc* game;D2UnitStrc* object;D2UnitStrc* player;void* control;int index;};
ObjectRecord* sub_000000014029C050(unsigned char,unsigned); // 0x000000014029C050
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
Room* UNITS_GetRoom(D2UnitStrc*); // 0x000000014027EBF0
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
void Event(D2GameStrc*,D2UnitStrc*,int,unsigned,void*,int,int,int); // 0x0000000140336310
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
void sub_00000001403E5970(D2GameStrc*,D2UnitStrc*); // 0x00000001403E5970
// iblis: differs source-local partial game/unit/record/room views preserve the canonical Win64 pointer representation and argument ABI; no pointee extent claim.
void* sub_00000001403EECE0(Op*,int); // 0x00000001403EECE0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
inline void* Control(D2GameStrc* g,Room*){return g->control;}
inline void Interact(D2UnitStrc* u,unsigned char v){D2_ASSERT(u);D2_ASSERT(u->type==2);u->data->interact=v;}
// Complete source: Codex ObjMode.cpp UpdateTrappedSoul, current eight-slot Event ABI retained.
// 0x00000001403E5F00
void sub_00000001403E5F00(D2GameStrc* game,D2UnitStrc* object){
 int mode=object?object->mode:0;
 auto record=sub_000000014029C050(game->version,object?object->cls:-1);
 switch(mode){
 case 1:Event(game,object,9,game->frame+10,0,0,0,0);break;
 case 2:{unsigned char n=sub_000000014027D9A0(object)+1;Interact(object,n);
 if(n>1){Op op;op.game=game;op.object=object;op.player=0;op.control=Control(game,UNITS_GetRoom(object));op.index=object->cls;
 if(sub_00000001403EECE0(&op,0)){UNITS_ChangeAnimMode(object,3);Event(game,object,9,(record->frames[2]>>8)+game->frame+1,0,0,0,0);}}
 else{Control(game,UNITS_GetRoom(object));sub_00000001403E5970(game,object);Event(game,object,9,game->frame+25,0,0,0,0);}break;}
 case 3:UNITS_ChangeAnimMode(object,4);break;
 }
}
