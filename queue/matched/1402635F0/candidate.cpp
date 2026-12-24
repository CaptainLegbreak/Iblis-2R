// Non-original partial collision room and geometric rectangle views.
struct D2CollisionGrid;struct Room_140263330{char pad[0x38];D2CollisionGrid* grid;};struct D2BoundingBoxStrc{int x,y,width,height;};
Room_140263330* COLLISION_GetRoomBySubTileCoordinates(Room_140263330*,int,int); // 0x0000000140255D60
int sub_0000000140263440(Room_140263330*,D2BoundingBoxStrc*,D2BoundingBoxStrc*); // 0x0000000140263440
unsigned short sub_00000001402633A0(D2CollisionGrid*,D2BoundingBoxStrc*,unsigned);   // 0x00000001402633A0
// 0x00000001402635F0
int sub_00000001402635F0(Room_140263330* room,D2BoundingBoxStrc* rect,unsigned mask){room=COLLISION_GetRoomBySubTileCoordinates(room,rect->x,rect->y);if(!room)return 1;auto grid=room->grid;if(!grid)return 1;D2BoundingBoxStrc parts[3];int count=sub_0000000140263440(room,rect,parts);if(count<=0)return 1;if(sub_00000001402633A0(grid, parts, mask))return 1;for(int i=1;i<count;++i){if(sub_00000001402635F0(room,&parts[i],mask))return 1;}return 0;}
