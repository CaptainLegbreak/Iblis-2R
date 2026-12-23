struct D2ActiveRoomStrc;
D2ActiveRoomStrc* COLLISION_GetRoomBySubTileCoordinates(D2ActiveRoomStrc*,int,int); // 0x000000014029DA80
// iblis: differs canonical verified definition uses D2ActiveRoomStrc; older declarations use Room_1402AB0A0 for same room pointer.
struct Grid{int x,y;char gap8[8];int tileX,tileY;};
struct Map{char prefix[8];int x,y;char gap10[0x10];void* tiles;};
void sub_00000001402AA920(Grid*,void*,int,int); // 0x00000001402AA920
void AddTile(Grid*,void*,int,int); // 0x00000001402AA6B0
inline Grid* GetGrid(D2ActiveRoomStrc* room){return *reinterpret_cast<Grid**>(reinterpret_cast<char*>(room)+0x38);}
// 0x00000001402AAE10
void sub_00000001402AAE10(D2ActiveRoomStrc* room,Map* map,void* extra){if(room){if(auto grid=GetGrid(room)){int x=5*(grid->tileX+map->x),y=5*(grid->tileY+map->y);if(auto selected=COLLISION_GetRoomBySubTileCoordinates(room,x,y)){if(auto target=GetGrid(selected)){x-=target->x;y-=target->y;sub_00000001402AA920(target,map->tiles,x,y);if(extra)AddTile(target,extra,x,y);}}}}}

