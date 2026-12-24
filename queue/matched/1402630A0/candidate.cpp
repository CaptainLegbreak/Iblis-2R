struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x0000000140255D60
// iblis: differs canonical verified definition uses D2ActiveRoomStrc; older declarations use Room_140263330 for same room pointer.
struct Grid{int x,y;char gap8[8];int tileX,tileY;};
struct Map{char prefix[8];int x,y;char gap10[0x10];void* tiles;};
void sub_0000000140262BB0(Grid*,void*,int,int); // 0x0000000140262BB0
void AddTile(Grid*,void*,int,int); // 0x0000000140262940
inline Grid* GetGrid(D2ActiveRoomStrc* room){return *reinterpret_cast<Grid**>(reinterpret_cast<char*>(room)+0x38);}
// 0x00000001402630A0
void sub_00000001402630A0(D2ActiveRoomStrc* room,Map* map,void* extra){if(room){if(auto grid=GetGrid(room)){int x=5*(grid->tileX+map->x),y=5*(grid->tileY+map->y);if(auto selected=COLLISION_GetRoomBySubTileCoordinates(room,x,y)){if(auto target=GetGrid(selected)){x-=target->x;y-=target->y;sub_0000000140262BB0(target,map->tiles,x,y);if(extra)AddTile(target,extra,x,y);}}}}}

