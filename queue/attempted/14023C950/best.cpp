#include "D2Assert.h"
struct Item23C950{char p0[0x1B8];Item23C950* next;char p1C0[0x38];int id;};
struct Owner23C950{char p0[0x868];Item23C950* first;};
struct Container23C950{char p0[0x70];Owner23C950* owner;};
struct Link23C950{char p0[0x90];Item23C950* item;};
struct Previous23C950{char p0[0x18];Link23C950* linked;};
struct D2DrlgRoomStrc { char unk0[0x10]; D2DrlgRoomStrc** pRooms; unsigned long long nRooms; char unk20[8]; unsigned short nCounts[4]; };
Item23C950* sub_0000000140258560(unsigned char,Owner23C950*,int); // 0x0000000140258560
// iblis: differs typed owner/list prefixes share native pointer ABI with other258560 callers.
D2DrlgRoomStrc* sub_0000000140259190(unsigned char,int,int,Owner23C950*,Link23C950*,Item23C950*); // 0x0000000140259190
void sub_00000001402C93E0(unsigned char,D2DrlgRoomStrc*); // 0x00000001402C93E0
void sub_00000001402C94D0(unsigned char,D2DrlgRoomStrc*,unsigned char); // 0x00000001402C94D0
// Non-original live container/owner/optional-link views, native room count slots copied verified2C94D0.
// 0x000000014023C950
void sub_000000014023C950(unsigned char version,Container23C950* container,int id,int a,int b,Previous23C950* previous){D2_ASSERT(container);auto link=previous?previous->linked:nullptr;auto owner=container->owner;auto item=owner->first;while(item&&item->id!=id)item=item->next;if(!item)item=sub_0000000140258560(version,owner,id);if(link&&link->item->id!=id)link=nullptr;auto room=sub_0000000140259190(version,a,b,owner,link,item);if(room){auto count=room->nCounts[1];if(count){--count;room->nCounts[1]=count;sub_00000001402C93E0(version,room);sub_00000001402C94D0(version,room,2);}}}

