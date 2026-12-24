#include <cstring>
struct Record_1400670E0{char aData[0x1FC];};
Record_1400670E0* sub_00000001400670E0(unsigned char,int); // 0x00000001400670E0
struct Unit{unsigned type,id;char gap8[0x11C];unsigned flags;char gap128[0x95];unsigned char version;};
inline unsigned Flags(const Record_1400670E0* record,unsigned mask){if(!record)return 0;return static_cast<unsigned char>(record->aData[0x3D])&mask;}
inline bool Special(Unit* unit){if(unit&&unit->type==1&&!(unit->flags&4)){auto record=sub_00000001400670E0(unit->version,unit->id);if(record){if(Flags(record,2))return true;}}return false;}
struct Point{unsigned x,y;};struct Room{int flags;};
#pragma pack(push,1)
struct Path{unsigned x,y;char gap8[0x28];void* target;char gap38[8];Room* room;unsigned flags;unsigned gap4c;unsigned mode;char gap54[0x1C];Unit* unit;char gap78[0x1E];unsigned long long value96;};
#pragma pack(pop)
void sub_0000000140244BB0(Path*,Point,int); // 0x0000000140244BB0
extern const unsigned long long g_000000014156F098; // 0x000000014156F098
// Inferred movement reset; canonical MonStats record mask is inside nullable getter, packed offset96 field retained.
// 0x0000000140245B60
void sub_0000000140245B60(Path* self){bool special=Special(self->unit);if(self->mode!=17&&(self->room->flags!=0||!special)){Point center;center.x=(self->x&0xffff0000u)+0x8000;center.y=(self->y&0xffff0000u)+0x8000;sub_0000000140244BB0(self,center,0);}self->flags&=~0x20u;std::memset(&self->target,0,8);self->value96=g_000000014156F098;}

