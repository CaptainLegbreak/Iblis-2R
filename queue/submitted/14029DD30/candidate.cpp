// Non-original minimal linked room/tile prefixes; ordinary room loading stages follow the actual three shared operations.
struct Tile{char p[0x2c];int id;};struct D2DrlgRoomStrc;struct Link{D2DrlgRoomStrc* room;Link* next;char p10[0x10];Tile* tile;};struct D2DrlgRoomStrc{char p[0x50];unsigned flags;char p54[4];void* active;char p60[0x14];int type;Link* links;};
void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char,D2DrlgRoomStrc*); // 0x00000001402B3C30
void DRLGPRESET_SpawnHardcodedPresetUnits(unsigned char,D2DrlgRoomStrc*); // 0x00000001402A18F0
void DRLGACTIVATE_CreateRoom(unsigned char,D2DrlgRoomStrc*); // 0x000000014027FA30
// iblis: differs this is the library's own prototype
inline void Load(unsigned char version,D2DrlgRoomStrc* room){if(!(room->flags&0x1000000))DRLGROOMTILE_LoadDT1FilesForRoom(version,room);if(!(room->flags&0x2000000)&&room->type==2)DRLGPRESET_SpawnHardcodedPresetUnits(version,room);if(!(room->flags&0x100000))DRLGACTIVATE_CreateRoom(version,room);}
// __restrict, allowed with proof (owner, 2026-12-30). otherId and tile never overlap each other, the room or its links: the
// function has two calls (0x1401F7923 in 0x1401F7900 and 0x14032AD3E in 0x14032ACD0) and its address is taken nowhere. Both
// calls pass the addresses of two separate locals of the caller's stack frame (+0x48 and +0x58, +0x80 and +0x98), while the
// rooms, links and tiles are objects of the level generator that are only reached through pointers loaded from memory.
// 0x000000014029DD30
void* sub_000000014029DD30(unsigned char version,D2DrlgRoomStrc* room,int id,int* __restrict otherId,Tile** __restrict tile){Load(version,room);auto link=room->links;for(;link;link=link->next)if(link->tile->id==id)break;if(!link)return nullptr;auto other=link->room;auto reverse=other->links;for(;reverse;reverse=reverse->next)if(reverse->room==room)break;if(!reverse)return nullptr;auto otherTile=reverse->tile;*otherId=otherTile->id;*tile=otherTile;if(!other->active)Load(version,other);return other->active;}
