#include <cstring>
struct Record_14006CAE0{char aData[0x1FC];};
Record_14006CAE0* sub_000000014006CAE0(unsigned char,int); // 0x000000014006CAE0
struct Unit{unsigned type,id;char gap8[0x11C];unsigned flags;char gap128[0x95];unsigned char version;};
inline unsigned Flags(const Record_14006CAE0* record,unsigned mask){if(!record)return 0;return static_cast<unsigned char>(record->aData[0x3D])&mask;}
inline bool Special(Unit* unit){if(unit&&unit->type==1&&!(unit->flags&4)){auto record=sub_000000014006CAE0(unit->version,unit->id);if(record){if(Flags(record,2))return true;}}return false;}
struct Point{unsigned x,y;};struct Room{int flags;};
#pragma pack(push,1)
struct Path{unsigned x,y;char gap8[0x28];void* target;char gap38[8];Room* room;unsigned flags;unsigned gap4c;unsigned mode;char gap54[0x1C];Unit* unit;char gap78[0x1E];unsigned long long value96;};
#pragma pack(pop)
void sub_000000014028BBE0(Path*,Point,int); // 0x000000014028BBE0
extern const unsigned long long g_000000014163B310; // 0x000000014163B310
// Inferred movement reset; canonical MonStats record mask is inside nullable getter, packed offset96 field retained.
// 0x000000014028CB90
void sub_000000014028CB90(Path* self){bool special=Special(self->unit);if(self->mode!=17&&(self->room->flags!=0||!special)){Point center;center.x=(self->x&0xffff0000u)+0x8000;center.y=(self->y&0xffff0000u)+0x8000;sub_000000014028BBE0(self,center,0);}self->flags&=~0x20u;std::memset(&self->target,0,8);self->value96=g_000000014163B310;}

