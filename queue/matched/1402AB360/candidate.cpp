// Non-original partial collision room and geometric rectangle views.
struct D2CollisionGrid;struct Room_1402AB0A0{char pad[0x38];D2CollisionGrid* grid;};struct D2BoundingBoxStrc{int x,y,width,height;};
Room_1402AB0A0* COLLISION_GetRoomBySubTileCoordinates(Room_1402AB0A0*,int,int); // 0x000000014029DA80
int sub_00000001402AB1B0(Room_1402AB0A0*,D2BoundingBoxStrc*,D2BoundingBoxStrc*); // 0x00000001402AB1B0
unsigned short sub_00000001402AB110(D2CollisionGrid*,D2BoundingBoxStrc*,unsigned);   // 0x00000001402AB110
// 0x00000001402AB360
int sub_00000001402AB360(Room_1402AB0A0* room,D2BoundingBoxStrc* rect,unsigned mask){room=COLLISION_GetRoomBySubTileCoordinates(room,rect->x,rect->y);if(!room)return 1;auto grid=room->grid;if(!grid)return 1;D2BoundingBoxStrc parts[3];int count=sub_00000001402AB1B0(room,rect,parts);if(count<=0)return 1;if(sub_00000001402AB110(grid, parts, mask))return 1;for(int i=1;i<count;++i){if(sub_00000001402AB360(room,&parts[i],mask))return 1;}return 0;}
