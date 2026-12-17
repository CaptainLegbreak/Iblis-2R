// Non-original minimal linked room/tile prefixes; ordinary room loading stages follow the actual three shared operations.
struct Tile{char p[0x2c];int id;};struct D2DrlgRoomStrc;struct Link{D2DrlgRoomStrc* room;Link* next;char p10[0x10];Tile* tile;};struct D2DrlgRoomStrc{char p[0x50];unsigned flags;char p54[4];void* active;char p60[0x14];int type;Link* links;};
void DRLGROOMTILE_LoadDT1FilesForRoom(unsigned char,D2DrlgRoomStrc*); // 0x00000001402FBA60
void sub_00000001402E9700(unsigned char,D2DrlgRoomStrc*); // 0x00000001402E9700
void sub_00000001402C8F10(unsigned char,D2DrlgRoomStrc*); // 0x00000001402C8F10
inline void Load(unsigned char version,D2DrlgRoomStrc* room){if(!(room->flags&0x1000000))DRLGROOMTILE_LoadDT1FilesForRoom(version,room);if(!(room->flags&0x2000000)&&room->type==2)sub_00000001402E9700(version,room);if(!(room->flags&0x100000))sub_00000001402C8F10(version,room);}
// 0x00000001402E5B40
void* sub_00000001402E5B40(unsigned char version,D2DrlgRoomStrc* room,int id,int* otherId,Tile** tile){Load(version,room);auto link=room->links;for(;link;link=link->next)if(link->tile->id==id)break;if(!link)return nullptr;auto other=link->room;auto reverse=other->links;for(;reverse;reverse=reverse->next)if(reverse->room==room)break;if(!reverse)return nullptr;auto otherTile=reverse->tile;*otherId=otherTile->id;*tile=otherTile;if(!other->active)Load(version,other);return other->active;}
