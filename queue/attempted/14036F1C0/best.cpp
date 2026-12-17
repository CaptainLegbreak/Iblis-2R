#include "D2Assert.h"
struct Record14029FB60{char pad[0x20];short chance;};
Record14029FB60* sub_000000014029FB60(unsigned char,int); // 0x14029FB60
struct Level{char pad[0x1f8];int id;};
struct RoomData{char pad[0x90];Level* level;};
struct Room{char pad[0x18];RoomData* data;};
struct Game{char pad[0x106];unsigned char version;};
struct ObjectData{char pad[8];unsigned char value;};
struct Unit{int type;char pad[12];ObjectData* data;};
struct Seed{unsigned low,high;};
struct Context{Game* game;Unit* object;Room* room;Seed* seed;};
inline unsigned Random(Seed& seed){unsigned long long value=0x6ac690c5ULL*seed.low+seed.high;seed.low=(unsigned)value;seed.high=(unsigned)(value>>32);return(unsigned)value;}
// 0x14036F1C0
void sub_000000014036F1C0(Context* context){unsigned char value=0;int level;if(!context->room)level=0;else level=context->room->data->level->id;auto record=sub_000000014029FB60(context->game->version,level);int roll=Random(*context->seed)%100U;unsigned short chance=static_cast<unsigned short>(record->chance/8+5);if(roll<chance)value=static_cast<unsigned char>((Random(*context->seed)&7)+1);auto object=context->object;D2_ASSERT(object);D2_ASSERT(object->type==2);object->data->value=value;}
