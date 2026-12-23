#include <cstring>
struct D2GameStrc;struct D2UnitStrc;struct D2ActiveRoomStrc;
D2ActiveRoomStrc* UNITS_GetRoom(D2UnitStrc*); // 0x14027EBF0
// non-original: opaque24-byte data payload view, preserving the observed optional-value layout without claiming recovered field identities.
struct Payload{unsigned long long words[3];};
// non-original: observed optional storage model; original template identity is unresolved.
struct SourceOptional{Payload value;bool engaged;};// non-original: opaque40-byte callback capture view; the observed pointer, optional payload and engagement flag occupy offsets0,8,32. No unproved tail added.
struct Context{unsigned char storage[40];};
struct alignas(16) Location{D2ActiveRoomStrc* room;int x,y;};
inline Location MakeLocation(D2ActiveRoomStrc* room,int x,int y){return {room,x,y};}
void sub_00000001403AD540(); // 0x1403AD540
// iblis: differs Address-only callback identity; full signature unknown and never invoked directly in this unit.
int sub_00000001403ACFE0(D2GameStrc*,D2UnitStrc*,Location,int,int,void(*)(),Context*,int, int nUnused8, int nUnused9); // 0x1403ACFE0
// 0x1403AD930
int sub_00000001403AD930(D2GameStrc* game,D2UnitStrc* unit,int x,int y,int range,void* argument,int flags,SourceOptional* value){int mask=flags?flags:0x8583;if(unit){Context context;context.storage[32]=0;memcpy(context.storage,&argument,8);if(value->engaged){memcpy(context.storage+8,&value->value,24);context.storage[32]=1;}if(game){Location location=MakeLocation(UNITS_GetRoom(unit),x,y);sub_00000001403ACFE0(game,unit,location,range,mask,sub_00000001403AD540,&context,0, 0, 0);}}value->engaged=false;return 1;}
